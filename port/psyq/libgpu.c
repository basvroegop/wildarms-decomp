// libgpu.c -- libgpu: video memory, the drawing environment, primitives and ordering tables
//
// Video memory is a 1024 x 512 image of 16-bit dots (port/sys/screen.c, which also shows it). Copies to, from and
// within it are done at once. DrawOTag walks the list, checks every packet, keeps the drawing state (area, offset,
// texture page and window) and hands the primitives to raster.c.
//
// While button symbols of the port's own are on the screen there is a second video memory, keptVram (port/sys/buttons.c):
// everything that changes the first changes that one too, and the game reads that one.
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "port.h"
#include "interrupt.h"
#include "raster.h"
#include "wide.h"
#include "film.h"
#include "corners.h"
#include "between.h"
#include "middle.h"
#include "state.h"
#include "../include/lower.h"
#include "../game/idle.h"

#define TAG_END         0xFFFFFF

drawState_t     draw;

static DISPENV  display;
static int      displayOn;

static void ShowDisplay( void );
static void     (*drawSyncCallback)( void );

/* ===== Start and state ===== */

int ResetGraph( int mode )
{
    Log_Print( LOG_GPU, "ResetGraph( %d )", mode );
    if ( ( mode & 7 ) == 0 || ( mode & 7 ) == 5 ) {
        displayOn = 0;
        drawSyncCallback = 0;
        ShowDisplay();
    }
    return 0;
}

int DrawSync( int mode )
{
    if ( !sidesRunning ) {
        if ( mode == 0 ) {
            Port_Apart( Middle_Draw );          // the game's work for the next picture is done
        }
        Interrupt_Deliver();
    }
    return 0;                                   // everything is drawn when DrawOTag returns
}

u_long DrawSyncCallback( void (*func)() )
{
    u_long before = (u_long)drawSyncCallback;

    Log_Print( LOG_GPU, "DrawSyncCallback( %p )", func );
    drawSyncCallback = func;
    return before;
}

void SetDispMask( int mask )
{
    if ( mask != displayOn ) {
        Log_Print( LOG_GPU, "SetDispMask( %d )", mask );
        displayOn = mask;
        ShowDisplay();
    }
}

DRAWENV *SetDefDrawEnv( DRAWENV *env, int x, int y, int w, int h )
{
    setRECT( &env->clip, x, y, w, h );
    env->ofs[0] = x;
    env->ofs[1] = y;
    setRECT( &env->tw, 0, 0, 0, 0 );
    env->tpage = getTPage( 0, 0, 640, 0 );
    env->dtd = 1;
    env->dfe = h <= 256;                        // not interlaced: drawing may touch what is shown
    env->isbg = 0;
    env->r0 = env->g0 = env->b0 = 0;
    return env;
}

DISPENV *SetDefDispEnv( DISPENV *env, int x, int y, int w, int h )
{
    setRECT( &env->disp, x, y, w, h );
    setRECT( &env->screen, 0, 0, 0, 0 );
    env->isinter = env->isrgb24 = 0;
    env->pad0 = env->pad1 = 0;
    return env;
}

/* ===== Video memory ===== */

static int IsInside( const RECT *r )
{
    return r->w > 0 && r->h > 0 && r->x >= 0 && r->y >= 0 && r->x + r->w <= VRAM_W && r->y + r->h <= VRAM_H;
}

static int CheckRect( const char *function, const RECT *r )
{
    if ( !IsInside( r ) ) {
        Log_Print( LOG_GPU, "%s: area %d, %d, %d x %d is not inside video memory", function, r->x, r->y, r->w, r->h );
        return r->w > 0 && r->h > 0;            // the coordinates wrap
    }
    return 1;
}

#define DOT_IN( memory, x, y )  ( memory )[( y ) & ( VRAM_H - 1 )][( x ) & ( VRAM_W - 1 )]

