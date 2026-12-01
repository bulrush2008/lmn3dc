#!/bin/bash
cd -- "$(dirname -- "$0")" || exit 1
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1 BLIS_NUM_THREADS=1 MKL_NUM_THREADS=1
exec mpirun -n 4 ./lmn3d
