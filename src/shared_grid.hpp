#pragma once
#include "core_speed.hpp"
#include "lmn3d.hpp"
#include <atomic>
#include <cstdint>
#include <thread>

namespace local_mpi {
    // Collective on the solver communicator, once while preparing a shared grid.
    inline const std::vector<double> &rank_throughputs() {
        static std::vector<double> speed;
        if (speed.empty()) {
            double local = stencil_throughput();
            speed.resize(nprocs);
            MPI_Allgather(&local, 1, MPI_DOUBLE, speed.data(), 1, MPI_DOUBLE, comm3d);
        }
        return speed;
    }

    // Two rank-local arrays in a shared MPI window, with publication between solver sweeps.
    class SharedGrid {
        MPI_Comm node = MPI_COMM_NULL;
        MPI_Win window = MPI_WIN_NULL;
        std::vector<double *> rank_data;
        std::size_t color_size{};
        bool tried{};
        struct alignas(64) Counter {
            std::atomic<std::uint64_t> value, next_block;
        };
        std::vector<Counter *> counters;
        std::uint64_t phase{};
        int rank_{};
        bool direct_sync{};

        public:
        bool direct() const {
            return active() && direct_sync;
        }
        bool active() const {
            return window != MPI_WIN_NULL;
        }

        void prepare(std::size_t cells) {
            if (tried)
                return;
            tried = true;
            if (nprocs <= 1)
                return;
            int rank, size;
            MPI_Comm_rank(comm3d, &rank);
            MPI_Comm_split_type(comm3d, MPI_COMM_TYPE_SHARED, rank, MPI_INFO_NULL, &node);
            MPI_Comm_size(node, &size);
            if (size != nprocs) {
                MPI_Comm_free(&node);
                return;
            }
            rank_ = rank;
            void *self = nullptr;
            color_size = cells;
            // A full cache line separates each synchronization word from the field.
            MPI_Comm_set_errhandler(node, MPI_ERRORS_RETURN);
            if (MPI_Win_allocate_shared(2 * cells * sizeof(double) + 128, 1, MPI_INFO_NULL, node,
                    &self, &window) != MPI_SUCCESS) {
                window = MPI_WIN_NULL;
                MPI_Comm_free(&node);
                return;
            }
            rank_data.resize(size);
            counters.resize(size);
            for (int r = 0; r < size; ++r) {
                MPI_Aint bytes;
                int unit;
                void *base;
                MPI_Win_shared_query(window, r, &bytes, &unit, &base);
                auto aligned = (reinterpret_cast<std::uintptr_t>(base) + 63) & ~std::uintptr_t(63);
                counters[r] = reinterpret_cast<Counter *>(aligned);
                rank_data[r] = reinterpret_cast<double *>(aligned + 64);
            }
            MPI_Win_lock_all(0, window);
            new (counters[rank])
                Counter{std::atomic<std::uint64_t>{0}, std::atomic<std::uint64_t>{0}};
            int *model = nullptr, present = 0;
            MPI_Win_get_attr(window, MPI_WIN_MODEL, &model, &present);
#if defined(__linux__) && (defined(__x86_64__) || defined(__aarch64__))
            direct_sync = present && *model == MPI_WIN_UNIFIED &&
                std::atomic<std::uint64_t>::is_always_lock_free;
#endif
            MPI_Win_sync(window);
            MPI_Barrier(node);
            MPI_Win_sync(window);
        }
        double *color(int rank, int c) const {
            return rank_data[rank] + color_size * c;
        }
        void reset_blocks() {
            counters[rank_]->next_block.store(0, std::memory_order_relaxed);
        }
        int claim_blocks(int leader, int count) {
            return static_cast<int>(
                counters[leader]->next_block.fetch_add(count, std::memory_order_relaxed));
        }
        int claim_rows(int owner, std::uint32_t epoch, int batch, int rows) {
            // The pressure barrier finishes the previous color. The first worker
            // reaching this partition starts its next queue without another barrier.
            auto &counter = counters[owner]->next_block;
            auto observed = counter.load(std::memory_order_relaxed);
            for (;;) {
                int first = (observed >> 32) == epoch ? int(std::uint32_t(observed)) : 0;
                if (first >= rows)
                    return rows;
                int past = first + std::min(batch, rows - first);
                std::uint64_t next = (std::uint64_t(epoch) << 32) | std::uint32_t(past);
                if (counter.compare_exchange_weak(observed, next, std::memory_order_relaxed))
                    return first;
            }
        }
        void sync() {
            if (direct_sync) {
                // On coherent unified windows these address-free atomics publish
                // the preceding color and prevent a rank overwriting a live color.
                counters[rank_]->value.store(++phase, std::memory_order_release);
                for (auto *peer : counters) {
                    unsigned spins = 0;
                    while (peer->value.load(std::memory_order_acquire) < phase) {
#if defined(__x86_64__)
                        __builtin_ia32_pause();
#endif
                        if (++spins == 4096) {
                            std::this_thread::yield();
                            spins = 0;
                        }
                    }
                }
                return;
            }
            MPI_Win_sync(window);
            MPI_Barrier(node);
            MPI_Win_sync(window);
        }
        // A pencil or a stencil only depends on the ranks that own its neighbors.
        template <std::size_t N> void sync_with(const std::array<int, N> &peers) {
            if (!direct_sync) {
                sync();
                return;
            }
            counters[rank_]->value.store(++phase, std::memory_order_release);
            for (int rank : peers) {
                if (rank == MPI_PROC_NULL || rank == rank_)
                    continue;
                unsigned spins = 0;
                while (counters[rank]->value.load(std::memory_order_acquire) < phase) {
#if defined(__x86_64__)
                    __builtin_ia32_pause();
#endif
                    if (++spins == 4096) {
                        std::this_thread::yield();
                        spins = 0;
                    }
                }
            }
        }
        void join() {
            MPI_Win_sync(window);
            MPI_Barrier(node);
            MPI_Win_sync(window);
        }
        void release() {
            if (!active()) {
                tried = false;
                return;
            }
            MPI_Barrier(node);
            counters[rank_]->~Counter();
            MPI_Win_unlock_all(window);
            MPI_Win_free(&window);
            MPI_Comm_free(&node);
            tried = false;
            phase = 0;
        }
    };
} // namespace local_mpi
