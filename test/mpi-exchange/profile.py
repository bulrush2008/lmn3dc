#!/usr/bin/env python3
"""Profile the four-rank C++ and Fortran variable-density case with Open MPI on Linux."""
import argparse
import csv
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
TEST = HERE.parent
sys.path.insert(0, str(TEST))
from benchmark import ROOT, configure, results, step_history


def replace_once(path, old, new):
    source = path.read_text()
    if source.count(old) != 1:
        raise ValueError(f"{path.name} must contain exactly one occurrence of {old!r}")
    path.write_text(source.replace(old, new))


def copy_sources(source, target):
    target.mkdir()
    for path in source.iterdir():
        if path.suffix in {".hpp", ".cpp", ".inc", ".F90"} or path.name == "makefile":
            shutil.copyfile(path, target / path.name)


def instrument_cpp(src, coarse):
    shutil.copyfile(HERE / "probe.hpp", src / "probe.hpp")
    inserted = set()

    def after(name, anchor, code):
        path = src / name
        replace_once(path, anchor, anchor + "\n" + code)
        if path not in inserted:
            path.write_text('#include "probe.hpp"\n' + path.read_text())
            inserted.add(path)

    after("rk3.cpp", "pressure_rhs(rhs, div2, stage_dt);", "        lmn_set_stage(1);")
    after("rk3.cpp", "solve_stage_pressure(rhs, faces, ks);", "        lmn_set_stage(0);")
    after("adi.cpp", "const double *heat) {\n    static StageFaces standalone;",
          "    ExchangeStage record_adi(2);")
    for field in ("updtpb", "upduxb", "updvyb", "updwzb"):
        after(field + ".cpp", f"void {field}() {{", "    ExchangeStage record_boundary(3);")
    after("provisional_velocity.hpp", "provisional_velocity(FArray<double, 3> &q) {",
          "        ExchangeStage record_boundary(3);")
    after("shared_grid.hpp", "void sync() {\n            if (direct_sync) {",
          "                SharedSyncTime record_sync(0);")
    after("shared_grid.hpp", "if (!direct_sync) {\n                sync();\n                return;\n            }",
          "            SharedSyncTime record_sync(1);")
    after("variable_sweep.hpp", "if (memory.direct()) {\n                // Alternate buffers so the next sweep can publish while its peer\n                // finishes reading this one. This window belongs to a single axis.",
          "                lmn_shared_face(sizeof(forward_face));")
    if coarse:
        after("coarse_pgs.hpp",
              "void solve(const std::vector<double> &gathered, const std::vector<int> &index, int loops) {",
              "            ExchangeStage record_coarse(4);")


def instrument_fortran(src):
    calls = r"advance_nob|updtpb|upduxb|updvyb|updwzb|intermediate_[xyz]_boundary"
    for name, expected in (("main.F90", 4), ("rk3.F90", 19)):
        path = src / name

        def tag(match):
            indent, call = match.groups()
            phase = 2 if "advance_nob" in call else 3
            return f"{indent}call lmn_phase({phase})\n{indent}{call}\n{indent}call lmn_phase(0)"

        source, count = re.subn(rf"(?im)^([ \t]*)(call (?:{calls})\(.*?\))[ \t]*$",
                                tag, path.read_text())
        if count != expected:
            raise ValueError(f"Unexpected boundary or ADI calls in {path}")
        path.write_text(source)
    guard = "        if(inob == 1 .and. .not.spectral_pressure(smth))"
    replace_once(src / "rk3.F90", guard, "        call lmn_phase(1)\n" + guard)
    solve = "        call mgs(rhsfi,ks)"
    replace_once(src / "rk3.F90", solve, solve + "\n        call lmn_phase(0)")
    link = "$(OBJ) $(LAPACK) $(OMPFLAGS)"
    replace_once(src / "makefile", link, "$(OBJ) $(LDFLAGS) $(LAPACK) $(OMPFLAGS)")


