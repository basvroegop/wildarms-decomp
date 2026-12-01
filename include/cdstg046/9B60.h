// 9B60.h -- what cdstg046's map unit defines (src/cdstg046/9B60.c; placeholder names, R7)

#ifndef CDSTG046_9B60_H
#define CDSTG046_9B60_H

#include "cdstg/cdstg.h"

s32  func_80158B60( s32 kind );
void func_80158BBC( void );
void func_80158C8C( void );
void func_80158C74( void );
s32  func_801594B4( UnkActor_8003ADE8 *actor );
void func_80158CA0( s32 n );
void func_80158EAC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015926C( s32 n );
void func_80159334( unk800D2D38_t *rec );
void func_80159500( unk800D2D38_t *rec, char **argv );
void func_80159CC4( s32 n );
void func_80159DE0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A5CC[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015A498[4][4];   // per sprite of D_8015A650: x, y, both * 16
extern DR_MODE              D_8015A620[2];      // per buffer: the draw mode of D_8015A650
extern DR_MODE              D_8015A638[2];      // per buffer: func_80159CC4's draw mode
extern SPRT                 D_8015A650[2][4];   // per buffer: four semi-transparent sprites
extern SPRT                 D_8015A6F0[2];      // per buffer: its sprite
extern unk800D2D38_t        D_8015A718[32];     // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_8015AB18[32]; // the animation records of the records
extern DR_MODE              D_8015B130[2];  // per buffer: the draw mode of D_8015B148
extern SPRT                 D_8015B148[2];  // per buffer: func_80158CA0's screen sprite
extern s32                  D_8015B120;     // the screen place of func_80159500's actor (unk_26)
extern s32                  D_8015B124;     // (unk_28)

#endif /* CDSTG046_9B60_H */
