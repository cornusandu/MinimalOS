#include <stdint.h>

#include "./inc/ERRSTAT.h"
#include "./inc/io.h"
#include "./inc/string.h"
#include "./inc/alloc.h"
#include "./inc/clocktools.h"
#include "./inc/io_ports.h"
#include "./inc/stop.h"

void __setup() {
    kstd::init_heap((uint8_t*)0x100000, (uint8_t*)0x200000); // example: 1MB–2MB
    _errstat_internal::init();
}


extern "C" void _main() {
    __setup();

    volatile unsigned short* vga = (unsigned short*)0xB8000;
    const char* msg = "Hello from kernel!";

    libio::_unsec_print(msg, kstd::strlen(msg));

    kstd::print("\nPress any key to reboot...");

    char* a = kstd::getch();
    kstd::print(a);
    char* b = kstd::getch();
    kstd::print(b);
    char* c = kstd::getch();
    kstd::print(c);

    kstd::halt_forever();
}
