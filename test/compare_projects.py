#!/usr/bin/env python3
"""Time the production C++ and Fortran solvers on the same variable-density case."""

import argparse
import csv
import json
import os
import re
import shutil
import statistics
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from benchmark import ROOT, TEST, configure, digest, results, save, step_history
from compare import compare_outputs, records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fortran", type=Path, default=ROOT.parent / "lmn3d/src/lmn3d")
    parser.add_argument("--cpp", type=Path, default=ROOT / "exe/lmn3d")
    parser.add_argument("--cores", default="4,5,6,7")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--native-pressure", action="store_true",
                       help="compare C++ and Fortran modes 2, 5 and 6 in forward and reverse order")
    group.add_argument("--original-cpp", type=Path,
                       help="compare an original C++ PGS binary with current C++ modes 2, 5 and 6")
    parser.add_argument("--reference-outputs", type=Path,
                        help="also check all outputs against an original C++ PGS run")
    args = parser.parse_args()
    cores = [int(x) for x in args.cores.split(",")]
    if len(set(cores)) != 4 or len(cores) != 4 or not set(cores) <= os.sched_getaffinity(0):
        parser.error("Provide four distinct available CPU IDs")
    cpp, fortran = args.cpp.resolve(), args.fortran.resolve()
    modes = {"cpp2": (cpp, 2), "fortran2": (fortran, 2),
             "fortran5": (fortran, 5), "fortran6": (fortran, 6)}
    # Each mode occupies each position once and follows every other mode once.
    orders = [
        ["cpp2", "fortran5", "fortran2", "fortran6"],
        ["fortran5", "fortran6", "cpp2", "fortran2"],
        ["fortran6", "fortran2", "fortran5", "cpp2"],
        ["fortran2", "cpp2", "fortran6", "fortran5"],
    ]
    binaries = {"cpp": cpp, "fortran": fortran}
    if args.original_cpp:
        original = args.original_cpp.resolve()
        binaries = {"cpp": cpp, "original_cpp": original}
        modes = {"original2": (original, 2), "cpp2": (cpp, 2), "cpp5": (cpp, 5), "cpp6": (cpp, 6)}
        order = list(modes)
        orders = [order, list(reversed(order))]
    elif args.native_pressure:
        modes.update(cpp5=(cpp, 5), cpp6=(cpp, 6))
        order = ["cpp2", "cpp5", "cpp6", "fortran6", "fortran5", "fortran2"]
        orders = [order, list(reversed(order))]
    (TEST / "runs").mkdir(exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix="cross-project-", dir=TEST / "runs"))
    print(work, flush=True)
    inputs = work / "xinp"
    configure(ROOT / "exe/xinp", inputs, "variable")
    env = dict(os.environ, OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1", MKL_NUM_THREADS="1",
               BLIS_NUM_THREADS="1")
    report = {
        "case": "64 cubed, variable density, 610 RK3 steps, Ra=1e5, Pr=0.71, rerp=1e-2",
        "layout": [1, 2, 2], "rank_cpu_ids": cores, "compute_threads_per_rank": 1,
        "wall_time": "monotonic seconds from mpirun launch through exit, including affinity wrapper and all output",
        "mpi": subprocess.check_output(["mpicxx", "--showme:version"], text=True).strip(),
        "binary_sha256": {name: digest(path) for name, path in binaries.items()},
        "inputs_sha256_by_mode": {}, "order": orders, "runs": [],
    }
    for i, order in enumerate(orders, 1):
        for mode in order:
            binary, smoother = modes[mode]
            case = work / f"{i}-{mode}"
            shutil.copytree(inputs, case / "xinp")
            nml = case / "xinp/vinp.nml"
            original = nml.read_text()
            updated, count = re.subn(r"(?m)^(\s*smth\s*=\s*)2(?=,)", rf"\g<1>{smoother}", original)
            if count != 1:
                raise ValueError("Expected the reference PGS input smth=2")
            nml.write_text(updated)
            hashes = {p.name: digest(p) for p in sorted(nml.parent.iterdir())}
            if report["inputs_sha256_by_mode"].setdefault(mode, hashes) != hashes:
                raise ValueError("Input changed across rounds")
            command = ["mpirun", "--bind-to", "none", "-n", "4", sys.executable,
                       TEST / "benchmark.py", "--rank", args.cores, binary]
            with (case / "run.log").open("w") as log:
                start = time.perf_counter()
                subprocess.run(command, cwd=case, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)
                elapsed = time.perf_counter() - start
            ranks = [json.loads((case / f"rank-{r}.json").read_bytes()) for r in range(4)]
            if [r["cpu"] for r in ranks] != cores:
                raise ValueError("Unexpected CPU affinity")
            report["runs"].append({"round": i, "mode": mode, "wall_s": elapsed, "ranks": ranks})
            save(work / "summary.json", report)
            print(f"{i} {mode:8} {elapsed:.3f} s", flush=True)

    original_outputs = work / "1-original2" if args.original_cpp else None
    summarize(work, report, args.reference_outputs or original_outputs)
    save(work / "summary.json", report)
    print(report["median_wall_s"])


