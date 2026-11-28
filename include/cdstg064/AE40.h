// AE40.h -- what cdstg064's map unit defines (src/cdstg064/AE40.c; placeholder names, R7)

#ifndef CDSTG064_AE40_H
#define CDSTG064_AE40_H

#include "cdstg/cdstg.h"

void func_80159EB8( s32 n );
void func_8015A25C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015A5E4( s32 n );
void func_8015A6B4( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015A7A4( s32 n );
void func_8015A7F0( unk800D2D38_t *rec );
void func_80159E40( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015ADE4[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u16                  D_8015AE38[256];   // the colours func_8015A7F0 loads

#endif /* CDSTG064_AE40_H */
