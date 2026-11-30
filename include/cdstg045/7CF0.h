// 7CF0.h -- what cdstg045's map unit defines (src/cdstg045/7CF0.c; placeholder names, R7)

#ifndef CDSTG045_7CF0_H
#define CDSTG045_7CF0_H

#include "cdstg/cdstg.h"

s32  func_80156CF0( void );
void func_80156D18( s32 n );
void func_80156DF8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80156EA8( s32 n );
void func_80157140( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801573C8( void );
void func_801573B0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157644[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern POLY_FT4             D_80157688[2];      // per buffer: func_80156D18's quad over the screen
extern SPRT                 D_801576D8[2];      // per buffer: func_80156EA8's wide sprite
extern SPRT                 D_80157700[2];      // per buffer: its narrow sprites
extern SPRT                 D_80157728[2];
extern unk800D2D38_t        D_80157750[32];     // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80158158[2];      // per buffer: the sprites' draw mode
extern DR_TWIN              D_80158170[2][2];   // per buffer: the strip's and the page's texture window

#endif /* CDSTG045_7CF0_H */
