// F068.h -- what cdstg073's map unit defines (src/cdstg073/F068.c; placeholder names, R7)

#ifndef CDSTG073_F068_H
#define CDSTG073_F068_H

#include "cdstg/cdstg.h"

void func_8015E068( s32 n );
void func_8015E154( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015E2A0( s32 n );
void func_8015E348( unk800D2D38_t *rec );
void func_8015E364( s32 n );
void func_8015E450( unk800D2D38_t *rec );
void func_8015E4F0( s32 n );
void func_8015E8BC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015EEDC( s32 id );
void func_8015EF28( unk800D2D38_t *rec );
void func_8015F19C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015F530[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s32                  D_8015F52C;     // the frames func_8015E8BC has drawn
extern unk800D2D38_t D_8015F590[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_8015F990[32];  // the animation records of the records
extern POLY_FT4             D_8015FF98[2][64];  // per buffer: the first grid's quads
extern SVECTOR              D_80161398[64]; // the first grid's points
extern DR_TWIN              D_80161598[2][2];   // per buffer: the first grid's texture windows
extern DR_MODE              D_801615C8[2];  // per buffer: the draw mode of D_80162C10
extern POLY_FT4             D_801615E0[2][64];  // per buffer: the second grid's quads
extern SVECTOR              D_801629E0[64]; // the second grid's points
extern DR_TWIN              D_80162BE0[2][2];   // per buffer: the second grid's texture windows
extern SPRT                 D_80162C10[2];  // per buffer: the screen sprite

#endif /* CDSTG073_F068_H */
