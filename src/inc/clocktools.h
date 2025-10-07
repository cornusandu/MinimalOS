#pragma once

#include <stdint.h>

namespace kstd::clocktools::internal {
    static inline uint64_t rdtsc() {
        uint32_t lo, hi;
        asm volatile ("rdtsc" : "=a"(lo), "=d"(hi));
        return ((uint64_t)hi << 32) | lo;
    }
}

namespace kstd::clocktools {
    using namespace kstd::clocktools::internal;
    
    void sleep_tsc(double seconds, double cpu_mhz = 2000.0) { // assume 2 GHz
        uint64_t start = rdtsc();
        uint64_t end = start + (uint64_t)(seconds * cpu_mhz * 1'000'000);
        while (rdtsc() < end) {
            asm volatile("pause"); // low-power hint
        }
    }
}