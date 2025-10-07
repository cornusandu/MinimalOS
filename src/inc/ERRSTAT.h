#pragma once

#include <stdint.h>
#include <memory.h>
#include "io.h"
#include "stop.h"

namespace kstd::errstat {
    enum class ERRORCODE;
    void check();
}

namespace _errstat_internal {
    const char* get_error_from_int(kstd::errstat::ERRORCODE code);
}

namespace kstd {
    namespace errstat {
        enum class ERRORCODE {
            NORMAL = 0,
            UNKNOWN_FAILURE = 1,
            OUTOFMEMORY = 2,
            BADDATA = 3,
            HARDWAREFAILURE = 4,
            KERNELFAILURE = 5
        };

        ERRORCODE ERRSTAT;

        void check() {
            if (ERRSTAT != ERRORCODE::NORMAL) {
                kstd::print("Error occured: ");
                kstd::print(_errstat_internal::get_error_from_int(ERRSTAT));
                kstd::print(" (can't recover).\nExiting.\n(Error code: ");
                kstd::print((const char*) ((uint64_t)ERRSTAT));
                kstd::print(")\n");
                if (ERRSTAT != ERRORCODE::HARDWAREFAILURE) {
                    kstd::getch();
                    kstd::triple_fault();
                } else {
                    kstd::halt_forever();
                }
            }
        }
    }
}

namespace _errstat_internal {
    uint8_t initialized = 0;

    const char* get_error_from_int(kstd::errstat::ERRORCODE code) {
        using namespace kstd::errstat;
        switch (code) {
            case ERRORCODE::NORMAL: {
                return (char*) "Normal";
            }
            case ERRORCODE::UNKNOWN_FAILURE: {
                return (char*) "Unknown Failure";
            }
            case ERRORCODE::OUTOFMEMORY: {
                return (char*) "Out of Memory";
            }
            case ERRORCODE::BADDATA: {
                return (char*) "Bad Data";
            }
            case ERRORCODE::HARDWAREFAILURE: {
                return (char*) "Hardware Failure";
            }
            case ERRORCODE::KERNELFAILURE: {
                return (char*) "Kernel Failure";
            }
        }

        return (char*) "Unknown Failure";
    }

    void init() {
        if (initialized & 0b1) {
            using namespace kstd::errstat;

            ERRSTAT = ERRORCODE::KERNELFAILURE;
            return;
        }

        kstd::errstat::ERRSTAT = kstd::errstat::ERRORCODE::NORMAL;

        initialized = 1;
    }
}
