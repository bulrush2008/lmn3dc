! Pass the C++ RK stage to the unmodified pressure module from ../lmn3d.
subroutine reference_pressure_init(comm, mode, limit, tolerance, lengths, gx, gy, gz, dx, dy, dz) bind(C)
    use iso_c_binding
    use mpi
    use modf_direct
    use vglobal
    implicit none
    integer(c_int), value :: comm, mode, limit
    real(c_double), value :: tolerance
    real(c_double), intent(in) :: lengths(2), gx(size(hxi)), gy(size(het)), gz(size(hze))
    real(c_double), intent(in) :: dx(size(hxil)), dy(size(hetl)), dz(size(hzel))
    integer :: coords(3)

    comm3d = comm
    call MPI_Comm_rank(comm3d, myid, ierr)
    call MPI_Comm_size(comm3d, nprocs, ierr)
    call MPI_Cart_coords(comm3d, myid, 3, coords, ierr)
    ipx = coords(1)
    jpy = coords(2)
    kpz = coords(3)
    call MPI_Cart_shift(comm3d, 0, 1, my_back, my_front, ierr)
    call MPI_Cart_shift(comm3d, 1, 1, my_west, my_east, ierr)
    call MPI_Cart_shift(comm3d, 2, 1, my_south, my_north, ierr)
    inob = 1
    smth = mode
    maxv = limit
    rerp = tolerance
    lx = lengths(1)
    ly = lengths(2)
    hxi = gx
    het = gy
    hze = gz
    hxil = dx
    hetl = dy
    hzel = dz
    call direct_init()
end subroutine

subroutine reference_pressure_solve(stage, time, gas, temperature, rx, ry, rz, rhs, solution, cycles, norms) bind(C)
    use iso_c_binding
    use mpi
    use modf_direct
    use modf_vadi, only: invrho_x, invrho_y, invrho_z
    use vglobal
    implicit none
    integer(c_int), value :: stage
    real(c_double), value :: time, gas
    real(c_double), intent(in) :: temperature(-1:nxl+2,-1:nyl+2,-1:nzl+2), rhs(nxl,nyl,nzl)
    real(c_double), intent(in) :: rx(nxl+1,nyl+1,nzl+1), ry(nxl+1,nyl+1,nzl+1), rz(nxl+1,nyl+1,nzl+1)
    real(c_double), intent(out) :: solution(-1:nxl+2,-1:nyl+2,-1:nzl+2), norms(2)
    integer(c_int), intent(out) :: cycles
    logical :: converged

    tot_time = time
    pt = gas
    tp = temperature
    invrho_x = rx(:,1:nyl,1:nzl)
    invrho_y = ry(1:nxl,:,1:nzl)
    invrho_z = rz(1:nxl,1:nyl,:)
    call direct_projection(rhs, stage, converged)
    if (.not. converged) call MPI_Abort(comm3d, 17, ierr)
    solution = fi
    cycles = vlp
    norms = [rsdi, rsdf]
end subroutine
