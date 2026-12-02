// 9B60.h -- what cdstg046's map unit defines (src/cdstg046/9B60.c; placeholder names, R7)

#ifndef CDSTG046_9B60_H
#define CDSTG046_9B60_H

#include "cdstg/cdstg.h"

// one leg of a route of func_80159500's actor (placeholder names, R7)
typedef struct {
    s16 unk_0;      // the leg's length; frames = unk_0 / the route's speed (0 ends the route)
    s16 unk_2;      // the animation entry, < 0 flipped
    s16 unk_4;      // x step per frame, times the speed
    s16 unk_6;      // z step
} unkStage046Leg_t;

// a route (0x1E bytes): the start place, the speed and up to three legs
typedef struct {
    s16                 unk_0;      // x
    s16                 unk_2;      // z
    s16                 unk_4;      // speed
    unkStage046Leg_t    unk_6[3];
} unkStage046Route_t;

s32  func_80158B60( s32 kind );
void func_80158BBC( void );
void func_80158C8C( void );
void func_80158C74( void );
s32  func_801594B4( UnkActor_8003ADE8 *actor );
void func_80158CA0( s32 n );
void func_80158EAC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015926C( s32 n );
void func_80159334( unk800D2D38_t *rec );
void func_80159500( s32 n, UnkActor_8003ADE8 *actor );
void func_80159CC4( s32 n );
void func_80159DE0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A5CC[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015A498[4][4];   // per sprite of D_8015A650: x, y, both * 16
extern unkStage046Route_t   D_8015A4B8[8];      // func_80159500's routes, one picked at random
extern s32                  D_8015A5A8;         // func_80159500: frames left of the leg
extern s32                  D_8015A5AC;         // its x and z steps; 0: the actor sways instead
extern s32                  D_8015A5B0;
extern s32                  D_8015A5B4;         // the sway's phase
extern s32                  D_8015A5B8;         // the offset from the leg's start, x and z
extern s32                  D_8015A5BC;
extern s32                  D_8015A5C4;         // the leg's start, x and z
extern s32                  D_8015A5C8;
extern DR_MODE              D_8015A620[2];      // per buffer: the draw mode of D_8015A650
extern DR_MODE              D_8015A638[2];      // per buffer: func_80159CC4's draw mode
extern SPRT                 D_8015A650[2][4];   // per buffer: four semi-transparent sprites
extern SPRT                 D_8015A6F0[2];      // per buffer: its sprite
extern unk800D2D38_t        D_8015A718[32];     // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_8015AB18[32]; // the animation records of the records
extern u8                   D_8015B11A;     // func_80159500's route
extern u8                   D_8015B11B;     // and its leg
extern s32                  D_8015B120;     // the screen place of func_80159500's actor (unk_26)
extern s32                  D_8015B124;     // (unk_28)
extern DR_MODE              D_8015B130[2];  // per buffer: the draw mode of D_8015B148
extern SPRT                 D_8015B148[2];  // per buffer: func_80158CA0's screen sprite

#endif /* CDSTG046_9B60_H */
