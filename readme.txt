lmn3d 的 C++17 等价翻译

基于 lmn3d/src 的等价翻译，原 Fortran 源码、输入和结果保留（对应 lmn3d.7.13 版本）。
40 个 Fortran 源文件分别对应 40 个 C++ 源文件；另有必要的语言适配层。
保留原数组上下界、列主序、计算公式、循环顺序、MPI 通信及文件格式。

依赖：GCC C++17 编译器、MPI 开发与运行环境（mpicxx、mpirun）。

编译、复制和运行：
    cd src
    make
    cp lmn3d ../exe/
    cd ../exe
    ./job.sh

也可以在 exe/ 中直接执行：mpirun -n 4 ./lmn3d
可执行文件仍叫 lmn3d；在 exe/ 中读取 xinp/，并写出计算结果。
job.sh 的进程数与 modc_al.hpp 中 npx*npy*npz 一致，当前为 4。
网格及编译前设置仍在 modc_al.hpp；运行时设置仍在 xinp/*.nml。
make clean 在 src/ 中清理编译产物，在 exe/ 中清理计算结果。

校准对象是原 lmn3d/exe 的完整 64x64x64、1x2x2 分区算例。
数值比较要求最大绝对误差等于 0，CPU 计时不参与比较。

验证时本环境不允许 MPI 创建普通监听套接字，使用了临时的本地
socketpair 转接工具启动真实 Open MPI；该工具不参与求解器构建，
也不属于交付源码。正常 MPI 环境直接使用上述运行命令。

原 initfq 的部分未启用扰动分支使用未声明的 xt，按原文保留。
原 vsec.nml 的部分数组范围与编译常量不符，现有算例 isec=0，不读取它。
本次数值校准范围是现有算例及其重启续算。

性能实现说明（2026-10-19）：
在热过程中将数组切片赋值展开为保持原次序的直接下标循环，消除重复视图管理、
通用索引和不必要的临时缓冲；保留列主序、浮点表达式、递推次序和 MPI 通信。
原算例（含平均场与重启）的校准及效率记录见 docs/optimization-result.txt。
可用 python3 docs/verify_performance.py 重做 4 核、100 步的顺序比较；
该工具在临时副本中编译和运行，不修改 src 源码或 exe 算例。
