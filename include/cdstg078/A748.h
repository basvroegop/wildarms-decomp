// A748.h -- what cdstg078's map unit defines (src/cdstg078/A748.c; placeholder names, R7)

#ifndef CDSTG078_A748_H
#define CDSTG078_A748_H

#include "cdstg/cdstg.h"

void func_80159748( s32 n );
void func_80159858( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801599AC( s32 n );
void func_80159A94( unk800D2D38_t *rec );
void func_80159B1C( s32 n );
void func_80159CBC( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A270[3];  // the handler table main dispatches through

#endif /* CDSTG078_A748_H */
