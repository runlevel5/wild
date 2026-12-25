typedef int (*func_ptr)(void);

int default_func(void) { return 10; }
int default_data = 5;

extern int my_func(void);
extern int default_only(void);
extern int my_data;

int call_func(void) { return my_func(); }

int call_default(void) { return default_only(); }

func_ptr func_address(void) { return my_func; }

int read_data(void) { return my_data; }

int* data_address(void) { return &my_data; }
