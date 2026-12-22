// 9B60.h -- what cdstg046's map unit defines (src/cdstg046/9B60.c; placeholder names, R7)

#ifndef CDSTG046_9B60_H
#define CDSTG046_9B60_H

#include "cdstg/cdstg.h"

// one leg of a route of Map_ActorRoute's actor (placeholder names, R7)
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

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_ResetStepSound( void );
void Map_SetStepSound( void );
s32  Map_IsActorAnimDone( fldActor_t *actor );
void Map_StartFloatScreen( s32 n );
void Map_StepFloatScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartLastSeenAnim( s32 n );
void Map_StepLastSeenAnim( progRec_t *rec );
void Map_ActorRoute( s32 n, fldActor_t *actor );
void Map_StartScrollScreen( s32 n );
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  D_8015A498[4][4];   // per sprite of D_8015A650: x, y, both * 16
extern unkStage046Route_t   D_8015A4B8[8];      // Map_ActorRoute's routes, one picked at random
extern s32                  D_8015A5A8;         // Map_ActorRoute: frames left of the leg
extern s32                  D_8015A5AC;         // its x and z steps; 0: the actor sways instead
extern s32                  D_8015A5B0;
extern s32                  D_8015A5B4;         // the sway's phase
extern s32                  D_8015A5B8;         // the offset from the leg's start, x and z
extern s32                  D_8015A5BC;
extern s32                  D_8015A5C4;         // the leg's start, x and z
extern s32                  D_8015A5C8;
extern DR_MODE              D_8015A620[2];      // per buffer: the draw mode of D_8015A650
extern DR_MODE              D_8015A638[2];      // per buffer: Map_StartScrollScreen's draw mode
extern SPRT                 D_8015A650[2][4];   // per buffer: four semi-transparent sprites
extern SPRT                 D_8015A6F0[2];      // per buffer: its sprite
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern u8                   D_8015B11A;     // Map_ActorRoute's route
extern u8                   D_8015B11B;     // and its leg
extern s32                  D_8015B120;     // the screen place of Map_ActorRoute's actor (unk_26)
extern s32                  D_8015B124;     // (unk_28)
extern DR_MODE              D_8015B130[2];  // per buffer: the draw mode of D_8015B148
extern SPRT                 D_8015B148[2];  // per buffer: Map_StartFloatScreen's screen sprite

#endif /* CDSTG046_9B60_H */
