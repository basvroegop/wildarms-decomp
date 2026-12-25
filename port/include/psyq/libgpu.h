// libgpu.h -- video memory, primitives and the lists they are drawn from: port/psyq/libgpu.c
//
// A primitive is a packet as the drawing chip wants it, with a tag in front: the address of the next one in 24 bits, and how many words the packet has. Most
// begin with a colour and the chip's code; then come corners, each with its place in the texture (and a word's upper half with the palette or the texture page) and its colour if it
// has one. Two bits of the code are switches: 1 leaves the texture's colours as they are, 2 lets what is behind shine through.
#ifndef PORT_PSYQ_LIBGPU_H
#define PORT_PSYQ_LIBGPU_H

typedef struct {
    short   x, y, w, h;
} RECT;

/* ===== The screen and the place to draw ===== */

typedef struct {
    u_long  tag;
    u_long  code[15];
} DR_ENV;

typedef struct {
    RECT    clip;                       // nothing is drawn outside
    short   ofs[2];                     // added to every corner
    RECT    tw;                         // the window that textures repeat in
    u_short tpage;
    u_char  dtd;                        // smooth colours in a dot pattern
    u_char  dfe;                        // also what is shown just now may be drawn on
    u_char  isbg, r0, g0, b0;           // the clip is filled with a colour first
    DR_ENV  dr_env;
} DRAWENV;

typedef struct {
    RECT    disp;                       // the part of video memory that is shown
    RECT    screen;                     // where on the television
    u_char  isinter, isrgb24;
    u_char  pad0, pad1;
} DISPENV;

int     ResetGraph( int mode );
int     DrawSync( int mode );
u_long  DrawSyncCallback( void (*func)() );
void    SetDispMask( int mask );
DRAWENV *SetDefDrawEnv( DRAWENV *env, int x, int y, int w, int h );
DISPENV *SetDefDispEnv( DISPENV *env, int x, int y, int w, int h );
DRAWENV *PutDrawEnv( DRAWENV *env );
DISPENV *PutDispEnv( DISPENV *env );

int     ClearImage( RECT *rect, u_char r, u_char g, u_char b );
int     LoadImage( RECT *rect, u_long *p );
int     StoreImage( RECT *rect, u_long *p );
int     MoveImage( RECT *rect, int x, int y );

/* ===== Primitives ===== */

// what all begin with
typedef struct {
    unsigned    addr : 24;
    unsigned    len : 8;
    u_char      r0, g0, b0, code;
} P_TAG;

#define PRIM_HEAD       u_long tag; u_char r0, g0, b0, code

typedef struct {
    PRIM_HEAD;
    short   x0, y0, x1, y1, x2, y2;
} POLY_F3;

typedef struct {
    PRIM_HEAD;
    short   x0, y0, x1, y1, x2, y2, x3, y3;
} POLY_F4;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  u0, v0;
    u_short clut;
    short   x1, y1;
    u_char  u1, v1;
    u_short tpage;
    short   x2, y2;
    u_char  u2, v2;
    u_short pad1;
} POLY_FT3;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  u0, v0;
    u_short clut;
    short   x1, y1;
    u_char  u1, v1;
    u_short tpage;
    short   x2, y2;
    u_char  u2, v2;
    u_short pad1;
    short   x3, y3;
    u_char  u3, v3;
    u_short pad2;
} POLY_FT4;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  r1, g1, b1, pad1;
    short   x1, y1;
    u_char  r2, g2, b2, pad2;
    short   x2, y2;
} POLY_G3;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  r1, g1, b1, pad1;
    short   x1, y1;
    u_char  r2, g2, b2, pad2;
    short   x2, y2;
    u_char  r3, g3, b3, pad3;
    short   x3, y3;
} POLY_G4;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  u0, v0;
    u_short clut;
    u_char  r1, g1, b1, p1;
    short   x1, y1;
    u_char  u1, v1;
    u_short tpage;
    u_char  r2, g2, b2, p2;
    short   x2, y2;
    u_char  u2, v2;
    u_short pad2;
} POLY_GT3;