// Puts a dot into both video memories, or the one there is.
#define PUT_DOT( x, y, dot )                            \
    do {                                                \
        DOT_IN( vram, x, y ) = ( dot );                 \
        if ( keptVram ) {                               \
            DOT_IN( keptVram, x, y ) = ( dot );         \
        }                                               \
    } while ( 0 )

// Shapes that wait to be drawn (port/sys/laid.c) are told of what is about to happen to these dots. Always on the port's own stack: whether any wait
// hangs on fast forward, and what the game finds on its stack must not.
typedef void look_t( int x0, int y0, int x1, int y1 );

static struct {
    look_t  *look;
    RECT    at;
} telling;

static void TellNow( void )
{
    const RECT *r = &telling.at;

    if ( IsInside( r ) ) {
        telling.look( r->x, r->y, r->x + r->w - 1, r->y + r->h - 1 );
    } else {
        Laid_Settle();
    }
}

static void Tell( look_t *look, const RECT *r )
{
    telling.look = look;
    telling.at = *r;
    Port_Apart( TellNow );
}

// The finer picture gets what was just written into video memory.
static void Follow( const RECT *r )
{
    if ( IsInside( r ) ) {
        Fine_Coarse( r->x, r->y, r->x + r->w - 1, r->y + r->h - 1 );
    } else {
        Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_H - 1 );        // it wraps, which the game never does
    }
}

static void Fill( const RECT *r, int red, int green, int blue )
{
    u_short colour = red >> 3 | green >> 3 << 5 | blue >> 3 << 10;
    int     x, y;

    Tell( Laid_Clear, r );
    Tell( Laid_Change, r );
    for ( y = 0; y < r->h; y++ ) {
        u_short *row = &DOT_IN( vram, 0, r->y + y );

        if ( IsInside( r ) && !keptVram ) {         // each picture begins with this
            for ( x = r->x; x < r->x + r->w; x++ ) {
                row[x] = colour;
            }
            continue;
        }
        for ( x = 0; x < r->w; x++ ) {
            PUT_DOT( r->x + x, r->y + y, colour );
        }
    }
    Follow( r );
    Stage_Filled( r->x, r->y, r->w, r->h, colour );
}

int ClearImage( RECT *rect, u_char r, u_char g, u_char b )
{
    Log_Print( LOG_GPU, "ClearImage( %d, %d, %d x %d, %02X%02X%02X )", rect->x, rect->y, rect->w, rect->h, r, g, b );
    if ( !sidesRunning && CheckRect( "ClearImage", rect ) ) {
        Fill( rect, r, g, b );
    }
    return 0;
}

int LoadImage( RECT *rect, u_long *p )
{
    const u_short   *from = (const u_short *)p;
    int             x, y;

    Log_Print( LOG_GPU, "LoadImage( %d, %d, %d x %d, %p )", rect->x, rect->y, rect->w, rect->h, p );
    if ( !sidesRunning && CheckRect( "LoadImage", rect ) ) {
        Tell( Laid_Change, rect );
        for ( y = 0; y < rect->h; y++ ) {
            for ( x = 0; x < rect->w; x++ ) {
                PUT_DOT( rect->x + x, rect->y + y, *from );
                from++;
            }
        }
        Follow( rect );
        Stage_Loaded( rect->x, rect->y, rect->w, rect->h );
    }
    return 0;
}

int StoreImage( RECT *rect, u_long *p )
{
    u_short *to = (u_short *)p;
    int     x, y;

    Log_Print( LOG_GPU, "StoreImage( %d, %d, %d x %d, %p )", rect->x, rect->y, rect->w, rect->h, p );
    if ( CheckRect( "StoreImage", rect ) ) {
        Tell( Laid_Read, rect );
        for ( y = 0; y < rect->h; y++ ) {
            for ( x = 0; x < rect->w; x++ ) {
                *to++ = DOT_IN( keptVram ? keptVram : vram, rect->x + x, rect->y + y );
            }
        }
    }
    return 0;
}

