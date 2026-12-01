#pragma once
#include <algorithm>
#include <array>
#include <chrono>

namespace local_mpi {
    // Calibrate each process on the CPU where the MPI launcher placed it. A
    // double-precision stencil has the arithmetic and cache access of a smoother.
    inline double stencil_throughput() {
        constexpr int n = 4096, passes = 256;
        std::array<double, n + 2> a{}, b{};
        for (int i = 1; i <= n; ++i)
            a[i] = 0.01 * ((17 * i + i / 7) % 97);
        std::array<double, 5> rates;
        static volatile double sample;
        for (double &rate : rates) {
            auto start = std::chrono::steady_clock::now();
            double *u = a.data(), *v = b.data();
            for (int pass = 0; pass < passes; ++pass) {
#pragma omp simd
                for (int i = 1; i <= n; ++i)
                    v[i] = 0.5 * u[i] + 0.25 * (u[i - 1] + u[i + 1]);
                std::swap(u, v);
            }
            sample = u[n / 2];
            double seconds =
                std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            rate = n * passes / std::max(seconds, 1.e-12);
        }
        std::sort(rates.begin(), rates.end());
        return rates[rates.size() / 2];
    }
} // namespace local_mpi
