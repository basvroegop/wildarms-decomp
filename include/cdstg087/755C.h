// 755C.h -- what cdstg087's map unit defines (src/cdstg087/755C.c; placeholder names, R7)

#ifndef CDSTG087_755C_H
#define CDSTG087_755C_H

#include "cdstg/cdstg.h"

s32  func_80156768( s32 kind );
void func_8015655C( s32 n );
void func_8015664C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801567C4( s32 n );
void func_80156900( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156D00[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80156D40[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80157748[2];  // per buffer: the draw mode of D_80157760
extern SPRT                 D_80157760[2][4];   // per buffer: four sprites

#endif /* CDSTG087_755C_H */
