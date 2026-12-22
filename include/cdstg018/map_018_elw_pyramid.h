// map_018_elw_pyramid.h -- what cdstg018's map unit defines (src/cdstg018/map_018_elw_pyramid.c;
// invented names, R7)

#ifndef CDSTG018_MAP_018_ELW_PYRAMID_H
#define CDSTG018_MAP_018_ELW_PYRAMID_H

#include "cdstg/cdstg.h"

// One of the 64 lines of Map_StepZoomLines (zoomLines; invented names, R7): a line between two
// points, and the point of the dot with it
typedef struct {
    SVECTOR     head;           // the line's first point (Map_ResetZoomLine: random x, y, z)
    SVECTOR     tail;           // its second point (starts at the first)
    SVECTOR     dot;            // the dot's point (Map_ResetZoomDot)
    s16         stepX;          // the step per frame, first of the head, then of the tail
    s16         stepY;
    s16         stepZ;          // z / frames (Map_ResetZoomLine)
    s16         unk_1E;
    s16         frames;         // how long the head moves, and then the tail: 8..15
    s16         left;           // frames left of that
    s16         tailMoves;      // 0 the head moves, 1 the tail
    s16         hidden;         // not drawn while set (Map_StepZoomLines)
} zoomLine_t;

// The motion of line i's dot (zoomDots; invented names, R7)
typedef struct {
    s16         stepX;
    s16         stepY;
    s16         stepZ;          // z / left (Map_ResetZoomDot)
    s16         unk_6;
    s16         left;           // frames left: 12..19 or 24..31, then 5 or 15 more
} zoomDot_t;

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
extern s16                  lightBeamsReady; // 1 once Map_StartLightBeams has set up its quads
extern s16                  lightBeamSpots[23][2]; // per rectangle (currentRect): the quads' x, y
extern s16                  lightBeamCorners[6][8]; // per quad: its corners about that
extern s16                  zoomColours[7][3]; // colours: r, then b, then g (Map_SetZoomColour)
extern TILE                 zoomDotPrims[2][64]; // per buffer: 64 semi-transparent 2 x 2 tiles

// this unit's data past the program image (its bss; the modules do not model it yet)
extern progRec_t            mapRecs[32];    // the effects that run
extern DR_MODE              lightBeamModes[2]; // per buffer: the draw mode of lightBeams
extern POLY_G4              lightBeams[2][6];   // per buffer: three pairs of semi-transparent quads
extern zoomLine_t  zoomLines[64];  // the lines, and where the dots are
extern zoomDot_t   zoomDots[64];   // the dots\' motion
extern DR_MODE              twoLayerModes[2]; // per buffer: the draw mode of twoLayerSprites
extern SPRT                 twoLayerSprites[2][2]; // per buffer: two sprites one above the other
extern DR_TWIN              twoLayerWindows[2][2]; // per buffer: the texture windows of
                                                   // twoLayerSprites
extern SVECTOR              zoomTurn;       // Map_StepZoomLines's turn
extern VECTOR               zoomScale;      // its scale
extern VECTOR               zoomMove;       // its move
extern MATRIX               zoomMatrix;     // the three as a matrix
extern DR_TWIN              twoLayerPages[2]; // per buffer: the whole page again
extern s32                  zoomColourTicks; // picks the colour of zoomColours, mod 7
extern LINE_F2              zoomLinePrims[2][64]; // per buffer: 64 semi-transparent lines

#endif /* CDSTG018_MAP_018_ELW_PYRAMID_H */