def summarize(work, report, reference=None):
    observed = [(r["round"], r["mode"]) for r in report["runs"]]
    expected = [(i, mode) for i, row in enumerate(report["order"], 1) for mode in row]
    if observed != expected:
        raise ValueError("The timing rounds are incomplete or out of order")
    validate(work, report, reference)
    modes = report["order"][0]
    times = {m: [r["wall_s"] for r in report["runs"] if r["mode"] == m] for m in modes}
    report["median_wall_s"] = {m: statistics.median(v) for m, v in times.items()}
    report["paired_ratios"] = {}
    pairs = [("fortran2", "cpp2"), ("cpp2", "fortran5"), ("cpp2", "fortran6"),
             ("fortran2", "fortran5"), ("fortran2", "fortran6")]
    pairs += [("cpp2", "cpp5"), ("cpp2", "cpp6"), ("cpp5", "fortran5"), ("cpp6", "fortran6")]
    pairs += [("original2", mode) for mode in ("cpp2", "cpp5", "cpp6")]
    for a, b in pairs:
        if a not in times or b not in times:
            continue
        ratios = [x / y for x, y in zip(times[a], times[b], strict=True)]
        report["paired_ratios"][f"{a}/{b}"] = {"rounds": ratios, "median": statistics.median(ratios)}


def validate(work, report, reference):
    base = work / "1-cpp2"
    history = step_history(base)
    time_grid = [row[:3] for row in history]
    first_files = {}
    per_mode = {}
    original_errors = {}
    if reference:
        # Descriptions of the newly selectable smoothers can differ in older input files.
        def namelists(case):
            return {p.name: [line.split("!", 1)[0].rstrip() for line in p.read_text().splitlines()
                             if line.split("!", 1)[0].strip()] for p in (case / "xinp").iterdir() if p.is_file()}
        if namelists(reference) != namelists(base) or step_history(reference) != history:
            raise ValueError("Original C++ reference has different inputs or step history")
    for run in report["runs"]:
        mode = run["mode"]
        case = work / f"{run['round']}-{mode}"
        files, timeline, steps = results(case, 4)
        rows = step_history(case)
        if len(files) != 29 or steps != 610 or [r[:3] for r in rows] != time_grid:
            raise ValueError(f"Incomplete or different printed time-step history in {case}")
        info = (case / "info").read_text()
        for label, dimensions in [("nx/y/z", (64, 64, 64)), ("npx/y/z", (1, 2, 2))]:
            match = re.search(rf"{label}\s*=\s*(\d+)\s+(\d+)\s+(\d+)", info)
            if not match or tuple(map(int, match.groups())) != dimensions:
                raise ValueError(f"Unexpected {label} in {case}")
        run["repeats_first_outputs_byte_for_byte"] = files == first_files.setdefault(mode, files)
        run["history_sha256"] = timeline
        run["steps"] = steps
        run["scientific_files"] = len(files)
        run["printed_step_times_dt_and_pressure_history_match_cpp2"] = rows == history
        record = records(case / "flow/fl00300.q")
        next(record)  # grid dimensions
        run["final_physical_time"] = struct.unpack("=4d", next(record))[-1]
        record.close()
        run["stage_iterations"] = sum(int(c) for row in rows for c in row[3:])
        if mode in {"cpp5", "cpp6"} and f"fortran{mode[-1]}" in report["order"][0]:
            donor = work / f"{run['round']}-fortran{mode[-1]}"
            donor_rows = step_history(donor)
            run["same_mode_fortran_history_matches"] = rows == donor_rows
            run["substeps_with_different_iteration_count_vs_same_mode_fortran"] = sum(
                a != b for row, other in zip(rows, donor_rows, strict=True)
                for a, b in zip(row[3:], other[3:], strict=True)
            )
            run["per_file_error_vs_same_mode_fortran"] = compare_outputs(donor, case)
        if mode in {"cpp5", "cpp6"}:
            run["fallbacks_to_pgs"] = info.count("spectral pressure fallback to PGS")
            with (case / "rsd.csv").open() as fp:
                residuals = csv.reader(fp)
                next(residuals)
                run["max_logged_third_stage_relative_residual"] = max(
                    float(final) / float(initial) for _, initial, final, _ in residuals if float(initial)
                )
        run["max_absolute_error_vs_cpp2"] = update_errors(base, case, per_mode.setdefault(mode, {}))
        if reference:
            run["max_absolute_error_vs_cpp_original"] = update_errors(
                reference, case, original_errors.setdefault(mode, {})
            )
            run["passes_original_per_file_1e-9"] = run["max_absolute_error_vs_cpp_original"] <= 1e-9
            if mode == "cpp2" and not run["passes_original_per_file_1e-9"]:
                raise ValueError(f"Default C++ mode exceeds the original-output tolerance in {case}")
    report["max_absolute_errors_vs_cpp2"] = per_mode
    if reference:
        report["max_absolute_errors_vs_cpp_original"] = original_errors


def update_errors(reference, case, maxima):
    errors = compare_outputs(reference, case)
    for name, error in errors.items():
        maxima[name] = max(maxima.get(name, 0.0), error)
    return max(errors.values())


if __name__ == "__main__":
    main()
