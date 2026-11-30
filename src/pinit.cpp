// C++17 translation of lmn3d/src/pinit.F90.
#include "lmn3d.hpp"
void pinit() {
    FArray<int, 1> dims({{{1, 3}}});
    FArray<int, 1> coords({{{1, 3}}});
    int reorder{};
    // pinit.F90:16
    dims(1) = npx;
    // pinit.F90:17
    dims(2) = npy;
    // pinit.F90:18
    dims(3) = npz;
    // pinit.F90:20
    f_assign(period.section(Range(1, 3)), [&](std::size_t _i) { return false; });
    // pinit.F90:22
    if ((ipd(1) == 1)) {
        period(1) = true;
    }
    // pinit.F90:23
    if ((ipd(2) == 1)) {
        period(2) = true;
    }
    // pinit.F90:24
    if ((ipd(3) == 1)) {
        period(3) = true;
    }
    // pinit.F90:26
    reorder = true;
    // pinit.F90:29
    ierr = MPI_Cart_create(MPI_COMM_WORLD, 3, f_ptr(dims), f_ptr(period), reorder, &comm3d);
    // pinit.F90:31
    ierr = MPI_Comm_size(comm3d, &nprocs);
    // pinit.F90:32
    ierr = MPI_Comm_rank(comm3d, &myid);
    // pinit.F90:34
    f_assign(coords.section(Range(1, 3)), [&](std::size_t _i) { return 0; });
    // pinit.F90:36
    ierr = MPI_Cart_coords(comm3d, myid, 3, f_ptr(coords));
    // pinit.F90:38
    ipx = coords(1);
    // pinit.F90:39
    jpy = coords(2);
    // pinit.F90:40
    kpz = coords(3);
    // pinit.F90:42
    ierr = MPI_Cart_shift(comm3d, 0, 1, &my_back, &my_front);
    // pinit.F90:43
    ierr = MPI_Cart_shift(comm3d, 1, 1, &my_west, &my_east);
    // pinit.F90:44
    ierr = MPI_Cart_shift(comm3d, 2, 1, &my_south, &my_north);
    // pinit.F90:46
    return ;
}
