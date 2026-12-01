#!/usr/bin/env python3
"""Build two C++ revisions and time the complete exe case on the same set of Linux CPUs."""

import argparse
import hashlib
import json
import math
import os
import re
import shutil
import statistics
import struct
import subprocess
import sys
import time
from array import array
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEST = ROOT / "test"


def save(path, obj):
    path.write_text(json.dumps(obj, indent=2, ensure_ascii=False) + "\n")


def cpu_ticks(cpu=None):
    key = "cpu " if cpu is None else f"cpu{cpu} "
    line = next(
        line
        for line in Path("/proc/stat").read_text().splitlines()
        if line.startswith(key)
    )
    return [int(x) for x in line.split()[1:9]]


def rank_run(cpus, binary):
    rank = int(os.environ["OMPI_COMM_WORLD_LOCAL_RANK"])
    cpu = cpus[rank]
    os.sched_setaffinity(0, {cpu})
    before = cpu_ticks(cpu)
    child = subprocess.Popen([binary])
    os.waitid(os.P_PID, child.pid, os.WEXITED | os.WNOWAIT)
    sched = Path(f"/proc/{child.pid}/schedstat").read_text().split()
    _, status, used = os.wait4(child.pid, 0)
    child.returncode = os.waitstatus_to_exitcode(status)
    after = cpu_ticks(cpu)
    # Guest fields are already included in user/nice in /proc/stat.
    delta = [v - u for u, v in zip(before, after)]
    busy = sum(delta[:3] + delta[5:7]) / os.sysconf("SC_CLK_TCK")
    cpu_seconds = used.ru_utime + used.ru_stime
    save(
        Path(f"rank-{rank}.json"),
        {
            "mpi_local_rank": rank,
            "cpu": cpu,
            "process_cpu_s": cpu_seconds,
            "other_busy_on_cpu_s_estimate": max(0.0, busy - cpu_seconds),
            "runqueue_wait_s": int(sched[1]) * 1e-9,
            "steal_s": delta[7] / os.sysconf("SC_CLK_TCK"),
        },
    )
    return child.returncode


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def step_history(directory):
    rows = []
    for line in (directory / "info").read_text().splitlines():
        if len(line) != 48 or not line[:8].strip().isdigit():
            continue
        # The three I3 iteration counts have no separator at 100 or above.
        # Skip the CPU timing field as it varies between runs.
        rows.append(
            [line[:8].strip(), line[8:18].strip(), line[18:28].strip()]
            + [line[i : i + 3].strip() for i in (39, 42, 45)]
        )
    return rows


def results(directory, rank_count):
    files = {
        str(p.relative_to(directory)): digest(p)
        for p in sorted(directory.rglob("*"))
        if p.suffix in {".q", ".bin", ".xyz", ".csv"}
    }
    rows = step_history(directory)
    if not rows or [int(row[0]) for row in rows] != list(range(1, len(rows) + 1)):
        raise RuntimeError(f"Incomplete time-step history in {directory}")
    if float(rows[-1][1]) < 30 or not all(
        (directory / p).is_file()
        for p in (
            "flow/fl00300.q",
            "favg/afl.q",
            *(f"rstt/rstt.{rank:04d}.bin" for rank in range(rank_count)),
            *(f"favg/favg.{rank:04d}.bin" for rank in range(rank_count)),
        )
    ):
        raise RuntimeError(
            f"The simulation did not produce its final outputs in {directory}"
        )
    return files, hashlib.sha256(json.dumps(rows).encode()).hexdigest(), len(rows)


def configure(source, target, name):
    shutil.copytree(source, target)
    if name == "variable":
        path = target / "vinp.nml"
        contents = path.read_text()
        for key, values in [
            ("inob", "1"),
            ("ep", "0.2"),
            ("xbc(1:6,1)", "0., 0., 0., 0., 1.2, 0.8"),
        ]:
            pattern = rf"^(\s*{re.escape(key)}\s*=\s*)[^!\n]*?,(?=\s*(?:!|$))"
            contents, count = re.subn(
                pattern,
                lambda m, value=values: m[1] + value + ",",
                contents,
                flags=re.MULTILINE,
            )
            if count != 1:
                raise RuntimeError(f"Expected one assignment to {key} in {path}")
        path.write_text(contents)


