// 3B24.h -- what cdstg083's map unit defines (src/cdstg083/3B24.c; placeholder names, R7)

#ifndef CDSTG083_3B24_H
#define CDSTG083_3B24_H

#include "cdstg/cdstg.h"

// A step of func_80153A9C's animation: frames to wait, and 1 to mirror it (placeholder names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
} unkStage083Step_t;

// A step of func_8015426C's animation: as unkStage083Step_t, with its map place x, z
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
    s16                 unk_6;
} unkStage083PlaceStep_t;

s32  func_80153858( s32 kind );
s32  func_80153A4C( unk800D2D38_t *rec );
void func_80152B24( s32 n, s32 arg );
void func_801538B4( void );
void func_80152F44( s32 i );
void func_80152C2C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801530C0( s32 n );
void func_80153240( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80153988( s32 n );
void func_80153A9C( unk800D2D38_t *rec );
void func_80153C70( s32 n );
void func_80153E00( unk800D2D38_t *rec );
void func_80153EE0( unk800D2D38_t *rec );
void func_80153F8C( unk800D2D38_t *rec );
void func_80154038( s32 n );
void func_801540F4( unk800D2D38_t *rec );
void func_801541A8( s32 n );
void func_8015426C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801547FC[8];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SPRT                 D_80154870[2][2][24];   // per buffer: func_80152B24's two rows of strips
extern SVECTOR              D_801546E4[4][3];   // the flakes' four triangle shapes
extern s16                  D_80154744[54];     // per flake: frames to its start, -99 never
extern unkStage083Step_t    D_801547B0[7];      // func_80153A9C's steps
extern unkStage083PlaceStep_t D_801547CC[6];    // func_8015426C's steps
extern unk800D2D38_t        D_80154FF0[32];     // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_801553F0[32];     // the animation records of the records
extern SVECTOR              D_801559F8;         // the flakes' turn about their point
extern SVECTOR              D_80155A00[54];     // per flake: its scale (0x1000: 1)
extern SVECTOR              D_80155BB0[54];     // per flake: its point
extern s16                  D_80155D60[54];     // per flake: its triangle shape
extern MATRIX               D_80155DD0;         // the flake's matrix
extern SVECTOR              D_80155DF0[54];     // per flake: its own turn
extern POLY_F3              D_80155FA8[2][54];  // per buffer: the flakes' triangles
extern SVECTOR              D_80156818;         // the flake's translation (passed as a VECTOR)
extern MATRIX               D_80156820;         // the flake's own turn as a matrix
extern s16                  D_80156840[54];     // per flake: its fall speed
extern DR_MODE              D_801568E8[2];      // per buffer: the strips' draw mode
extern SVECTOR              D_801568B0;         // the turn of the whole fall
extern VECTOR               D_801568B8;         // a flake's point, turned
extern MATRIX               D_801568C8;         // D_801568B0 as a matrix

#endif /* CDSTG083_3B24_H */
