// 7060.h -- what cdstg109's map unit defines (src/cdstg109/7060.c; placeholder names, R7)

#ifndef CDSTG109_7060_H
#define CDSTG109_7060_H

#include "cdstg/cdstg.h"

s32  func_8015626C( s32 kind );
void func_80156060( s32 n );
void func_80156150( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801562C8( s32 n );
void func_80156380( unk800D2D38_t *rec );
void func_8015642C( s32 n );
void func_80156648( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015679C( s32 n );
void func_80156870( unk800D2D38_t *rec );
void func_80156B3C( s32 n );
void func_80156CF0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80157310( s32 n );
void func_801573CC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80156A20( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157A7C[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SVECTOR              D_80157A1C[4][3];   // the flakes' four triangle shapes
extern SPRT                 D_80157AE0[2];  // per buffer: the band's sprite
extern DR_MODE              D_80157B08[2];  // per buffer: the draw mode of D_80157BB0
extern DR_TWIN              D_80157B20[2][2];   // per buffer: its texture window, and the whole page
extern s16                  D_80157B50[48]; // per flake: frames to its start, -99 never
extern POLY_G4              D_80157BB0[2];  // per buffer: a quad over the screen
extern unk800D2D38_t        D_80157BF8[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_801585FC;     // the phase of the first colour wave
extern s32                  D_80158600;     // the phase of the second colour wave
extern s32                  D_80158604;     // the phase of the third colour wave
extern s32                  D_8015860C;     // a counter func_80156648 moves on by 32, mod 4096
extern SVECTOR              D_80158610;     // the flakes' turn about their point
extern SVECTOR              D_80158618[48]; // per flake: its scale (0x1000: 1)
extern SVECTOR              D_80158798[48]; // per flake: its point
extern s16                  D_80158918[48]; // per flake: its triangle shape
extern MATRIX               D_80158978;     // the flake's matrix
extern SVECTOR              D_80158998[48]; // per flake: its own turn
extern POLY_F3              D_80158B20[2][48];  // per buffer: the flakes' triangles
extern SVECTOR              D_801592A0;     // the flake's translation (passed as a VECTOR)
extern MATRIX               D_801592A8;     // the flake's own turn as a matrix
extern s16                  D_801592C8[48]; // per flake: its fall speed
extern SVECTOR              D_80159328;     // the turn of the whole fall
extern VECTOR               D_80159330;     // a flake's point, turned
extern MATRIX               D_80159340;     // D_80159328 as a matrix
extern DR_MODE              D_80159360[2];  // per buffer: the draw mode of D_80159378
extern SPRT                 D_80159378[2][4];   // per buffer: four sprites
extern DR_MODE              D_80159418[2];  // per buffer: the draw mode of the band

#endif /* CDSTG109_7060_H */
