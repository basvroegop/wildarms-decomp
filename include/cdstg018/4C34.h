// 4C34.h -- what cdstg018's map unit defines (src/cdstg018/4C34.c; placeholder names, R7)

#ifndef CDSTG018_4C34_H
#define CDSTG018_4C34_H

#include "cdstg/cdstg.h"

// One of the 64 streaks of Map_StepZoomLines (D_80156D18; placeholder names, R7): a line between
// two points and a tile at a third, turned and drawn per buffer
typedef struct {
    SVECTOR     unk_0;          // the line's first point (Map_ResetZoomLine: random x, y, z)
    SVECTOR     unk_8;          // its second point (starts at the first)
    SVECTOR     unk_10;         // the tile's point
    s16         unk_18;
    s16         unk_1A;
    s16         unk_1C;         // z / unk_20 (Map_ResetZoomLine)
    s16         unk_1E;
    s16         unk_20;         // a speed, 8..15
    s16         unk_22;         // the same
    s16         unk_24;
    s16         unk_26;         // not drawn while set (Map_StepZoomLines)
} unkStage018Streak_t;

// The tile's motion of streak i (D_80157718; placeholder names, R7)
typedef struct {
    s16         unk_0;
    s16         unk_2;
    s16         unk_4;          // z / unk_8 (Map_ResetZoomDot)
    s16         unk_6;
    s16         unk_8;          // a speed: 12..19 or 24..31, then 5 or 15 more
} unkStage018Spark_t;

s32  Map_FindActor( s32 kind );
void Map_StartLightBeams( s32 n );
void Map_StepLightBeams( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTwoLayerScroll( s32 n );
void Map_StepTwoLayerScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartZoomLines( s32 n );
void Map_ResetZoomLine( s32 i );
void Map_ResetZoomDot( s32 i );
void Map_MoveZoomLines( void );
void Map_SetZoomColour( LINE_F2 *line, TILE *tile, s32 i );
void Map_StepZoomLines( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorGlide( s32 n );
void Map_StepActorGlide( progRec_t *rec );
void Map_SetFootprintSound( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  D_80155808;     // 1 once Map_StartLightBeams has set up its quads
extern s16                  D_8015580C[23][2];  // per rectangle (currentRect): the quads' x, y
extern s16                  D_80155868[6][8];   // per quad: its corners about that
extern s16                  D_801558C8[7][3]; // colours: r, then b, then g (Map_SetZoomColour)
extern TILE                 D_80155948[2][64];  // per buffer: 64 semi-transparent 2 x 2 tiles

// this unit's data past the program image (its bss; the modules do not model it yet)
extern progRec_t            mapRecs[32];    // the effects that run
extern DR_MODE              D_80156B50[2];  // per buffer: the draw mode of D_80156B68
extern POLY_G4              D_80156B68[2][6];   // per buffer: three pairs of semi-transparent quads
extern unkStage018Streak_t  D_80156D18[64]; // the streaks
extern unkStage018Spark_t   D_80157718[64]; // their tiles' motion
extern DR_MODE              D_801579A0[2];  // per buffer: the draw mode of D_801579B8
extern SPRT                 D_801579B8[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              D_80157A08[2][2]; // per buffer: the texture windows of D_801579B8
extern SVECTOR              D_80157A38;     // Map_StepZoomLines's turn
extern VECTOR               D_80157A40;     // its scale
extern VECTOR               D_80157A50;     // its move
extern MATRIX               D_80157A60;     // the three as a matrix
extern DR_TWIN              D_80157A80[2];  // per buffer: the whole page again
extern s32                  D_80157A98;     // picks the colour of D_801558C8, mod 7
extern LINE_F2              D_80157AA0[2][64];  // per buffer: 64 semi-transparent lines

#endif /* CDSTG018_4C34_H */
