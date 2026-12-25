// first.c -- linked before all others: here begin the variables that every program finds new (port/sys/program.c), those that are nothing at first.
// The linker gives the places of the others itself.
char __start_program_bss[16] __attribute__(( aligned( 16 ), section( ".bss.program_bss" ) ));
