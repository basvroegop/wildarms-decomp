// 5B7C.h -- what cdstg108's map unit defines (src/cdstg108/5B7C.c; placeholder names, R7)

#ifndef CDSTG108_5B7C_H
#define CDSTG108_5B7C_H

#include "cdstg/cdstg.h"

void func_80154B7C( s32 n );
void func_80154C38( unk800D2D38_t *rec );
void func_80154DF4( s32 n );
void func_80154E48( unk800D2D38_t *rec );
void func_80155074( s32 n );
void func_801550D0( unk800D2D38_t *rec );
void func_801552B8( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80155648[4];  // the handler table main dispatches through

#endif /* CDSTG108_5B7C_H */
