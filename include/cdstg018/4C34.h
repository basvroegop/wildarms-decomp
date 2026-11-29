// 4C34.h -- what cdstg018's map unit defines (src/cdstg018/4C34.c; placeholder names, R7)

#ifndef CDSTG018_4C34_H
#define CDSTG018_4C34_H

#include "cdstg/cdstg.h"

s32  func_801552A0( s32 kind );
void func_80153C4C( s32 n );
void func_80153DF0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015407C( s32 n );
void func_801542FC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154AB8( s32 n );
void func_80154FD4( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801552FC( s32 n );
void func_80155420( unk800D2D38_t *rec );
void func_80153C34( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801558F4[4];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unk800D2D38_t        D_80156148[32]; // the records main runs the program for
extern DR_MODE              D_801579A0[2];  // per buffer: the draw mode of D_801579B8
extern SPRT                 D_801579B8[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              D_80157A08[2][2]; // per buffer: the texture windows of D_801579B8
extern DR_TWIN              D_80157A80[2];  // per buffer: the whole page again

#endif /* CDSTG018_4C34_H */