typedef struct {
    PRIM_HEAD;
    short   x0, y0, x1, y1;
} LINE_F2;

typedef struct {
    PRIM_HEAD;
    short   x0, y0, x1, y1, x2, y2;
    u_long  pad;                        // 0x55555555: no more corners
} LINE_F3;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  r1, g1, b1, p1;
    short   x1, y1;
} LINE_G2;

typedef struct {
    PRIM_HEAD;
    short   x0, y0;
    u_char  u0, v0;
    u_short clut;
    short   w, h;
} SPRT;

typedef struct {
    PRIM_HEAD;
    short   x0, y0, w, h;
} TILE;

// packets that draw nothing and change how the next ones are drawn: texture page and window, window, area
typedef struct {
    u_long  tag;
    u_long  code[2];
} DR_MODE;

// the word that sets the page: with dithering, and drawing in the picture that is shown
#define _get_mode( dfe, dtd, tpage ) \
    ( 0xE1000000 | ( ( dtd ) ? 0x200 : 0 ) | ( ( dfe ) ? 0x400 : 0 ) | ( ( tpage ) & 0x9FF ) )

typedef struct {
    u_long  tag;
    u_long  code[2];
} DR_TWIN;

typedef struct {
    u_long  tag;
    u_long  code[2];
} DR_AREA;

#define setlen( p, n )          ( ( (P_TAG *)( p ) )->len = (u_char)( n ) )
#define setcode( p, c )         ( ( (P_TAG *)( p ) )->code = (u_char)( c ) )
#define getcode( p )            ( (u_char)( ( (P_TAG *)( p ) )->code ) )
#define setaddr( p, to )        ( ( (P_TAG *)( p ) )->addr = (u_long)( to ) )
#define getaddr( p )            ( (u_long)( ( (P_TAG *)( p ) )->addr ) )

#define setPrim( p, n, c )      ( setlen( p, n ), setcode( p, c ) )
#define setPolyF3( p )          setPrim( p, 4, 0x20 )
#define setPolyFT3( p )         setPrim( p, 7, 0x24 )
#define setPolyF4( p )          setPrim( p, 5, 0x28 )
#define setPolyFT4( p )         setPrim( p, 9, 0x2C )
#define setPolyG4( p )          setPrim( p, 8, 0x38 )
#define setLineF2( p )          setPrim( p, 3, 0x40 )
#define setLineF3( p )          ( setPrim( p, 5, 0x48 ), ( p )->pad = 0x55555555 )
#define setLineG2( p )          setPrim( p, 4, 0x50 )
#define setTile( p )            setPrim( p, 3, 0x60 )
#define setSprt( p )            setPrim( p, 4, 0x64 )

#define setShadeTex( p, on )    ( ( on ) ? setcode( p, getcode( p ) | 1 ) : setcode( p, getcode( p ) & ~1 ) )
#define setSemiTrans( p, on )   ( ( on ) ? setcode( p, getcode( p ) | 2 ) : setcode( p, getcode( p ) & ~2 ) )

#define setRGB0( p, r, g, b )   ( ( p )->r0 = ( r ), ( p )->g0 = ( g ), ( p )->b0 = ( b ) )
#define setRGB1( p, r, g, b )   ( ( p )->r1 = ( r ), ( p )->g1 = ( g ), ( p )->b1 = ( b ) )
#define setRGB2( p, r, g, b )   ( ( p )->r2 = ( r ), ( p )->g2 = ( g ), ( p )->b2 = ( b ) )
#define setRGB3( p, r, g, b )   ( ( p )->r3 = ( r ), ( p )->g3 = ( g ), ( p )->b3 = ( b ) )

