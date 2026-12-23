// game.h -- included before every file of the game (and of port/psyq/) by port/Makefile
//
// The matching build pulls assembly in where a function or a datum is not C yet. Here the drafts of those
// functions are compiled (NON_MATCHING) and the data comes from the disc, so both macros are empty. Defining
// include_asm.h's guard keeps its MIPS assembler lines out.
#ifndef PORT_GAME_H
#define PORT_GAME_H

#define INCLUDE_ASM_H
#define INCLUDE_ASM( FOLDER, NAME )
#define INCLUDE_RODATA( FOLDER, NAME )

#endif
