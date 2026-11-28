// 96A0.h -- what cdstg127's map unit defines (src/cdstg127/96A0.c; placeholder names, R7)

#ifndef CDSTG127_96A0_H
#define CDSTG127_96A0_H

#include "cdstg/cdstg.h"

void func_801586A0( s32 n );
void func_801587B0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158904( s32 n );
void func_801589EC( unk800D2D38_t *rec );
void func_80158A74( s32 n );
void func_80158C14( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801591C8[3];  // the handler table main dispatches through

#endif /* CDSTG127_96A0_H */
