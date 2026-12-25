// first.c -- comes before everything else in the other build of port/tests/states.py (port/Makefile, "other"), so that each address of ours is
// another one there: of functions, of variables of the game's and of the port's, of texts
#define SOME    5008

const char  firstText[SOME] = "first";
char        firstData[SOME] __attribute__(( section( "program_data" ) )) = "first";
char        firstZeroes[SOME] __attribute__(( section( "program_bss,\"aw\",@nobits#" ) ));

__asm__( ".text\n\t.globl firstCode\n\t.type firstCode, @function\nfirstCode:\n\t.fill 5008, 1, 0x90\n\tret\n" );
