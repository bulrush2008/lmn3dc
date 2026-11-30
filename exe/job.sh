#!/bin/bash
cd -- "$(dirname -- "$0")" || exit 1
mpirun -n 4 ./lmn3d
