// B2F8.h -- what cdstg049's map unit defines (src/cdstg049/B2F8.c; placeholder names, R7)

#ifndef CDSTG049_B2F8_H
#define CDSTG049_B2F8_H

#include "cdstg/cdstg.h"

// One of the 30 lines of func_8015B354 (D_8015F138; placeholder names, R7): two points in 16ths
// of a pixel that move by a step towards a target point
typedef struct {
    DVECTOR     unk_0;          // its head (func_8015B10C: random)
    DVECTOR     unk_4;          // its tail (starts at the head)
    DVECTOR     unk_8;          // the step per frame
    s16         unk_C;          // the steps left
    s16         unk_E;
    s16         unk_10;
    s16         unk_12;
} unkStage049Line_t;

s32  func_8015B7BC( s32 kind );
void func_8015A39C( s32 n );
void func_8015A3E4( s32 n );
s32  func_8015A430( s32 n );
void func_8015A554( s32 n );
void func_8015A824( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015AD2C( s32 n );
void func_8015ADE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015B10C( s32 i );
void func_8015B354( s32 n );
void func_8015B454( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015B818( s32 n );
void func_8015B96C( unk800D2D38_t *rec );
s32  func_8015A47C( void );
void func_8015A2F8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C128[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015C0F4[7][3];   // colours: r, then b, then g
extern s32                  D_8015C120;     // the lines' target point: x
extern s32                  D_8015C124;     // (y)
extern POLY_FT4             D_8015C178[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015E6F8[2][2];   // per buffer: the strips' texture windows
extern unk800D2D38_t        D_8015E728[32]; // the records main runs the program for
extern s32                  D_8015F12C;     // the phase of the first colour wave
extern s32                  D_8015F130;     // the phase of the second colour wave
extern s32                  D_8015F134;     // the phase of the third colour wave
extern unkStage049Line_t    D_8015F138[30]; // func_8015B354's lines
extern DR_MODE              D_8015F398[2];  // per buffer: the draw mode of D_8015F3B0
extern POLY_G4              D_8015F3B0[2];  // per buffer: a quad over the screen
extern LINE_F2              D_8015F3F8[2][30];  // per buffer: func_8015B354's lines

#endif /* CDSTG049_B2F8_H */