static inline __attribute__(( always_inline )) void Copy( u_short (*memory)[VRAM_W], const RECT *from, int x, int y )
{
    static u_short  line[VRAM_W];
    STATE_OUT( "used at once", line );
    int             i, j;

    for ( j = 0; j < from->h; j++ ) {
        for ( i = 0; i < from->w && i < VRAM_W; i++ ) {
            line[i] = DOT_IN( memory, from->x + i, from->y + j );
        }
        for ( i = 0; i < from->w && i < VRAM_W; i++ ) {
            DOT_IN( memory, x + i, y + j ) = line[i];
        }
    }
}

int MoveImage( RECT *rect, int x, int y )
{
    int             moved = 0;
    RECT            to;

    Log_Print( LOG_GPU, "MoveImage( %d, %d, %d x %d, %d, %d )", rect->x, rect->y, rect->w, rect->h, x, y );
    if ( !sidesRunning && CheckRect( "MoveImage", rect ) ) {
        setRECT( &to, x, y, rect->w, rect->h );
        Tell( Laid_Read, rect );
        Tell( Laid_Change, &to );
        moved = Stage_Move( rect->x, rect->y, rect->w, rect->h, x, y );
        if ( !moved && fineBy > 1 && IsInside( rect ) && IsInside( &to ) ) {
            moved = Fine_Move( rect->x, rect->y, rect->w, rect->h, x, y );
        }
        Copy( vram, rect, x, y );
        if ( keptVram ) {
            Copy( keptVram, rect, x, y );
        }
        if ( !moved ) {
            Follow( &to );
        }
    }
    return 0;
}

/* ===== Making primitives ===== */

u_short GetTPage( int tp, int abr, int x, int y )
{
    return getTPage( tp, abr, x, y );
}

u_short GetClut( int x, int y )
{
    return getClut( x, y );
}

void SetPolyF3( POLY_F3 *p )            { setPolyF3( p ); }
void SetPolyF4( POLY_F4 *p )            { setPolyF4( p ); }
void SetPolyFT3( POLY_FT3 *p )          { setPolyFT3( p ); }
void SetPolyFT4( POLY_FT4 *p )          { setPolyFT4( p ); }
void SetPolyG4( POLY_G4 *p )            { setPolyG4( p ); }
void SetLineF3( LINE_F3 *p )            { setLineF3( p ); }
void SetLineG2( LINE_G2 *p )            { setLineG2( p ); }
void SetSprt( SPRT *p )                 { setSprt( p ); }
void SetTile( TILE *p )                 { setTile( p ); }

void SetSemiTrans( void *p, int abe )
{
    setSemiTrans( p, abe );
}

void SetShadeTex( void *p, int tge )
{
    setShadeTex( p, tge );
}

static u_long ModeWord( int dfe, int dtd, int tpage )
{
    return 0xE1000000 | ( dtd ? 0x200 : 0 ) | ( dfe ? 0x400 : 0 ) | ( tpage & 0x9FF );
}

// the texture window in steps of 8 dots: which bits of u and v are replaced, and by what
static u_long WindowWord( const RECT *tw )
{
    if ( !tw ) {
        return 0;
    }
    return 0xE2000000 | ( tw->y & 0xFF ) >> 3 << 15 | ( tw->x & 0xFF ) >> 3 << 10
           | ( -tw->h & 0xFF ) >> 3 << 5 | ( -tw->w & 0xFF ) >> 3;
}

static u_long AreaWord( u_long command, int x, int y )
{
    x = x < 0 ? 0 : x >= VRAM_W ? VRAM_W - 1 : x;
    y = y < 0 ? 0 : y >= VRAM_H ? VRAM_H - 1 : y;
    return command | y << 10 | x;
}

void SetDrawMode( DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw )
{
    setlen( p, 2 );
    p->code[0] = ModeWord( dfe, dtd, tpage );
    p->code[1] = WindowWord( tw );
}