def density_evidence(directory):
    def read(path):
        with path.open("rb") as stream:

            def record():
                (n,) = struct.unpack("=i", stream.read(4))
                data = stream.read(n)
                if len(data) != n or struct.unpack("=i", stream.read(4)) != (n,):
                    raise ValueError(f"Invalid Fortran record in {path}")
                return data

            shape = struct.unpack("=3i", record())
            physical_time = struct.unpack("=4d", record())[-1]
            n = shape[0] * shape[1] * shape[2]
            data = record()
            if len(data) != 5 * n * 8:
                raise ValueError(f"Expected five double-precision fields in {path}")
            rho = array("d")
            rho.frombytes(data[4 * n * 8 :])
            return physical_time, shape, rho

    files = sorted((directory / "flow").glob("fl*.q"))
    t0, shape, a = read(files[0])
    t1, shape1, b = read(files[-1])
    if shape != shape1:
        raise ValueError("Flow output dimensions changed")
    point = max(range(len(a)), key=lambda i: abs(a[i] - b[i]))
    return {
        "times": [t0, t1],
        "spatial_ranges": [[min(a), max(a)], [min(b), max(b)]],
        "max_time_difference": abs(a[point] - b[point]),
        "grid_point_zero_based": [
            point % shape[0],
            (point // shape[0]) % shape[1],
            point // (shape[0] * shape[1]),
        ],
        "values_at_point": [a[point], b[point]],
    }


def set_layout(source, layout):
    path = source / "modc_al.hpp"
    contents = path.read_text()
    for axis, parts in zip("xyz", layout, strict=True):
        pattern = rf"(inline constexpr int np{axis} = )\d+(;)"
        contents, count = re.subn(
            pattern, lambda m, count=parts: m[1] + str(count) + m[2], contents
        )
        if count != 1:
            raise ValueError(f"Could not set np{axis} in {path}")
    path.write_text(contents)


def build(label, revision, directory, jobs, env, layout):
    target = directory / label
    target.mkdir()
    if label == "baseline":
        archive = subprocess.check_output(
            ["git", "archive", revision, "src", "exe/xinp"], cwd=ROOT
        )
        subprocess.run(["tar", "-x", "-C", target], input=archive, check=True)
    else:
        shutil.copytree(
            ROOT / "src",
            target / "src",
            ignore=shutil.ignore_patterns("build", "lmn3d"),
        )
    source = target / "src"
    set_layout(source, layout)
    hashes = {p.name: digest(p) for p in sorted(source.iterdir()) if p.is_file()}
    save(target / "sources.json", hashes)
    with (target / "build.log").open("w") as log:
        subprocess.run(
            ["make", f"-j{jobs}"],
            cwd=source,
            env=env,
            stdout=log,
            stderr=subprocess.STDOUT,
            check=True,
        )
    return source / "lmn3d"


def probe_cores(binary, cpus, env):
    pending = [
        subprocess.Popen([binary, str(cpu)], stdout=subprocess.PIPE, text=True, env=env)
        for cpu in cpus
    ]
    samples = []
    for cpu, proc in zip(cpus, pending, strict=True):
        output, _ = proc.communicate()
        if proc.returncode or not output:
            raise RuntimeError(f"Could not probe CPU {cpu}")
        sample = json.loads(output)
        if sample["cpu"] != cpu:
            raise RuntimeError(f"Core probe affinity mismatch for CPU {cpu}")
        samples.append(sample)
    return samples


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--tolerance",
        type=float,
        help="maximum absolute error (default 1e-9 for variable, zero for exe)",
    )
    parser.add_argument("--baseline", default="8347085")
    parser.add_argument("--case", choices=("variable", "exe"), default="variable")
    parser.add_argument(
        "--layout",
        default="1,2,2",
        help="Cartesian MPI dimensions shared by both builds",
    )
    parser.add_argument("--cores", default="4,5,6,7")
    parser.add_argument("--pairs", type=int, default=4)
    parser.add_argument("--jobs", type=int, default=8)
    args = parser.parse_args()
    from compare import compare_outputs

    cpus = [int(x) for x in args.cores.split(",")]
    layout = [int(x) for x in args.layout.split(",")]
    if len(layout) != 3 or any(x < 1 or 64 % x or (64 // x) % 4 for x in layout):
        parser.error(
            "Each partition must contain a multiple of four cells for the three multigrid levels"
        )
    rank_count = math.prod(layout)
    if (
        len(set(cpus)) != rank_count
        or len(cpus) != rank_count
        or not set(cpus) <= os.sched_getaffinity(0)
    ):
        parser.error(
            "Provide one distinct available CPU per rank in the selected layout"
        )
    if args.pairs < 1 or args.jobs < 1:
        parser.error("pairs and jobs must be positive")
    revision = subprocess.check_output(
        ["git", "rev-parse", args.baseline], cwd=ROOT, text=True
    ).strip()
    directory = TEST / "runs" / time.strftime("%Y%m%d-%H%M%S")
    directory.mkdir(parents=True)
    scratch = directory / "tmp"
    scratch.mkdir()
    env = dict(
        os.environ, TMPDIR=str(scratch), OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1"
    )
    probe = directory / "core-probe"
    subprocess.run(
        [
            "c++",
            "-O3",
            "-march=native",
            "-fopenmp-simd",
            "-std=c++17",
            str(TEST / "core_probe.cpp"),
            "-o",
            str(probe),
        ],
        env=env,
        check=True,
    )
    binaries = {
        label: build(label, revision, directory, args.jobs, env, layout)
        for label in ("baseline", "candidate")
    }
    inputs = directory / "baseline/exe/xinp"
    if {p.name: digest(p) for p in inputs.iterdir()} != {
        p.name: digest(p) for p in (ROOT / "exe/xinp").iterdir()
    }:
        raise RuntimeError("current exe inputs differ from the selected baseline")
    inputs_for_run = directory / "xinp"
    configure(inputs, inputs_for_run, args.case)
    inputs = inputs_for_run
    tolerance = (
        args.tolerance
        if args.tolerance is not None
        else (1e-9 if args.case == "variable" else 0.0)
    )
    if not (0.0 <= tolerance < float("inf")):
        parser.error("tolerance must be finite and nonnegative")
    reference = None
    reference_case = None
    records = []
    summary = {
        "case": args.case,
        "max_allowed_absolute_error": tolerance,
        "revision": revision,
        "cores": cpus,
        "mpi_layout": layout,
        "source_manifests": {
            label: digest(directory / label / "sources.json") for label in binaries
        },
        "mpi": subprocess.check_output(
            ["mpicxx", "--showme:version"], text=True
        ).strip(),
        "mpi_yield_when_idle": env.get("OMPI_MCA_mpi_yield_when_idle", "MPI default"),
        "pairs": args.pairs,
        "timing": "monotonic wall time for mpirun through exit, including initialization and all output",
        "compiler": subprocess.check_output(
            ["mpicxx", "--version"], text=True
        ).splitlines()[0],
        "inputs": {p.name: digest(p) for p in sorted(inputs.iterdir())},
        "runs": records,
    }
    print(directory, flush=True)
    for pair in range(1, args.pairs + 1):
        order = ["baseline", "candidate"] if pair % 2 else ["candidate", "baseline"]
        for label in order:
            case = directory / f"{pair}-{label}"
            case.mkdir()
            shutil.copytree(inputs, case / "xinp")
            command = [
                "mpirun",
                "--bind-to",
                "none",
                "-n",
                str(rank_count),
                sys.executable,
                str(Path(__file__).resolve()),
                "--rank",
                args.cores,
                str(binaries[label]),
            ]
            core_rates = probe_cores(probe, cpus, env)
            load_before = os.getloadavg()
            host_before = cpu_ticks()
            with (case / "run.log").open("w") as log:
                start = time.perf_counter()
                subprocess.run(
                    command,
                    cwd=case,
                    env=env,
                    stdout=log,
                    stderr=subprocess.STDOUT,
                    check=True,
                )
                seconds = time.perf_counter() - start
            host_after = cpu_ticks()
            load_after = os.getloadavg()
            core_rates_after = probe_cores(probe, cpus, env)
            host_delta = [a - b for a, b in zip(host_after, host_before)]
            busy_seconds = sum(host_delta[:3] + host_delta[5:7]) / os.sysconf(
                "SC_CLK_TCK"
            )
            ranks = [
                json.loads(p.read_text()) for p in sorted(case.glob("rank-*.json"))
            ]
            if sorted(r["cpu"] for r in ranks) != sorted(cpus):
                raise RuntimeError(f"Missing or unexpected rank affinity in {case}")
            other_cpu = (
                max(0.0, busy_seconds - sum(r["process_cpu_s"] for r in ranks))
                / seconds
            )
            computed = results(case, rank_count)
            if reference is None:
                # Inspect the reference fields even when subsequent runs match byte for byte.
                compare_outputs(case, case)
                reference = computed
                reference_case = case
                save(
                    directory / "reference.json",
                    {"outputs": computed[0], "history_hash": computed[1]},
                )
                summary["density"] = density_evidence(case)
                if args.case == "variable" and (
                    summary["density"]["max_time_difference"] == 0
                    or any(lo == hi for lo, hi in summary["density"]["spatial_ranges"])
                ):
                    raise RuntimeError(
                        "Expected density variation across space and time"
                    )
            if reference[0].keys() != computed[0].keys() or computed[2] != reference[2]:
                raise RuntimeError(
                    f"output set or number of time steps differs in {case}"
                )
            identical_files = sum(h == computed[0][p] for p, h in reference[0].items())
            errors = {p: 0.0 for p in computed[0]}
            if identical_files != len(errors):
                errors = compare_outputs(reference_case, case)
            maximum = max(errors.values())
            save(case / "accuracy.json", errors)
            if maximum > tolerance or (tolerance == 0 and computed != reference):
                raise RuntimeError(
                    f"numerical mismatch in {case}: maximum absolute error {maximum}"
                )

            if computed[1] != reference[1]:
                for x, y in zip(
                    step_history(case), step_history(reference_case), strict=True
                ):
                    if x[0] != y[0] or any(
                        abs(float(x[d]) - float(y[d])) > tolerance for d in (1, 2)
                    ):
                        raise RuntimeError(
                            f"simulated time or step size differs in {case}"
                        )
            records.append(
                {
                    "pair": pair,
                    "version": label,
                    "wall_s": seconds,
                    "steps": computed[2],
                    "validated_files": len(computed[0]),
                    "byte_identical_files": identical_files,
                    "max_absolute_error": maximum,
                    "identical_iteration_history": computed[1] == reference[1],
                    "history_sha256": computed[1],
                    "loadavg_before": load_before,
                    "loadavg_after": load_after,
                    "other_host_busy_cpu_equivalent": other_cpu,
                    "ranks": ranks,
                    "core_probe_before": core_rates,
                    "core_probe_after": core_rates_after,
                }
            )
            save(directory / "summary.json", summary)
            print(f"{pair} {label} {seconds:.3f} s", flush=True)
    pairs = []
    for i in range(1, args.pairs + 1):
        times = {r["version"]: r["wall_s"] for r in records if r["pair"] == i}
        pairs.append(times["baseline"] / times["candidate"])
    medians = {
        label: statistics.median(r["wall_s"] for r in records if r["version"] == label)
        for label in binaries
    }
    summary.update(
        paired_speedups=pairs,
        median_paired_speedup=statistics.median(pairs),
        min_paired_speedup=min(pairs),
        max_paired_speedup=max(pairs),
        conservative_ratio=min(
            r["wall_s"] for r in records if r["version"] == "baseline"
        )
        / max(r["wall_s"] for r in records if r["version"] == "candidate"),
        median_seconds=medians,
        ratio_of_medians=medians["baseline"] / medians["candidate"],
    )
    save(directory / "summary.json", summary)
    print("Speedups", pairs, flush=True)


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[1] == "--rank":
        sys.exit(rank_run([int(x) for x in sys.argv[2].split(",")], sys.argv[3]))
    main()
