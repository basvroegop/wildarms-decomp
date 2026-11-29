// 8C5C.h -- what cdstg098's map unit defines (src/cdstg098/8C5C.c; placeholder names, R7)

#ifndef CDSTG098_8C5C_H
#define CDSTG098_8C5C_H

#include "cdstg/cdstg.h"

s32  func_80157E68( s32 kind );
void func_8015861C( s32 i );
void func_80157C5C( s32 n );
void func_80157D4C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80157EC4( s32 n );
void func_80157F7C( unk800D2D38_t *rec );
void func_80158028( s32 n );
void func_80158244( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158398( s32 n );
void func_8015846C( unk800D2D38_t *rec );
void func_80158738( s32 n );
void func_801588EC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158F0C( s32 n );
void func_80158FC8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80159678[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SVECTOR              D_80159618[4][3];   // the flakes' four triangle shapes
extern DR_MODE              D_80159700[2];  // per buffer: the draw mode of D_801597A8
extern POLY_G4              D_801597A8[2];  // per buffer: a quad over the screen
extern SPRT                 D_801596D8[2];  // per buffer: the band's sprite
extern DR_TWIN              D_80159718[2][2];   // per buffer: its texture window, and the whole page
extern s16                  D_80159748[48]; // per flake: frames to its start, -99 never
extern unk800D2D38_t        D_801597F0[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern SVECTOR              D_8015A208;     // the flakes' turn about their point
extern SVECTOR              D_8015A210[48]; // per flake: its scale (0x1000: 1)
extern SVECTOR              D_8015A390[48]; // per flake: its point
extern s16                  D_8015A510[48]; // per flake: its triangle shape
extern MATRIX               D_8015A570;     // the flake's matrix
extern SVECTOR              D_8015A590[48]; // per flake: its own turn
extern POLY_F3              D_8015A718[2][48];  // per buffer: the flakes' triangles
extern SVECTOR              D_8015AE98;     // the flake's translation (passed as a VECTOR)
extern MATRIX               D_8015AEA0;     // the flake's own turn as a matrix
extern s16                  D_8015AEC0[48]; // per flake: its fall speed
extern SVECTOR              D_8015AF20;     // the turn of the whole fall
extern VECTOR               D_8015AF28;     // a flake's point, turned
extern MATRIX               D_8015AF38;     // D_8015AF20 as a matrix
extern s32                  D_8015A1F4;     // the phase of the first colour wave
extern s32                  D_8015A1F8;     // the phase of the second colour wave
extern s32                  D_8015A1FC;     // the phase of the third colour wave
extern s32                  D_8015A204;     // a counter func_80158244 moves on by 32, mod 4096
extern DR_MODE              D_8015B010[2];  // per buffer: the draw mode of the band
extern DR_MODE              D_8015AF58[2];  // per buffer: the draw mode of D_8015AF70
extern SPRT                 D_8015AF70[2][4];   // per buffer: four sprites

#endif /* CDSTG098_8C5C_H */
