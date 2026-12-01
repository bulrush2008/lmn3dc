#!/usr/bin/env python3
"""Recompute every RK pressure residual in the two native modes of a completed benchmark."""

import argparse
import csv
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
from benchmark import ROOT, results, save


def audit_case(reference, directory, binary, cpus, mode):
    shutil.copytree(reference / "xinp", directory / "xinp")
    env = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1",
               BLIS_NUM_THREADS="1")
    with (directory / "run.log").open("w") as log:
        subprocess.run(["mpirun", "--bind-to", "none", "-n", str(len(cpus)), sys.executable,
                        TEST / "benchmark.py", "--rank", ",".join(map(str, cpus)), binary],
                       cwd=directory, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
    measured = results(directory, len(cpus))
    if results(reference, len(cpus)) != measured:
        raise ValueError(f"The audit changed the solver outputs or iteration history in {directory}")
    nml = (directory / "xinp/vinp.nml").read_text()
    rerp = float(re.search(r"(?m)^\s*rerp\s*=\s*([^,!\s]+)", nml)[1])
    target = rerp if mode == 5 else .25 * rerp
    startup = 3 if mode == 5 else 4
    ratios = []
    differences = []
    with (directory / "pressure-audit.tsv").open() as fp:
        for index, row in enumerate(csv.reader(fp, delimiter="\t")):
            stage, initial, final, logged_initial, logged_final, _ = map(float, row)
            if stage != index % 3 + 1 or initial != logged_initial or (initial == 0 and final != 0):
                raise ValueError(f"Inconsistent pressure residual in {directory}, projection {index+1}")
            ratio = final / initial if initial else 0.
            reported = logged_final / initial if initial else 0.
            limit = min(target, 1.e-5) if index < 3 * startup else target
            if not 0 <= ratio <= limit:
                raise ValueError(f"Projection {index+1} in {directory}: {ratio} exceeds {limit}")
            ratios.append(ratio)
            differences.append(abs(ratio - reported))
    if len(ratios) != 3 * measured[2]:
        raise ValueError("Missing pressure audit records")
    return {"projections": len(ratios), "startup_projections": 3 * startup,
            "max_relative_residual_startup": max(ratios[:3 * startup]),
            "max_relative_residual_by_stage": [max(ratios[s::3]) for s in range(3)],
            "max_relative_residual": max(ratios), "target_after_startup": target,
            "max_difference_from_solver_reported_ratio": max(differences),
            "outputs_and_history_identical_to_uninstrumented": True}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("comparison", type=Path, help="directory printed by compare_projects.py --native-pressure")
    args = parser.parse_args()
    summary = json.loads((args.comparison / "summary.json").read_text())
    work = Path(tempfile.mkdtemp(prefix="pressure-audit-", dir=TEST / "runs"))
    print(work, flush=True)
    source = work / "src"
    shutil.copytree(ROOT / "src", source, ignore=shutil.ignore_patterns("build", "lmn3d"))
    shutil.copy2(HERE / "audit_native.cpp", source)
    inputs = sorted(p.name for p in source.glob("*.cpp") if p.name != "rk3.cpp")
    with (work / "build.log").open("w") as fp:
        subprocess.run(["make", "-j4", "SOURCES=" + " ".join(inputs)], cwd=source, stdout=fp,
                       stderr=subprocess.STDOUT, check=True)
    record = {}
    for mode in [5, 6]:
        record[mode] = audit_case(args.comparison / f"1-cpp{mode}", work / str(mode),
                                  source / "lmn3d", summary["rank_cpu_ids"], mode)
        print(mode, record[mode], flush=True)
    save(work / "audit.json", record)


if __name__ == "__main__":
    main()
