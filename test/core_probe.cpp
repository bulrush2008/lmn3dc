#include "../src/core_speed.hpp"
#include <cstdio>
#include <cstdlib>
#include <sched.h>
#if defined(__i386__) || defined(__x86_64__)
#include <cpuid.h>
#endif

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  int cpu = std::atoi(argv[1]);
  if (cpu < 0 || cpu >= CPU_SETSIZE)
    return 2;
  cpu_set_t set;
  CPU_ZERO(&set);
  CPU_SET(cpu, &set);
  if (sched_setaffinity(0, sizeof(set), &set) != 0)
    return 1;
  const char *kind = "unreported";
#if defined(__i386__) || defined(__x86_64__)
  if (__get_cpuid_max(0, nullptr) >= 0x1a) {
    unsigned a, b, c, d;
    __cpuid_count(0x1a, 0, a, b, c, d);
    if ((a >> 24) == 0x40)
      kind = "Core";
    else if ((a >> 24) == 0x20)
      kind = "Atom";
  }
#endif
  std::array<double, 7> rates;
  for (double &rate : rates)
    rate = local_mpi::stencil_throughput() / 1.e6;
  std::sort(rates.begin(), rates.end());
  std::printf(
      "{\"cpu\":%d,\"hardware_core_type\":\"%s\","
      "\"median_million_updates_per_s\":%.3f,\"min\":%.3f,\"max\":%.3f}\n",
      sched_getcpu(), kind, rates[3], rates.front(), rates.back());
}
