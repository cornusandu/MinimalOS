#pragma once

#include <stdint.h>

namespace _alloc_internal {
    uint8_t* heap_start;
    uint8_t* heap_end;
    uint8_t* heap_current;
}

namespace kstd {
    extern "C" void init_heap(uint8_t* start, uint8_t* end) {
        _alloc_internal::heap_start = start;
        _alloc_internal::heap_end = end;
        _alloc_internal::heap_current = start;
    }

    extern "C" void* kmalloc(uint64_t size) {
        if (_alloc_internal::heap_current + size >= _alloc_internal::heap_end)
            return 0; // out of memory
        void* addr = _alloc_internal::heap_current;
        _alloc_internal::heap_current += size;
        return addr;
    }
}