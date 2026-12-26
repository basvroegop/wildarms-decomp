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
void Windows_LiftBox( s32 isLow, s32 isFirst );                               // for zoom.c

const menuPanel_t *Windows_PanelOf( const unsigned long *word );                // for lower.c, while a list is gone through:
s32 Windows_IsHelp( const menuPanel_t *panel );                                 // whether that is the line of help

// the same file: a note of before.S, whenever the game goes on to another window
typedef struct {
    u_long      *ot;            // the entry
    u_long      front;          // what it pointed at
    menuPanel_t *panel;         // what comes now is of the window with this panel, or of one of the two below, or of none
    s32         frames;         // the records of panelPrims used so far
} windowMark_t;

void Backdrops_Run( u_long **ot, s32 buf, s32 by, const VECTOR *trans );
s32  Backdrops_Begin( s32 buf );
s32  Backdrops_Step( progRec_t *rec, u_long **ot );
void Backdrops_DrawAnim( progRec_t *rec, s32 isOnGround );
void Backdrops_GoOn( s32 buf, s32 side );
void Backdrops_SkyOn( s32 buf, s32 side );
s32  Backdrops_IsKnown( const u_long *word );
s32  Backdrops_IsOnGround( const progRec_t *rec );

// sides.c, for zoom.c
void Sides_Keep( void );                // the console's memory as it is now
void Sides_PutBack( void );
s32  Sides_Wrapped( s32 x );            // a way over the world, the shorter one round
s32  Sides_ViewIsAway( void );
void Sides_SetStrip( s32 at );          // for Sides_Edge

// zoom.c
s32  Zoom_Frame( u_long **ot, s32 buf );    // whether it has put the field's picture together
void Zoom_Reset( s32 isBattle );        // no field in this frame

#endif