void SetTexWindow( DR_TWIN *p, RECT *tw )
{
    setlen( p, 2 );
    p->code[0] = WindowWord( tw );
    p->code[1] = 0;
}

void SetDrawArea( DR_AREA *p, RECT *r )
{
    setlen( p, 2 );
    p->code[0] = AreaWord( 0xE3000000, r->x, r->y );
    p->code[1] = AreaWord( 0xE4000000, (short)( r->x + r->w - 1 ), (short)( r->y + r->h - 1 ) );
}

/* ===== Ordering tables ===== */

void AddPrim( void *ot, void *p )
{
    addPrim( ot, p );
}

void AddPrims( void *ot, void *p0, void *p1 )
{
    addPrims( ot, p0, p1 );
}

// from the last entry to the first
u_long *ClearOTagR( u_long *ot, int n )
{
    int i;

    ot[0] = TAG_END;
    for ( i = 1; i < n; i++ ) {
        ot[i] = Port_TagAddress( (u_long)&ot[i - 1] ) & 0xFFFFFF;
    }
    return ot;
}

/* ===== Drawing ===== */

static int packets, commands, badPackets;

static void SetState( u_long word )
{
    switch ( word >> 24 ) {
    case 0xE1:
        draw.mode = word;
        break;
    case 0xE2:
        draw.window = word;
        break;
    case 0xE3:
        draw.clipX0 = word & 0x3FF;
        draw.clipY0 = word >> 10 & 0x3FF;       // below video memory: nothing is drawn
        break;
    case 0xE4:
        draw.clipX1 = word & 0x3FF;
        draw.clipY1 = word >> 10 & 0x3FF;
        draw.clipY1 = draw.clipY1 < VRAM_H ? draw.clipY1 : VRAM_H - 1;
        break;
    case 0xE5:
        draw.ofsX = (int)( word << 21 ) >> 21;
        draw.ofsY = (int)( word << 10 ) >> 21;
        break;
    case 0xE6:
        draw.mask = word;
        break;
    }
}

// The number of words of a drawing command, 0 when it is none.
static int CommandLength( const u_long *word, int left )
{
    int code = *word >> 24;
    int gouraud = code >> 4 & 1, textured = code >> 2 & 1;

    if ( code <= 0x01 || code == 0x1F ) {
        return 1;                               // nothing, or the texture cache
    }
    if ( code == 0x02 ) {
        return 3;                               // fill
    }
    if ( code >= 0x20 && code < 0x40 ) {
        int corners = code & 8 ? 4 : 3;

        return 1 + corners * ( 1 + textured ) + gouraud * ( corners - 1 );
    }
    if ( code >= 0x40 && code < 0x60 ) {
        int at;

        if ( !( code & 8 ) ) {
            return 3 + gouraud;
        }
        for ( at = 1; at < left; at += 1 + gouraud ) {
            if ( ( word[at] & 0xF000F000 ) == 0x50005000 ) {
                return at + 1;                  // a line through many points ends with 0x55555555
            }
        }
        return 0;
    }
    if ( code >= 0x60 && code < 0x80 ) {
        return 2 + textured + ( ( code >> 3 & 3 ) == 0 );
    }
    if ( code == 0x80 ) {
        return 4;                               // a copy within video memory
    }
    return code >= 0xE1 && code <= 0xE6 ? 1 : 0;
}

// The part of a texture page a primitive draws with, the last texels included, one way: from and to as the corners say. The
// texture window has steps of 8 texels.
static void Within( int *from, int *to, int step, int place )
{
    if ( step ) {
        *from = ( place & step ) * 8;
        *to = *from | ( ~( step * 8 ) & 0xFF );
    } else if ( *to > 255 ) {
        *from = 0;
        *to = 255;
    }
}

