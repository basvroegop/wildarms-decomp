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
void Strips_Link( u_long **ot, s32 isGames );
void *Strips_New( u_long *entry );      // a primitive more, of 10 words at most, linked into that entry. NULL: there is no room
// ground.c: the ground of a battle that the console leaves out
void Ground_Add( const POLY_FT3 *face, const SVECTOR *v0, const SVECTOR *v1, const SVECTOR *v2, u_long *table, s32 shift, s32 last );

void Backdrops_Run( u_long **ot, s32 buf, s32 by, const VECTOR *trans );

#endif
