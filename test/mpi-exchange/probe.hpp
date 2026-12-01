#pragma once
#include <cstddef>
#include <cstdint>
extern "C" int lmn_set_stage(int);
extern "C" std::uint64_t lmn_clock();
extern "C" void lmn_shared_end(std::uint64_t, int);
extern "C" void lmn_shared_face(std::size_t);
struct ExchangeStage {
    int previous;
    explicit ExchangeStage(int stage) : previous(lmn_set_stage(stage)) {}
    ~ExchangeStage() { lmn_set_stage(previous); }
};
struct SharedSyncTime {
    int peer;
    std::uint64_t start;
    explicit SharedSyncTime(int p) : peer(p), start(lmn_clock()) {}
    ~SharedSyncTime() { lmn_shared_end(start, peer); }
};
