// A --defsym symbol that only names other --defsym constants is itself a constant, so a read-only
// section of a position-independent executable can hold its value.

//#Object:runtime.c
//#Object:read-only.s
//#Mode:dynamic
//#CompArgs:-fPIE
//#LinkArgs:-pie -z now --defsym=base=0x10 --defsym=chained=base --defsym=offset=chained+2
//#ExpectSym:chained address=0x10
//#ExpectSym:offset address=0x12

#include "../common/runtime.h"

extern const unsigned long chained_value;
extern const unsigned long offset_value;

void _start(void) {
    runtime_init();

    if (chained_value != 0x10) {
        exit_syscall(1);
    }
    if (offset_value != 0x12) {
        exit_syscall(2);
    }
    exit_syscall(42);
}