// Before a primitive with a texture is drawn: buttons.c may have another picture for it.
static void LookAtTexture( const u_long *word )
{
    int code = *word >> 24, mode = draw.mode, u0, v0, u1, v1, x, wide, i;

    if ( code < 0x40 ) {
        int count = code & 8 ? 4 : 3, step = code & 0x10 ? 3 : 2;

        u0 = v0 = 255;
        u1 = v1 = 0;
        for ( i = 0; i < count; i++ ) {
            int u = word[2 + i * step] & 0xFF, v = word[2 + i * step] >> 8 & 0xFF;

            u0 = u < u0 ? u : u0;
            v0 = v < v0 ? v : v0;
            u1 = u > u1 ? u : u1;
            v1 = v > v1 ? v : v1;
        }
        mode = word[2 + step] >> 16;
    } else {
        int size = code >> 3 & 3, w = size == 0 ? word[3] & 0x3FF : size == 1 ? 1 : size == 2 ? 8 : 16;

        u0 = word[2] & 0xFF;
        v0 = word[2] >> 8 & 0xFF;
        u1 = u0 + w - 1;
        v1 = v0 + ( size == 0 ? word[3] >> 16 & 0x1FF : w ) - 1;
    }
    Within( &u0, &u1, draw.window & 0x1F, draw.window >> 10 );
    Within( &v0, &v1, draw.window >> 5 & 0x1F, draw.window >> 15 );
    wide = ( mode >> 7 & 3 ) == 0 ? 4 : ( mode >> 7 & 3 ) == 1 ? 2 : 1;        // texels in a word
    x = ( mode & 0xF ) * 64;
    i = ( mode >> 4 & 1 ) * 256;
    Buttons_LookAt( x + u0 / wide, i + v0, x + u1 / wide, i + v1 );
}

static void DrawCommand( const u_long *word, int length )
{
    int     code = *word >> 24;
    RECT    r;

    if ( code == 0x02 ) {
        setRECT( &r, word[1] & 0x3F0, word[1] >> 16 & 0x1FF, ( ( word[2] & 0x3FF ) + 15 ) & ~15, word[2] >> 16 & 0x1FF );
        Fill( &r, *word & 0xFF, *word >> 8 & 0xFF, *word >> 16 & 0xFF );
    } else if ( code >= 0x20 && code < 0x80 && Rush_IsBlind() && draw.clipX1 < 320 && draw.clipY1 < PICTURES_H ) {
        return;                                 // a picture that nobody will see
    } else if ( code >= 0x20 && code < 0x80 ) {
        if ( ( code & 4 ) && !( code >= 0x40 && code < 0x60 ) && ( buttonSymbols || keptVram ) ) {
            LookAtTexture( word );
        }
        if ( keptVram && !Strips_Has( word ) ) {
            Raster_DrawIn( keptVram, word, length );
        }
        if ( stageOn ) {
            Wide_Draw( word, length );
        } else {
            Raster_Draw( word, length );
        }
    } else if ( code == 0x80 ) {
        setRECT( &r, word[1] & 0x3FF, word[1] >> 16 & 0x1FF, ( ( word[3] - 1 ) & 0x3FF ) + 1,
                 ( ( ( word[3] >> 16 ) - 1 ) & 0x1FF ) + 1 );
        MoveImage( &r, word[2] & 0x3FF, word[2] >> 16 & 0x1FF );
    } else {
        SetState( *word );
    }
}

// The address a tag stands for: the program lies between 2 and 16 MB, the console's memory is known by its low bits.
static const u_long *TagAddress( u_long tag )
{
    tag &= 0xFFFFFF;
    return (const u_long *)( tag < RAM_SIZE ? tag | RAM_BASE : tag );
}

// The commands of one packet, without drawing them.
void List_CopyPacket( const u_long *tag, void (*take)( const u_long *word, int length ) )
{
    const u_long    *word = tag + 1;
    int             left = *tag >> 24, length;

    for ( ; left > 0 && ( length = CommandLength( word, left ) ) && length <= left; left -= length, word += length ) {
        take( word, length );
    }
}

