// libetc.h -- the vertical blank and the controllers' buttons: port/psyq/libetc.c
#ifndef PORT_LIBETC_H
#define PORT_LIBETC_H

int     ResetCallback( void );
int     StopCallback( void );
int     VSyncCallback( void (*f)() );
int     VSync( int mode );

void    PadInit( int mode );
void    PadStop( void );
u_long  PadRead( int id );

// Bits of PadRead: the first controller has the lower half, the second the upper one. L is the hand on the direction pad, R the one on the four
// with a sign: triangle is up, cross down, square left and circle right.
#define PADL2       0x0001
#define PADR2       0x0002
#define PADL1       0x0004
#define PADR1       0x0008
#define PADRup      0x0010
#define PADRright   0x0020
#define PADRdown    0x0040
#define PADRleft    0x0080
#define PADselect   0x0100
#define PADstart    0x0800
#define PADLup      0x1000
#define PADLright   0x2000
#define PADLdown    0x4000
#define PADLleft    0x8000

#endif
