#pragma once

namespace kstd {
    void halt_forever() {
        asm volatile("cli"); // Disable interrupts
        while (true) {
            asm volatile("hlt");
        }
    }

    void triple_fault() {
        asm volatile (
            "lidt (0)"   // Load a null IDT (invalid address)
            :
            :
            : "memory"
        );
        asm volatile ("int $0x03"); // Trigger a breakpoint interrupt
    }
}