def collect(case):
    totals = {}
    for rank in range(4):
        with (case / f"exchange-{rank}.tsv").open() as fp:
            for row in csv.DictReader(fp, delimiter="\t"):
                stage = totals.setdefault(row["stage"], {})
                op = stage.setdefault(row["operation"], dict(calls=0, sends=0, bytes=0, ns=0))
                for key in op:
                    op[key] += int(row[key])
    for stage in totals.values():
        for op in stage.values():
            op["seconds_per_rank"] = op.pop("ns") / 4e9
    return totals


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cores", default="4,5,6,7")
    parser.add_argument("--modes", nargs="+", choices=("cpp2", "cpp5", "cpp6", "fortran2", "fortran5", "fortran6"),
                        default=("cpp2", "fortran2", "fortran5", "fortran6"),
                        help="select the solver implementations to instrument")
    parser.add_argument("--coarse-detail", action="store_true",
                        help="report the C++ coarsest solve as a separate phase")
    args = parser.parse_args()
    cores = [int(x) for x in args.cores.split(",")]
    if len(cores) != 4 or len(set(cores)) != 4 or not set(cores) <= os.sched_getaffinity(0):
        parser.error("Choose four different available CPU IDs")
    (TEST / "runs").mkdir(exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix="mpi-exchange-", dir=TEST / "runs"))
    print(work, flush=True)
    cpp, fortran = work / "cpp", work / "fortran"
    if any(mode.startswith("cpp") for mode in args.modes):
        copy_sources(ROOT / "src", cpp)
        instrument_cpp(cpp, args.coarse_detail)
    if any(mode.startswith("fortran") for mode in args.modes):
        copy_sources(ROOT.parent / "lmn3d/src", fortran)
        instrument_fortran(fortran)
    subprocess.run(["mpicc", "-O2", "-shared", "-fPIC", HERE / "probe.c", "-ldl", "-o",
                    work / "libexchange.so"], check=True)
    flags = f"LDFLAGS=-Wl,--no-as-needed -L{work} -Wl,-rpath,{work} -lexchange"
    for src in (cpp, fortran):
        if not src.exists():
            continue
        with (work / f"build-{src.name}.log").open("w") as log:
            subprocess.run(["make", "-j4", flags], cwd=src, stdout=log, stderr=subprocess.STDOUT, check=True)

    configure(ROOT / "exe/xinp", work / "xinp", "variable")
    env = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1", BLIS_NUM_THREADS="1")
    report = {}
    for label in args.modes:
        src, mode = work / label[:-1], int(label[-1])
        case = work / label
        shutil.copytree(work / "xinp", case / "xinp")
        nml = case / "xinp/vinp.nml"
        source, count = re.subn(r"(?m)^(\s*smth\s*=\s*)2(?=,)", rf"\g<1>{mode}", nml.read_text())
        if count != 1:
            raise ValueError("Expected the reference smth=2 input")
        nml.write_text(source)
        with (case / "run.log").open("w") as log:
            subprocess.run(["mpirun", "--bind-to", "none", "-n", "4", sys.executable,
                            TEST / "benchmark.py", "--rank", args.cores, src / "lmn3d"],
                           cwd=case, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
        files, _, steps = results(case, 4)
        counts = collect(case)
        adi_bytes = sum(op["bytes"] for op in counts["adi"].values())
        staged = counts["pressure"]["Allreduce"]["calls"]
        history = step_history(case)
        iterations = sum(int(v) for row in history for v in row[3:])
        if (len(files), steps, len(history), adi_bytes) != (29, 610, 610, 1918894080) or not staged:
            raise ValueError(f"Incomplete output or MPI trace in {case}")
        report[label] = dict(steps=steps, files=len(files), stage_iterations=iterations, operations=counts)
        (work / "summary.json").write_text(json.dumps(report, indent=2) + "\n")
        print(f"{label} finished {steps} steps", flush=True)


if __name__ == "__main__":
    main()