#define setXY0( p, xa, ya )     ( ( p )->x0 = ( xa ), ( p )->y0 = ( ya ) )
#define setXY1( p, xb, yb )     ( ( p )->x1 = ( xb ), ( p )->y1 = ( yb ) )
#define setXY2( p, xa, ya, xb, yb )                 ( setXY0( p, xa, ya ), setXY1( p, xb, yb ) )
#define setXY3( p, xa, ya, xb, yb, xc, yc )         ( setXY2( p, xa, ya, xb, yb ), ( p )->x2 = ( xc ), ( p )->y2 = ( yc ) )
#define setXY4( p, xa, ya, xb, yb, xc, yc, xd, yd ) ( setXY3( p, xa, ya, xb, yb, xc, yc ), ( p )->x3 = ( xd ), ( p )->y3 = ( yd ) )
#define setXYWH( p, x, y, w, h ) \
    setXY4( p, x, y, ( x ) + ( w ), y, x, ( y ) + ( h ), ( x ) + ( w ), ( y ) + ( h ) )
#define setWH( p, width, height )                   ( ( p )->w = ( width ), ( p )->h = ( height ) )

#define setUV0( p, ua, va )     ( ( p )->u0 = ( ua ), ( p )->v0 = ( va ) )
#define setUV3( p, ua, va, ub, vb, uc, vc ) \
    ( setUV0( p, ua, va ), ( p )->u1 = ( ub ), ( p )->v1 = ( vb ), ( p )->u2 = ( uc ), ( p )->v2 = ( vc ) )
#define setUV4( p, ua, va, ub, vb, uc, vc, ud, vd ) ( setUV3( p, ua, va, ub, vb, uc, vc ), ( p )->u3 = ( ud ), ( p )->v3 = ( vd ) )
#define setUVWH( p, u, v, w, h ) \
    setUV4( p, u, v, ( u ) + ( w ), v, u, ( v ) + ( h ), ( u ) + ( w ), ( v ) + ( h ) )

#define setRECT( r, left, top, width, height ) \
    ( ( r )->x = ( left ), ( r )->y = ( top ), ( r )->w = ( width ), ( r )->h = ( height ) )
#define setVector( v, x, y, z ) ( ( v )->vx = ( x ), ( v )->vy = ( y ), ( v )->vz = ( z ) )
#define applyVector( v, x, y, z, op )               ( ( v )->vx op ( x ), ( v )->vy op ( y ), ( v )->vz op ( z ) )

// A texture's place in one word: which page of 64 x 256 dots (x, y), how many colours (tp: 4, 8 or 15 bits), how it shines through (abr); and its palette's.
#define getTPage( tp, abr, x, y ) \
    ( ( ( tp ) & 3 ) << 7 | ( ( abr ) & 3 ) << 5 | ( ( y ) & 0x100 ) >> 4 | ( ( x ) & 0x3FF ) >> 6 | ( ( y ) & 0x200 ) << 2 )
#define getClut( x, y )         ( ( y ) << 6 | ( ( x ) >> 4 & 0x3F ) )

u_short GetTPage( int tp, int abr, int x, int y );
u_short GetClut( int x, int y );
void    SetSemiTrans( void *p, int abe );
void    SetShadeTex( void *p, int tge );

void    SetPolyF3( POLY_F3 *p );
void    SetPolyFT3( POLY_FT3 *p );
void    SetPolyF4( POLY_F4 *p );
void    SetPolyFT4( POLY_FT4 *p );
void    SetPolyG4( POLY_G4 *p );
void    SetLineF3( LINE_F3 *p );
void    SetLineG2( LINE_G2 *p );
void    SetTile( TILE *p );
void    SetSprt( SPRT *p );
void    SetDrawMode( DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw );
void    SetTexWindow( DR_TWIN *p, RECT *tw );
void    SetDrawArea( DR_AREA *p, RECT *r );

/* ===== Lists ===== */

// An ordering table: an entry leads to what lies at that depth, and that to the next entry. A new primitive goes in front.
#define addPrim( ot, p )        ( setaddr( p, getaddr( ot ) ), setaddr( ot, p ) )
#define addPrims( ot, p0, p1 )  ( setaddr( p1, getaddr( ot ) ), setaddr( ot, p0 ) )

u_long  *ClearOTagR( u_long *ot, int n );
void    AddPrim( void *ot, void *p );
void    AddPrims( void *ot, void *p0, void *p1 );
void    DrawOTag( u_long *p );

#endif