// The packets of the list for a wider picture (wide.c).
void List_Copy( const u_long *tag, void (*take)( const u_long *word, int length ) )
{
    int seen;

    for ( seen = 0; seen < 100000; seen++ ) {
        List_CopyPacket( tag, take );
        if ( ( *tag & 0xFFFFFF ) == TAG_END ) {
            break;
        }
        tag = TagAddress( *tag );
    }
}

static void DrawPacket( const u_long *tag )
{
    const u_long    *word = tag + 1;
    int             left = *tag >> 24;

    packets += left != 0;
    while ( left > 0 ) {
        int length = CommandLength( word, left );

        if ( length == 0 || length > left ) {
            if ( badPackets++ < 20 ) {
                Log_Always( "DrawOTag: %p: 0x%08lX with %d words left is no drawing command", tag, *word, left );
            }
            return;
        }
        Log_Print( LOG_PRIM, "%p: 0x%08lX, %d words", tag, *word, length );
        DrawCommand( word, length );
        commands += *word >> 24 >= 0x20 && *word >> 24 < 0x80;
        word += length;
        left -= length;
    }
}

static const u_long *list;
static int          tags;

static void DrawList( void )
{
    const u_long *tag = list;

    packets = commands = tags = 0;
    for ( ;; ) {
        if ( stageOn ) {
            Wide_Tag( tag );
        }
        DrawPacket( tag );
        if ( ( *tag & 0xFFFFFF ) == TAG_END ) {
            break;
        }
        if ( ++tags > 100000 ) {
            Port_Stop( "DrawOTag( %p ): the list has no end", list );
        }
        tag = TagAddress( *tag );
        if ( (u_long)tag & 3 ) {
            Port_Stop( "DrawOTag( %p ): tag %p after %d entries", list, tag, tags );
        }
    }
}

/* ===== A part of the list once more ===== */

static drawState_t          listBegan;          // the state before the list was drawn
static unsigned short       (*into)[VRAM_W];
static int                  (*isWanted)( const u_long *word );

static void DrawWanted( const u_long *word, int length )
{
    int code = *word >> 24;

    if ( code >= 0xE1 ) {
        SetState( *word );
        return;
    }
    if ( code < 0x20 || code >= 0x80 ) {
        return;
    }
    if ( isWanted( word ) ) {
        Raster_DrawApart( into, word, length );
    }
    if ( code < 0x40 && ( code & 4 ) ) {        // a polygon's texture page stays for what comes after it
        draw.mode = ( draw.mode & ~0x9FF ) | ( word[4 + ( code >> 4 & 1 )] >> 16 & 0x9FF );
    }
}

// The primitives of the list just drawn that "wanted" says yes to, by the console's rules into another video memory, for the second screen
// (port/sys/lowerbattle.c). Between Windows_Entry and Windows_EndFrame, so that it is known which window each belongs to.
void List_DrawInto( unsigned short (*memory)[VRAM_W], int (*wanted)( const u_long *word ) )
{
    drawState_t     before = draw;
    const u_long    *tag = list;
    int             seen;

    draw = listBegan;
    into = memory;
    isWanted = wanted;
    for ( seen = 0; seen < 100000; seen++ ) {
        if ( *tag >> 24 ) {
            Windows_Packet( tag );
            List_CopyPacket( tag, DrawWanted );
        } else {
            Windows_Entry( tag );
        }
        if ( ( *tag & 0xFFFFFF ) == TAG_END ) {
            break;
        }
        tag = TagAddress( *tag );
    }
    draw = before;
}

void List_Origin( int *x, int *y )
{
    *x = listBegan.ofsX;
    *y = listBegan.ofsY;
}

