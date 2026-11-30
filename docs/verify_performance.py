#!/usr/bin/env python3
"""Compare Fortran and C++ on four cores, sequentially, without changing cases."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time


def save_json(path, value):
    path.write_text(json.dumps(value, indent=4, ensure_ascii=False) + "\n")


def source_files(source):
    return sorted(path for path in source.iterdir() if path.is_file()
                  and (path.suffix in (".F90", ".cpp", ".hpp")
                       or path.name == "makefile"))


def hashes(paths):
    return {path.name: hashlib.sha256(path.read_bytes()).hexdigest() for path in paths}


def add_timer(source, language):
    path = source / ("main.F90" if language == "fortran" else "main.cpp")
    text = path.read_text()
    if language == "fortran":
        text = text.replace(
            "    logical                             :: alive",
            "    real(nkdr) :: bench_start, bench_elapsed, bench_max\n"
            "    logical                             :: alive", 1)
        text = text.replace(
            "    ns = 0",
            "    call MPI_Barrier(comm3d,ierr)\n"
            "    bench_start = MPI_Wtime()\n    ns = 0", 1)
        text = text.replace(
            "    ! Main Loop for Time Integration Above >>>>>",
            "    bench_elapsed = MPI_Wtime() - bench_start\n"
            "    call MPI_Reduce(bench_elapsed,bench_max,1,MPI_DOUBLE_PRECISION,MPI_MAX,0,comm3d,ierr)\n"
            "    if (myid == 0) write(*,'(a,i0,a,f20.12)') "
            '"BENCH_STEPS=",ns," LOOP_WALL_SECONDS=",bench_max\n'
            "    ! Main Loop for Time Integration Above >>>>>", 1)
    else:
        text = text.replace(
            "    ns = 0;",
            "    MPI_Barrier(comm3d);\n"
            "    double bench_start = MPI_Wtime();\n    ns = 0;", 1)
        text = text.replace(
            "    file_open_close((-1));",
            "    double bench_elapsed = MPI_Wtime() - bench_start;\n"
            "    double bench_max = 0;\n"
            "    MPI_Reduce(&bench_elapsed, &bench_max, 1, MPI_DOUBLE, MPI_MAX, 0, comm3d);\n"
            '    if (myid == 0) std::cout << "BENCH_STEPS=" << ns '
            '<< " LOOP_WALL_SECONDS=" << std::setprecision(17) << bench_max << std::endl;\n'
            "    file_open_close((-1));", 1)
    assert text.count("bench_start = MPI_Wtime()") == 1
    assert text.count("BENCH_STEPS=") == 1
    path.write_text(text)


def result_hashes(directory):
    return {str(path.relative_to(directory)): hashlib.sha256(path.read_bytes()).hexdigest()
            for path in sorted(directory.rglob("*")) if path.is_file()
            and path.suffix in (".bin", ".q", ".xyz", ".csv")}


def history(path):
    rows = []
    for line in path.read_text().splitlines():
        fields = line.split()
        if len(fields) == 7 and fields[0].isdigit():
            rows.append(fields[:3] + fields[4:])
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repeat", type=int, default=3)
    parser.add_argument("--cores", default="0,1,2,3")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--broker", type=Path,
                        help="Optional local MPI launcher wrapper for the restricted environment")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    cores = [int(value) for value in args.cores.split(",")]
    assert len(cores) == 4 and len(set(cores)) == 4
    assert set(cores) <= os.sched_getaffinity(0)
    assert args.repeat > 0 and args.jobs > 0
    os.sched_setaffinity(0, set(cores))
    project = Path(__file__).resolve().parent.parent
    sources = {"fortran": project.parent / "lmn3d/src", "cpp": project / "src"}
    original = {lang: hashes(source_files(source)) for lang, source in sources.items()}
    inputs = project / "exe/xinp"
    input_hashes = hashes(sorted(inputs.glob("*.nml")))
    output = args.output or project / "docs" / time.strftime("benchmark-%Y%m%d-%H%M%S")
    output = output.resolve()
    output.mkdir(parents=True, exist_ok=False)
    save_json(output / "sources.json", original)
    shutil.copytree(inputs, output / "xinp")
    env = os.environ.copy()
    env.update(OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
    timings = []
    try:
        with tempfile.TemporaryDirectory(prefix="lmn3d-verify-") as temporary:
            work = Path(temporary)
            rank_script = work / "rank.sh"
            rank_script.write_text(
                "#!/bin/bash\ncores=(" + " ".join(str(core) for core in cores) + ")\n"
                'exec taskset -c "${cores[$OMPI_COMM_WORLD_LOCAL_RANK]}" "$@"\n')
            rank_script.chmod(0o755)
            for lang, source in sources.items():
                target = work / lang / "src"
                target.mkdir(parents=True)
                for path in source_files(source):
                    shutil.copy2(path, target / path.name)
                add_timer(target, lang)
                command = ["make"] if lang == "fortran" else ["make", f"-j{args.jobs}"]
                with (output / f"{lang}-build.log").open("w") as log:
                    subprocess.run(command, cwd=target, stdout=log, stderr=subprocess.STDOUT,
                                   check=True, env=env, timeout=1200)
            for group in range(1, args.repeat + 1):
                expected = expected_history = None
                for lang in ("fortran", "cpp"):
                    label = f"{group}-{lang}"
                    directory = work / label
                    directory.mkdir()
                    shutil.copytree(inputs, directory / "xinp")
                    nml = directory / "xinp/vinp.nml"
                    text, count = re.subn(r"(?m)^(etime\s*=\s*)[\d.eEdD+-]+",
                                          lambda match: match[1] + "4.95", nml.read_text())
                    assert count == 1
                    nml.write_text(text)
                    binary = work / lang / "src/lmn3d"
                    command = ["mpirun", "--bind-to", "none"]
                    if args.broker:
                        command = ["python3", str(args.broker.resolve())] + command
                        command += ["--mca", "btl", "self,sm", "--mca", "pml", "ob1"]
                    command += ["-n", "4", str(rank_script), str(binary)]
                    begin = time.perf_counter()
                    with (output / f"{label}-run.log").open("w") as log:
                        subprocess.run(command, cwd=directory, env=env, stdout=log,
                                       stderr=subprocess.STDOUT, check=True, timeout=1200)
                    process_seconds = time.perf_counter() - begin
                    match = re.search(r"BENCH_STEPS=(\d+) LOOP_WALL_SECONDS=\s*([.\d]+)",
                                      (output / f"{label}-run.log").read_text())
                    assert match and int(match[1]) == 100, label
                    computed = result_hashes(directory)
                    trajectory = history(directory / "info")
                    assert len(trajectory) == 100, label
                    if lang == "fortran":
                        expected, expected_history = computed, trajectory
                    else:
                        assert computed == expected, f"Result mismatch: {label}"
                        assert trajectory == expected_history, f"History mismatch: {label}"
                    shutil.copy2(directory / "info", output / f"{label}-info.log")
                    record = {"group": group, "language": lang, "steps": 100,
                              "loop_seconds": float(match[2]), "process_seconds": process_seconds,
                              "result_files": len(computed), "sha256": computed}
                    timings.append(record)
                    save_json(output / f"{label}.json", record)
                    print(f"{label}: {record['loop_seconds']:.9f} s; 100 steps; "
                          f"{len(computed)} files", flush=True)
                    shutil.rmtree(directory)
            medians = {lang: statistics.median(row["loop_seconds"] for row in timings
                                               if row["language"] == lang)
                       for lang in sources}
            save_json(output / "summary.json", {
                "repeat": args.repeat, "mpi_ranks": 4, "cpu_ids": cores,
                "order_per_group": ["fortran", "cpp"], "steps": 100,
                "all_groups_byte_identical": True, "max_absolute_error": 0,
                "median_loop_seconds": medians,
                "cpp_to_fortran_ratio": medians["cpp"] / medians["fortran"],
                "timing": "MPI_Wtime, maximum over four ranks; compilation excluded",
                "includes": "normal output and final flow/restart writes",
            })
            print(json.dumps(medians), flush=True)
    finally:
        assert original == {lang: hashes(source_files(source)) for lang, source in sources.items()}
        assert input_hashes == hashes(sorted(inputs.glob("*.nml")))


if __name__ == "__main__":
    main()
