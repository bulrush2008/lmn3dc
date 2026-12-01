"""Compare the solver's native Fortran records and tabulated diagnostics."""

import csv
import struct
from pathlib import Path

import numpy as np


def records(path):
    with path.open("rb") as stream:
        while marker := stream.read(4):
            (n,) = struct.unpack("=i", marker)
            if n < 0:
                raise ValueError(f"invalid record length in {path}")
            data = stream.read(n)
            if len(data) != n or stream.read(4) != marker:
                raise ValueError(f"incomplete Fortran record in {path}")
            yield data


def max_error(x, y, label):
    if x.shape != y.shape or not (np.isfinite(x).all() and np.isfinite(y).all()):
        raise ValueError(f"shape mismatch or nonfinite result in {label}")
    return float(np.max(np.abs(x - y), initial=0.0))


def compare_file(a, b):
    if a.suffix == ".csv":

        def read(p):
            with p.open() as f:
                rows = csv.reader(f)
                header = next(rows)
                return header, np.asarray(list(rows), dtype=np.float64)

        ha, x = read(a)
        hb, y = read(b)
        if ha != hb:
            raise ValueError(f"different columns in {a}")
        return max_error(x, y, a)
    maximum = 0.0
    for i, (left, right) in enumerate(zip(records(a), records(b), strict=True)):
        if i == 0 and not a.name.startswith("favg."):
            if left != right:
                raise ValueError(f"different grid dimensions in {a}")
            continue
        e = max_error(
            np.frombuffer(left, dtype="=f8"), np.frombuffer(right, dtype="=f8"), a
        )
        maximum = max(maximum, e)
    return maximum


def compare_outputs(baseline, candidate):
    def files(p):
        return {
            f.relative_to(p)
            for f in p.rglob("*")
            if f.suffix in {".q", ".xyz", ".bin", ".csv"}
        }

    names = files(baseline)
    if names != files(candidate):
        raise ValueError("different output file sets")
    return {
        str(name): compare_file(baseline / name, candidate / name)
        for name in sorted(names)
    }


if __name__ == "__main__":
    import argparse
    import json

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    args = parser.parse_args()
    print(json.dumps(compare_outputs(args.baseline, args.candidate), indent=2))