static void DrawFrame( void )
{
    unsigned start = Clock_Microseconds() - sidesTook, worked = Clock_Worked() - sidesTook, took, added;     // the sides are part of the drawing
    int      waiting;

    sidesTook = 0;
    Buttons_BeginFrame();
    Fine_Follow();
    if ( Stage_Follow() ) {
        ShowDisplay();
    }
    Corner_NextFrame();
    waiting = Idle_PutIn();
    if ( waiting ) {
        Log_Print( LOG_MID, "idle: fighters 0x%03X", waiting );
    }
    Between_NextList( list );
    Wide_BeginFrame();
    Middle_BeginList();
    listBegan = draw;
    DrawList();
    Idle_TakeOut();
    Laid_EndList();
    added = Clock_Drag( worked );
    worked = Clock_Worked();
    Middle_EndList( Clock_Microseconds() - start );
    Between_ListDrawn();
    Lower_TakeList();
    Wide_EndFrame();
    windowsNoted = stageOn || Lower_WantsList();       // for the next one
    took = Clock_Microseconds() - start - added;
    Log_Print( LOG_GPU, "DrawOTag( %p ): %d tags, %d packets, %d primitives", list, tags, packets, commands );
    added += Clock_Drag( worked );
    Fine_Drawn( took + added );
    Port_DrawingTook( took );
}

void DrawOTag( u_long *p )
{
    list = p;
    Port_Apart( DrawFrame );                    // the course of a battle must not hang on the resolution
    if ( drawSyncCallback ) {
        drawSyncCallback();
    }
    Port_FrameDrawn();
}

DRAWENV *PutDrawEnv( DRAWENV *env )
{
    SetState( AreaWord( 0xE3000000, env->clip.x, env->clip.y ) );
    SetState( AreaWord( 0xE4000000, env->clip.x + env->clip.w - 1, env->clip.y + env->clip.h - 1 ) );
    draw.ofsX = env->ofs[0];
    draw.ofsY = env->ofs[1];
    draw.mode = ModeWord( env->dfe, env->dtd, env->tpage );
    draw.window = WindowWord( &env->tw );
    draw.mask = 0xE6000000;
    if ( env->isbg ) {
        Fill( &env->clip, env->r0, env->g0, env->b0 );
    }
    Middle_Background( env->isbg, env->clip.x, env->clip.y, env->clip.w, env->clip.h,
                       env->r0 >> 3 | env->g0 >> 3 << 5 | env->b0 >> 3 << 10 );
    Log_Print( LOG_GPU, "PutDrawEnv( %d, %d, %d x %d, offset %d, %d, clear %d )", env->clip.x, env->clip.y,
               env->clip.w, env->clip.h, env->ofs[0], env->ofs[1], env->isbg );
    return env;
}

// The number of lines on the screen comes from screen.h, 0 for all 240 (or 480); disp.h may be larger.
static void ShowDisplay( void )
{
    displayArea_t   area;
    int             lines = display.screen.h ? display.screen.h : 240;

    if ( display.isinter && display.disp.h > 256 ) {
        lines *= 2;
    }
    area.x = display.disp.x;
    area.y = display.disp.y;
    area.w = display.disp.w;
    area.h = display.disp.h < lines ? display.disp.h : lines;
    area.more = area.staged = 0;
    area.rgb24 = display.isrgb24;
    area.on = displayOn;
    Screen_SetDisplay( &area );
}

// Another game is taken up, with its own idea of what is shown.
void Display_TakenUp( void )
{
    ShowDisplay();
}

DISPENV *PutDispEnv( DISPENV *env )
{
    display = *env;
    ShowDisplay();
    Log_Print( LOG_GPU, "PutDispEnv( %d, %d, %d x %d )", env->disp.x, env->disp.y, env->disp.w, env->disp.h );
    if ( env->isrgb24 ) {
        // a film's picture is loaded, not drawn: this is its frame
        Film_ShowFrame();
        Port_DrawingTook( Film_TakeTime() );
        Port_FrameDrawn();
    }
    return env;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, draw, display, displayOn );
STATE_CONSOLE( 1, drawSyncCallback );
STATE_OUT( "of one drawing, for messages", packets, commands, badPackets, list, tags );
STATE_OUT( "used at once", telling, listBegan, into, isWanted );
