// io_ports.h
#pragma once
#include <stdint.h>

namespace _io_ports {
    inline uint8_t inb(uint16_t port) {
        uint8_t ret;
        asm volatile ("inb %1, %0" : "=a"(ret) : "dN"(port));
        return ret;
    }

    inline void outb(uint16_t port, uint8_t val) {
        asm volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
    }

    namespace internal {
        uint8_t read_scancode() {
            // Wait until bit 0 (output buffer status) is set
            while (!(_io_ports::inb(0x64) & 0x01)) { }
            return _io_ports::inb(0x60);
        }

        const char scancode_set1[128] = {
            0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
            '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,
            'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
            'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '  // can be extended
        };
    }

    inline void refresh() {
        internal::read_scancode();
    }
}