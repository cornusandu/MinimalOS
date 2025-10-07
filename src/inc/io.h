#pragma once

#include <stdint.h>
#include "io_ports.h"
#include "alloc.h"
#include "string.h"

namespace libio {
    namespace internal {
        uint64_t index = 0;
    }

    uint8_t print(const char* const text, uint64_t size, uint64_t offset = 0) {
        volatile uint16_t* vga = (unsigned short*)0xB8000;
        for (uint64_t i = 0; i < size; ++i) {
            if (text[i + offset] == '\0') return 0;
            vga[i + offset] = (0x0F << 8) | text[i];
        }
        return 2;
    }

    uint8_t _unsec_print(const char* const text, uint64_t size, uint64_t offset = 0) {
        volatile uint16_t* vga = (unsigned short*)0xB8000;
        for (uint64_t i = 0; i < size; ++i) {
            vga[i + offset] = (0x0F << 8) | text[i];
        }
        return 0;
    }
}

namespace kstd {

    void print(const char* const text) {
        libio::_unsec_print(text, kstd::strlen(text), libio::internal::index);
        libio::internal::index += kstd::strlen(text);
    }

    void print(const char* const text, uint64_t size) {
        libio::_unsec_print(text, size, libio::internal::index);
        libio::internal::index += size;
    }

    void printchar(const char text) {
        print(&text, 1);
    }
    void printchar(const char* const text) {
        print(text, 1);
    }

    char* getch() {
        _io_ports::refresh();

        char* addr = (char*) kstd::kmalloc(1);
        if (!addr) return nullptr;
        
        uint8_t scancode = 0;
        // wait for a valid keypress
        while (true) {
            scancode = _io_ports::inb(0x60);
            if (scancode & 0x80)
                continue; // skip key release events
            else
                break;
        }
    
        *addr = _io_ports::internal::scancode_set1[scancode];
        return addr;
    }
}
