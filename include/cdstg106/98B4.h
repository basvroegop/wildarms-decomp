// 98B4.h -- what cdstg106's map unit defines (src/cdstg106/98B4.c; placeholder names, R7)

#ifndef CDSTG106_98B4_H
#define CDSTG106_98B4_H

#include "cdstg/cdstg.h"

s32  func_80159804( s32 kind );
void func_801588B4( s32 n );
void func_80158A1C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158BC8( s32 n );
void func_80158E48( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015911C( s32 n );
void func_801592C0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801598A4( s32 n );
void func_8015990C( unk800D2D38_t *rec );
void func_80159B5C( unk800D2D38_t *rec );
void func_80159C94( s32 id );
void func_80159CE0( void );
s32  func_80159860( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A0A8[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SVECTOR              D_8015A088[4];  // the row's quad
extern unk800D2D38_t D_8015A108[32];    // the records main runs the program for (the map descriptor points here)
extern SVECTOR              D_8015ABA8;     // the row's turn about the quads' points
extern SVECTOR              D_8015ABB0[11]; // per quad: its scale (0x1000: 1)
extern SVECTOR              D_8015AC08[11]; // per quad: its point
extern MATRIX               D_8015AC60;     // the quad's matrix
extern SVECTOR              D_8015AC98[11]; // per quad: its own turn
extern SVECTOR              D_8015ACF8;     // the quad's translation (passed as a VECTOR)
extern MATRIX               D_8015AD00;     // the quad's own turn as a matrix
extern SVECTOR              D_8015AD60;     // the turn of the whole row
extern VECTOR               D_8015AD68;     // a quad's point, turned
extern MATRIX               D_8015AD78;     // D_8015AD60 as a matrix
extern POLY_FT4             D_8015AE18[2][11]; // per buffer: the row's quads
extern DR_MODE              D_8015AB10[2];  // per buffer: the draw mode of D_8015AB28
extern SPRT                 D_8015AB28[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              D_8015AB78[2][2]; // per buffer: the texture windows of D_8015AB28
extern DR_TWIN              D_8015AC80[2];  // per buffer: the whole page again
extern DR_MODE              D_8015AD98[2][2]; // per buffer: the draw modes of D_8015ADC8
extern SPRT                 D_8015ADC8[2][2]; // per buffer: two sprites side by side

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s16                  D_8015AD20[32]; // the actor slots in use (func_80159860)

#endif /* CDSTG106_98B4_H */
