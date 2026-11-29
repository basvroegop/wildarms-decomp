// D04C.h -- what cdstg020's map unit defines (src/cdstg020/D04C.c; placeholder names, R7)

#ifndef CDSTG020_D04C_H
#define CDSTG020_D04C_H

#include "cdstg/cdstg.h"

void func_8015CBC4( void );
void func_8015C04C( s32 n );
void func_8015C240( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015C4D8( s32 n );
void func_8015C580( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015C6C4( s32 n );
void func_8015C710( unk800D2D38_t *rec );
void func_8015CA98( void );
void func_8015CA58( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015CF3C[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u16                  D_8015CF88[256];   // the colours func_8015C710 loads

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unk800D2D38_t        D_8015D850[32]; // the records main runs the program for

#endif /* CDSTG020_D04C_H */
