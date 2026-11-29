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
void func_80154D20( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80155648[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80155698[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80155A98[32]; // the animation records of the records

#endif /* CDSTG108_5B7C_H */
