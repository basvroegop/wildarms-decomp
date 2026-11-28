// 3F18.h -- what cdstg088's map unit defines (src/cdstg088/3F18.c; placeholder names, R7)

#ifndef CDSTG088_3F18_H
#define CDSTG088_3F18_H

#include "cdstg/cdstg.h"

s32  func_80152F18( s32 kind );
s32  func_801532DC( unk800D2D38_t *rec );
void func_8015332C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_801539E0[];   // the handler table main dispatches through

#endif /* CDSTG088_3F18_H */
