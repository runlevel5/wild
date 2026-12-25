// A symbol that --defsym defines in a shared object is exported, so the executable's definition
// takes its place, unless -Bsymbolic says otherwise.

//#AbstractConfig:default
//#Object:runtime.c
//#Mode:dynamic
//#Shared:shared.c
//#CompSoArgs:-fPIC
//#CompArgs:-fno-pie
//#LinkArgs:-no-pie
//#LinkSoArgs:--defsym=my_func=default_func --defsym=default_only=default_func --defsym=my_data=default_data
//#ReferenceLinkers:bfd,lld
//#DiffIgnore:.dynamic.DT_RELA
//#DiffIgnore:.dynamic.DT_RELAENT
//#DiffIgnore:.dynamic.DT_NEEDED

//#Config:interposed:default

//#Config:symbolic:default
//#CompArgs:-fno-pie -DSYMBOLIC
//#LinkSoArgs:-Bsymbolic

#include "../common/runtime.h"

typedef int (*func_ptr)(void);

extern int call_func(void);
extern int call_default(void);
extern func_ptr func_address(void);
extern int read_data(void);
extern int* data_address(void);

int my_func(void) { return 42; }
int my_data = 7;

#ifdef SYMBOLIC
#define INTERPOSED 0
#else
#define INTERPOSED 1
#endif

void _start(void) {
  runtime_init();
  if (call_func() != (INTERPOSED ? 42 : 10)) {
    exit_syscall(1);
  }
  if (call_default() != 10) {
    exit_syscall(2);
  }
  if ((func_address() == my_func) != INTERPOSED) {
    exit_syscall(3);
  }
  if (read_data() != (INTERPOSED ? 7 : 5)) {
    exit_syscall(4);
  }
  if ((data_address() == &my_data) != INTERPOSED) {
    exit_syscall(5);
  }
  exit_syscall(42);
}
