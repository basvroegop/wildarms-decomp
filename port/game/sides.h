// sides.h -- what sides.c and backdrops.c share: the strips beside the field's picture
#ifndef PORT_SIDES_H
#define PORT_SIDES_H

#define SIDE_BY         256             // how far the camera moves for a strip: enough for the widest one (twice WIDE_MOST), and what
                                        // repeats on the screen every 256 dots goes on there where it was

// The column where the console's picture ends on that side (1: right, -1: left), as the strip's primitives count it.
s32 Sides_Edge( s32 side );
void Backdrops_GoOn( s32 buf, s32 side );

#endif
