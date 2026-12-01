#!/usr/bin/env python3
"""Compare the sibling pressure solvers inside a four-rank C++ benchmark build."""

import argparse
import ctypes.util
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
TEST = HERE.parent
sys.path.insert(0, str(TEST))
from benchmark import digest, save, step_history
from compare import compare_outputs


def build_trial(source, donor, work, env):
    def run(*args):
        subprocess.run(args, cwd=work, env=env, check=True)

    flags = ["-O3", "-march=native", "-ffp-contract=fast", "-fopenmp-simd", "-funroll-loops"]
    for module in ["modc_al", "modv_al", "modf_vadi", "modf_direct"]:
        run("mpifort", *flags, "-I", donor, "-c", donor / f"{module}.F90")
    run("mpifort", *flags, "-c", HERE / "bridge.F90")
    rk = (source / "rk3.cpp").read_text()
    call = "solve_stage_pressure(rhs, faces, ks);" if "solve_stage_pressure(" in rk else "mgs(rhs, true);"
    if rk.count(call) != 1:
        raise ValueError("Expected one RK pressure projection in the C++ benchmark build")
    (work / "rk3.cpp").write_text(rk.replace(call, "reference_pressure(rhs, faces, ks);"))
    run(
        "mpicxx", "-std=c++17", "-O3", "-march=native", "-fopenmp-simd", "-ffp-contract=off",
        "-DOMPI_SKIP_MPICXX", "-I", source, "-include", HERE / "bridge.hpp", "-c", "rk3.cpp",
    )
    objects = sorted(p for p in (source / "build").glob("*.o") if p.name != "rk3.o")
    lapack = ctypes.util.find_library("lapack")
    if not lapack:
        raise RuntimeError("The reference pressure solver requires LAPACK")
    run("mpifort", "-o", "lmn3d", *objects, *sorted(work.glob("*.o")), "-lstdc++", f"-l:{lapack}")
    return work / "lmn3d"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("benchmark_run", type=Path, help="result directory of test/benchmark.py")
    parser.add_argument("--donor", type=Path, default=TEST.parent.parent / "lmn3d")
    args = parser.parse_args()
    case = args.benchmark_run.resolve()
    summary = json.loads((case / "summary.json").read_text())
    if (
        summary["mpi_layout"] != [1, 2, 2]
        or summary["case"] != "variable"
        or not summary["revision"].startswith("8347085")
    ):
        parser.error("Use a four-rank 1×2×2 variable-density benchmark against 8347085")
    output = Path(tempfile.mkdtemp(prefix="reference-pressure-", dir=TEST / "runs"))
    print(output, flush=True)
    work = output / "build"
    work.mkdir()
    donor = args.donor.resolve() / "src"
    env = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
    trial = build_trial(case / "candidate/src", donor, work, env)
    inputs = output / "xinp"
    shutil.copytree(case / "xinp", inputs)
    path = inputs / "vinp.nml"
    short = path.read_text()
    for key, value in [("etime", "3.95"), ("savg", "0.")]:
        short, count = re.subn(rf"(?m)^(\s*{key}\s*=\s*)[^,]+", rf"\g<1>{value}", short)
        if count != 1:
            raise ValueError(f"Expected one assignment to {key} in vinp.nml")
    path.write_text(short)
    cpus = ",".join(map(str, summary["cores"]))
    data = {
        "cpp_original": summary["revision"],
        "cpp_control_binary_sha256": digest(case / "candidate/src/lmn3d"),
        "donor_module_sha256": digest(donor / "modf_direct.F90"),
        "cores": summary["cores"],
        "inputs": {p.name: digest(p) for p in sorted(inputs.iterdir())},
        "modes": {},
    }
    binaries = {"original": case / "baseline/src/lmn3d", "2": case / "candidate/src/lmn3d",
                "5": trial, "6": trial}
    for mode, binary in binaries.items():
        directory = output / mode
        directory.mkdir()
        shutil.copytree(inputs, directory / "xinp")
        with (directory / "run.log").open("w") as log:
            command = ["mpirun", "--bind-to", "none", "-n", "4", sys.executable,
                       TEST / "benchmark.py", "--rank", cpus, binary]
            subprocess.run(command, cwd=directory, env=dict(env, LMN_REFERENCE_PRESSURE=mode),
                           stdout=log, stderr=subprocess.STDOUT, check=True)
        history = step_history(directory)
        if len(history) != 80 or any(int(row[0]) != i for i, row in enumerate(history, 1)):
            raise RuntimeError(f"Incomplete 80-step simulation in {directory}")
        errors = compare_outputs(output / "original", directory)
        if len(errors) != 27 or (mode == "2" and max(errors.values()) > 1e-9):
            raise RuntimeError(f"Unexpected output set or inaccurate control solution in {directory}")
        worst = max(errors, key=errors.get)
        original_history = step_history(output / "original")
        data["modes"][mode] = {
            "steps": len(history),
            "stage_iterations": sum(int(c) for row in history for c in row[3:]),
            "times_and_steps_match_original": (
                [row[:3] for row in history] == [row[:3] for row in original_history]
            ),
            "max_absolute_error": errors[worst],
            "worst_file": worst,
            "passes_1e-9": errors[worst] <= 1e-9,
            "per_file_max_absolute_error": errors,
        }
        print(mode, worst, errors[worst], flush=True)
    save(output / "projection-errors.json", data)


if __name__ == "__main__":
    main()
