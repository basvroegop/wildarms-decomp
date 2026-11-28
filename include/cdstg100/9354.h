// 9354.h -- what cdstg100's map unit defines (src/cdstg100/9354.c; placeholder names, R7)

#ifndef CDSTG100_9354_H
#define CDSTG100_9354_H

#include "cdstg/cdstg.h"

void func_80158354( s32 n );
void func_801584F4( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158760( s32 n );
void func_80158848( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158C18[2];  // the handler table main dispatches through

#endif /* CDSTG100_9354_H */
