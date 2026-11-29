// 65F4.h -- what cdstg081's map unit defines (src/cdstg081/65F4.c; placeholder names, R7)

#ifndef CDSTG081_65F4_H
#define CDSTG081_65F4_H

#include "cdstg/cdstg.h"

void func_801555F4( s32 n );
void func_801556B0( unk800D2D38_t *rec );
void func_8015586C( s32 n );
void func_801558C0( unk800D2D38_t *rec );
void func_80155AEC( s32 n );
void func_80155B48( unk800D2D38_t *rec );
void func_80155D30( unk800D2D38_t *rec );
void func_80155798( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801560C0[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80156110[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80156510[32]; // the animation records of the records

#endif /* CDSTG081_65F4_H */
