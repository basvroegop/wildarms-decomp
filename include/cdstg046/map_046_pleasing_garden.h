// map_046_pleasing_garden.h -- what cdstg046's map unit defines
// (src/cdstg046/map_046_pleasing_garden.c; invented names, R7)

#ifndef CDSTG046_MAP_046_PLEASING_GARDEN_H
#define CDSTG046_MAP_046_PLEASING_GARDEN_H

#include "cdstg/cdstg.h"

// one leg of a route of Map_ActorRoute's actor (invented names, R7)
typedef struct {
    s16         length;     // its frames are length / the route's speed; 0 ends the route
    s16         entry;      // the animation entry, < 0 flipped
    s16         stepX;      // the step per frame, times the speed
    s16         stepZ;
} routeLeg_t;

// a route (0x1E bytes): the start place, the speed and up to three legs
typedef struct {
    s16         x;
    s16         z;
    s16         speed;
    routeLeg_t  legs[3];
} route_t;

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
extern s16                  floatSpots[4][4];   // per sprite of floatSprites: x, y, both * 16
extern route_t              routes[8];          // Map_ActorRoute's routes, one picked at random
extern s32                  routeFrames;        // Map_ActorRoute: frames left of the leg
extern s32                  routeStepX;         // its x and z steps; 0: the actor sways instead
extern s32                  routeStepZ;
extern s32                  routeSway;          // the sway's phase
extern s32                  routeOffsetX;       // the offset from the leg's start, x and z
extern s32                  routeOffsetZ;
extern s32                  routeStartX;        // the leg's start, x and z
extern s32                  routeStartZ;
extern DR_MODE              floatSpriteModes[2]; // per buffer: the draw mode of floatSprites
extern DR_MODE              scrollScreenModes[2]; // per buffer: Map_StartScrollScreen's draw mode
extern SPRT                 floatSprites[2][4]; // per buffer: four semi-transparent sprites
extern SPRT                 scrollScreens[2];   // per buffer: its sprite
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern u8                   routeIndex;     // Map_ActorRoute's route
extern u8                   routeLeg;       // and its leg
extern s32                  lastSeenX;      // the screen place of Map_ActorRoute's actor (unk_26)
extern s32                  lastSeenY;      // (unk_28)
extern DR_MODE              floatScreenModes[2]; // per buffer: the draw mode of floatScreens
extern SPRT                 floatScreens[2]; // per buffer: Map_StartFloatScreen's screen sprite

#endif /* CDSTG046_MAP_046_PLEASING_GARDEN_H */
