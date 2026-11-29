// AE40.h -- what cdstg064's map unit defines (src/cdstg064/AE40.c; placeholder names, R7)

#ifndef CDSTG064_AE40_H
#define CDSTG064_AE40_H

#include "cdstg/cdstg.h"

void func_80159EB8( s32 n );
void func_8015A25C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015A5E4( s32 n );
void func_8015A6B4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015A7A4( s32 n );
void func_8015A7F0( unk800D2D38_t *rec );
void func_80159E40( void );
void func_8015A214( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015ADE4[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u16                  D_8015AE38[256];   // the colours func_8015A7F0 loads
extern unk800D2D38_t        D_8015B038[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015BF78[2];  // per buffer: the draw mode of D_8015BF90
extern POLY_G4              D_8015BF90[2];  // per buffer: a quad over the screen

#endif /* CDSTG064_AE40_H */
