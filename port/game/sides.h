// sides.h -- what sides.c and backdrops.c share: the strips beside the field's picture
#ifndef PORT_SIDES_H
#define PORT_SIDES_H

#define ABS( x )        ( ( x ) < 0 ? -( x ) : ( x ) )
#define PICTURE_W       320
#define PICTURE_H       240
#define SIDE_BY         256             // how far the camera moves for a strip: enough for the widest one (twice WIDE_MOST), and what
                                        // repeats on the screen every 256 dots goes on there where it was

// The column where the console's picture ends on that side (1: right, -1: left), as the strip's primitives count it.
s32 Sides_Edge( s32 side );
// strips.c: the rows of tiles above and below the picture
void Strips_DrawLayer( fldLayer_t *rec, s32 i, s32 buf, s32 rise );
void Strips_TakeQuads( s32 n, s32 buf );    // the figures of quadLists[n]
void Strips_Link( u_long **ot, s32 isGames );
void *Strips_New( u_long *entry );      // a primitive more, of 10 words at most, linked into that entry. NULL: there is no room

// ground.c: a face of a battle's ground, for Ground_Run
typedef struct {
    const POLY_FT3  *prim;
    const CVECTOR   *colour;
    u_long          *table;             // the ordering table, of which an entry is for 1 << shift of the depth
    s32             shift, last;
} groundFace_t;

extern groundFace_t groundFace;

void Ground_Run( void );                // port/sys/before.S: Ground_Add, not on the game's stack

// windows.c
s32 Windows_ShiftOf( const menuPanel_t *panel, s32 left, s32 right );       // for enemies.c

// the same file: a note of before.S, whenever the game goes on to another window
typedef struct {
    u_long      *ot;            // the entry
    u_long      front;          // what it pointed at
    menuPanel_t *panel;         // what comes now is of the window with this panel, or of one of the two below, or of none
    s32         frames;         // the records of panelPrims used so far
} windowMark_t;

void Backdrops_Run( u_long **ot, s32 buf, s32 by, const VECTOR *trans );

#endif
