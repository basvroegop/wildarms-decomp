// C158.h -- what cdstg123's map unit defines (src/cdstg123/C158.c; placeholder names, R7)

#ifndef CDSTG123_C158_H
#define CDSTG123_C158_H

#include "cdstg/cdstg.h"

void func_8015B1D0( s32 n );
void func_8015B574( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015B8FC( s32 n );
void func_8015B9CC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015BABC( s32 n );
void func_8015BB08( unk800D2D38_t *rec );
void func_8015B158( void );
void func_8015B52C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C0FC[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015C0B8[10]; // the kinds of func_8015B1D0's sprites, by column % 10
extern RECT                 D_8015C0CC[6];  // per kind: its texture area (x, y used as u0, v0)
extern u16                  D_8015C150[256];   // the colours func_8015BB08 loads
extern unk800D2D38_t        D_8015C350[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015CD58[2];  // per buffer: the draw mode of func_8015B1D0's sprites
extern SPRT                 D_8015CD70[2][20];  // per buffer: func_8015B1D0's sprites
extern DR_TWIN              D_8015D090[2][20];  // per buffer and sprite: its texture window
extern DR_TWIN              D_8015D278[2];  // per buffer: the texture window of the page
extern DR_MODE              D_8015D290[2];  // per buffer: the draw mode of D_8015D2A8
extern POLY_G4              D_8015D2A8[2];  // per buffer: a quad over the screen

#endif /* CDSTG123_C158_H */
