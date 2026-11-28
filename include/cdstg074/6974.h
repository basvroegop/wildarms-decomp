// 6974.h -- what cdstg074's map unit defines (src/cdstg074/6974.c; placeholder names, R7)

#ifndef CDSTG074_6974_H
#define CDSTG074_6974_H

#include "cdstg/cdstg.h"

void func_80155974( s32 n );
void func_80155A84( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155BD8( s32 n );
void func_80155CC0( unk800D2D38_t *rec );
void func_80155D48( s32 n );
void func_80155EE8( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015649C[3];  // the handler table main dispatches through

#endif /* CDSTG074_6974_H */
