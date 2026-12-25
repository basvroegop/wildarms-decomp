// last.c -- linked behind the game's C, the libraries and port/game/: here end their variables, and the game's own stack lies behind them.
//
// All that can be in a list of primitives has to lie below 16 MB, the stack too (port/README.md, 3). "wasmtool layout" looks whether it does.
#include "port.h"

#define GAME_STACK_SIZE         0x80000

char __stop_program_bss[16] __attribute__(( aligned( 16 ), section( ".bss.program_bss" ) ));

char gameStack[GAME_STACK_SIZE] __attribute__(( aligned( 16 ), section( ".bss.program_stack" ) ));
char gameStackEnd[16] __attribute__(( aligned( 16 ), section( ".bss.program_stack" ) ));
