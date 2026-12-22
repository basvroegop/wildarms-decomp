// map_029_adlehyde.h -- what cdstg029's map unit defines (src/cdstg029/map_029_adlehyde.c; invented
// names, R7)

#ifndef CDSTG029_MAP_029_ADLEHYDE_H
#define CDSTG029_MAP_029_ADLEHYDE_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_StartPlaceFall( s32 n );
void Map_StepPlaceFall( progRec_t *rec );
void Map_StartPlaceRisers( s32 n );
void Map_StepPlaceRisers( progRec_t *rec );
void Map_StartScreenRisers( s32 n );
void Map_StepScreenRisers( progRec_t *rec );
void Map_StartGroupRisers( s32 n );
void Map_StepGroupRisers( progRec_t *rec );
void Map_StartActorRisers( s32 n );
void Map_StepActorRisers( progRec_t *rec );
void Map_StartDrifters( s32 id );
void Map_StepDrifters( progRec_t *rec );
void Map_StartTintFlicker( s32 n );
void Map_StepTintFlicker( progRec_t *rec );
void Map_StartScreenShade( s32 n );
void Map_StepScreenShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartAmbientSound( s32 id );
void Map_StepAmbientSound( progRec_t *rec );
void Map_PlaceCecilia( void );
void Map_CureCecilia( void );
void Map_FaceActorsDown( void );
void Map_ResetActorsFacing8B( void );
void Map_RestCecilia( void );
void Map_ResetActorsFacing( void );
void Map_PlaceCeciliaAtActor( void );
void Map_GrowActors( void );
s32  Map_IsActorGrown( void );
void Map_PutActorsAtPlace( void );
void Map_PutActorsAtPlaceUp12( void );
void Map_PutActorsAtPlaceUp6( void );
void Map_SetWideTouchA6( void );
void Map_SetWideTouchAB( void );
int  main( int argc, char **argv );

// this unit's .data
extern s16                  placeIndex;     // the place index of a new record
extern s32                  placeXs[6];     // x of the places
extern s32                  placeYs[6];     // y of the places
extern s32                  placeDepths[6]; // the animation's depth at each place
extern mapHandler_t         mapHandlers[12]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              screenShadeModes[2]; // per buffer: the draw mode of screenShades
extern s32                  groupXs[4];     // x and y of Map_StartGroupRisers' places
extern s32                  groupYs[4];
extern POLY_G4              screenShades[2]; // per buffer: a quad over the screen
extern s32                  placeScreenXs[6]; // x and y the animation restarts at, by place
extern s32                  placeScreenYs[6];

#endif /* CDSTG029_MAP_029_ADLEHYDE_H */
