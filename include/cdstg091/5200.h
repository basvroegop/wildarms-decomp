// 5200.h -- what cdstg091's map unit defines (src/cdstg091/5200.c; placeholder names, R7)

#ifndef CDSTG091_5200_H
#define CDSTG091_5200_H

#include "cdstg/cdstg.h"

s32  func_80154200( s32 kind );
void func_8015425C( s32 n );
void func_801542DC( unk800D2D38_t *rec );
void func_801544E4( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80154874[2];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unk800D2D38_t        D_801548B8[32]; // the records main runs the program for
extern unkActorAnim_t       D_80154CB8[32]; // per record: the animation of func_801542DC's

#endif /* CDSTG091_5200_H */
