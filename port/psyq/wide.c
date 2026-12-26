// wide.c -- a picture that shows more than the console's: what is drawn beside its 320 dots, and in the rows it leaves black
//
// The game knows nothing of it. Its list is drawn into the console's video memory as ever, and every primitive of it once more
// on the stage (port/sys/stage.c), where the drawing area may reach further to the sides. What that gives depends on what
// the game draws:
// - In a battle the models, the ground and the sky go on beyond the edge of the picture: the area is simply wider.
// - On the field the game draws no more tiles and figures than the picture holds. port/game/sides.c lets it draw what lies
//   beside its picture in lists of their own (Wide_AddSide), and here they are put in their place.
// - What lies on the screen (windows, letters) stays in the middle, where it is on the console. The windows that stand at a side
//   there stand at the side of this picture (port/game/windows.c). A plain rectangle over the whole width, like a fade, a flash or
//   the bar behind a message, goes over the whole width of this one too.
// - The wipe before a battle takes the picture of the field apart, in tiles, and the sides in the same way.
// - Everything else stays in the middle with black beside it.
// - With the field from nearer or farther (zoomed.c) all of it comes from another list. The game's own goes into the console's picture alone.
//
// Above and below, the game keeps the first and the last 8 of its 240 rows black: what it draws there is cut off. With the
// option "Black strips" it is not (WithStrips). The models of a battle, figures and effects go on there by themselves; rows of
// tiles for the field come from port/game/strips.c.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "raster.h"
#include "wide.h"
#include "corners.h"
#include "zoomed.h"
#include "state.h"
#include "../include/lower.h"

#define PICTURE_W       320
#define PICTURE_H       240

typedef struct {
    int     kind;                               // wideScene_t
    int     left, right, shift, rise;
    int     isWindow, windowLeft, windowRight;  // the game shows a part of the field, and here it is these columns
} scene_t;

static const scene_t usual = { WIDE_NOT, 0, PICTURE_W };
static scene_t  scene = { WIDE_NOT, 0, PICTURE_W };
static unsigned screenFrom, screenTo;           // where the list of the screen has its entries
static int      onScreen;                       // the packets that come now belong to it
static int      sidesDrawn;
int             wipeRunning;                    // Btl_DrawWipe has run in this frame (port/sys/before.S)
int             wipeQuick;                      // the setting quickWipe as it was when the wipe began: it can change in the middle

/* ===== The sides of the field ===== */

#define SIDES           2

typedef struct {
    int             by, left, right;
    int             words;
    int             room;
    unsigned long   *packets;                   // each command with its number of words before it, and MAPS_OWN; after it what
                                                // corners.c knows of each of them
} side_t;

static side_t   sides[SIDES];
static int      sideCount;

#define MAPS_OWN        0x100
#define STAYS           0x200                       // and a sky of small pieces: Backdrops_Stays
#define COVER           0x400                       // or a black cover from the left: Backdrops_Covers
#define WORDS           0xFF

// Whether the program of the map has made this primitive: it lies in the memory that has the program.
static int IsMapsOwn( const unsigned long *word )
{
    return (unsigned)word >= 0x8014F000 && (unsigned)word < 0x80164000;
}

int Wide_KindOf( const unsigned long *word )
{
    return !IsMapsOwn( word ) ? 0 : Backdrops_Stays( word ) ? MAPS_OWN | STAYS : Backdrops_Covers( word ) ? MAPS_OWN | COVER : MAPS_OWN;
}

static void Take( const unsigned long *word, int length )
{
    side_t *s = &sides[sideCount];

    if ( s->words + 1 + 2 * length > s->room ) {
        s->room = s->room ? s->room * 2 : 65536;
        s->packets = realloc( s->packets, s->room * sizeof( *s->packets ) );
        if ( !s->packets ) {
            Port_Stop( "no memory for a wider picture" );
        }
    }
    s->packets[s->words++] = length | Wide_KindOf( word );
    memcpy( &s->packets[s->words], word, length * sizeof( *word ) );
    s->words += length;
    if ( fineBy > 1 ) {
        Corner_Keep( word, length, (unsigned *)&s->packets[s->words] );
    } else {
        memset( &s->packets[s->words], 0, length * sizeof( *word ) );
    }
    s->words += length;
}

void Wide_AddSide( const unsigned long *list, int by, int left, int right )
{
    side_t *s = &sides[sideCount];

    s->by = by;
    s->left = left;
    s->right = right;
    s->words = 0;
    List_Copy( list, Take );
    sideCount++;
}

/* ===== What the next picture shows ===== */

void Wide_SetScene( int kind, int left, int right, int shift, int rise )
{
    scene.kind = kind;
    scene.left = left < -wideBy ? -wideBy : left;
    scene.right = right > PICTURE_W + wideBy ? PICTURE_W + wideBy : right;
    scene.shift = shift;
    scene.rise = tallBy ? rise : 0;
    scene.isWindow = 0;
}

void Wide_SetWindow( int left, int right )
{
    scene.isWindow = 1;
    scene.windowLeft = left > scene.left ? left : scene.left;
    scene.windowRight = right < scene.right ? right : scene.right;
}

void Wide_SetScreenList( const void *table, int entries )
{
    screenFrom = (unsigned)table;
    screenTo = screenFrom + entries * sizeof( unsigned long );
}

// Which of the two pictures is drawn, and its first row.
static int IsSecond( void )
{
    return Stage_Second( draw.clipY0, draw.clipY1 );
}

static int Top( void )
{
    return IsSecond() ? SECOND_TOP : 0;
}

void Wide_BeginFrame( void )
{
    onScreen = 1;
    sidesDrawn = 0;
    if ( wipeRunning ) {
        wipeRunning = 0;
        Wide_SetScene( WIDE_WIPE, -PICTURE_W, 2 * PICTURE_W, 0, 0 );
    } else {
        wipeQuick = quickWipe;
    }
    if ( stageOn ) {
        stageRange_t range = { scene.left, scene.right, scene.shift, scene.rise };

        Zoomed_Say( &range );
        Stage_SetRange( IsSecond(), &range );
        Stage_Settle();
    }
}

void Wide_EndFrame( void )
{
    Wide_SetScene( WIDE_NOT, 0, PICTURE_W, 0, 0 );
    Strips_TakeOut();
    Windows_EndFrame();
    sideCount = 0;
    Zoomed_Forget();
}

// The entries of an ordering table say which list the packets after them belong to.
void Wide_Tag( const unsigned long *tag )
{
    if ( *tag >> 24 == 0 ) {
        int wasOnScreen = onScreen;

        onScreen = (unsigned)tag >= screenFrom && (unsigned)tag < screenTo;
        if ( onScreen && !wasOnScreen && Zoomed_IsThere() ) {
            Zoomed_Draw();
        }
        if ( onScreen ) {
            Windows_Entry( tag );
        }
    } else if ( onScreen ) {
        Windows_Packet( tag );
    }
}

/* ===== Drawing on the stage ===== */

// by: the stage's column for the console's column 0. rise: how many rows further up than on the console. Nothing goes beyond the
// stage's columns x0 to x1; the rows are those of the draw area.
static void OnStage( const unsigned long *word, int length, int by, int rise, int x0, int x1 )
{
    drawState_t usual = draw;
    int         down = Stage_Down( IsSecond() );

    draw.part = DRAW_STAGE;
    draw.stageX = by;
    draw.stageY = down - rise;
    draw.stageRise = rise;
    draw.ofsX += by;
    draw.ofsY += down - rise;
    draw.clipX0 = x0;
    draw.clipX1 = x1;
    draw.clipY0 += down;
    draw.clipY1 += down;
    if ( x0 <= x1 ) {
        Raster_Draw( word, length );
    }
    draw = usual;
}

static int IsWholeWidth( void )
{
    return draw.clipX0 == 0 && draw.clipX1 == PICTURE_W - 1;
}

static int Between( int n, int least, int most )
{
    return n < least ? least : n > most ? most : n;
}

// The draw area without the strips the game keeps free, for something that lies rise rows further up. Smaller areas stay as they are,
// such as a window's for what scrolls in it; one of the field's, round the leader, moves with the field and may reach the edge.
static void WithStrips( int isField, int rise )
{
    int top = Top(), last = top + PICTURE_H - 1;

    if ( tallBy && ( isField || IsWholeWidth() ) ) {
        draw.clipY0 = draw.clipY0 <= top + STRIP ? top : Between( draw.clipY0 - rise, top, last );
        draw.clipY1 = draw.clipY1 >= last - STRIP ? last : Between( draw.clipY1 - rise, top, last );
    }
}

static int Signed11( unsigned long n )
{
    return (int)( n << 21 ) >> 21;
}

static unsigned long Place( int x, int y )
{
    return ( ( y - draw.ofsY ) & 0xFFFF ) << 16 | ( ( x - draw.ofsX ) & 0xFFFF );
}

static void Heighten( int top, int *y0, int *y1 )
{
    if ( tallBy && *y0 <= top + STRIP && *y1 > top + STRIP ) {
        *y0 = *y0 < top ? *y0 : top;
    }
    if ( tallBy && *y1 >= top + PICTURE_H - STRIP && *y0 < top + PICTURE_H - STRIP ) {
        *y1 = *y1 > top + PICTURE_H ? *y1 : top + PICTURE_H;
    }
}

// A plain rectangle over the whole width, or more, as one over the width of the wider picture; one that reaches the first or the last
// row the game shows covers the strip there as well. Others are given back as they are.
static const unsigned long *Stretch( const unsigned long *word, int length )
{
    static unsigned long    wider[12];
    STATE_OUT( "used at once", wider );
    int                     code = *word >> 24 & 0xFC, step = code == 0x38 ? 2 : 1, top = Top(), i, x, y, y0, y1;

    if ( code == 0x60 ) {
        x = Signed11( word[1] ) + draw.ofsX;
        if ( x > 0 || x + (int)( word[2] & 0x3FF ) < PICTURE_W ) {
            return word;
        }
        y0 = Signed11( word[1] >> 16 ) + draw.ofsY;
        y1 = y0 + ( word[2] >> 16 & 0x1FF );
        Heighten( top, &y0, &y1 );
        memcpy( wider, word, length * sizeof( *word ) );
        wider[1] = Place( scene.left, y0 );
        wider[2] = ( y1 - y0 ) << 16 | ( scene.right - scene.left );
        return wider;
    }
    if ( code != 0x28 && code != 0x38 ) {
        return word;
    }
    if ( word[1] >> 16 != word[1 + step] >> 16 || word[1 + 2 * step] >> 16 != word[1 + 3 * step] >> 16 ) {
        return word;
    }
    memcpy( wider, word, length * sizeof( *word ) );
    y0 = Signed11( word[1] >> 16 ) + draw.ofsY;
    y1 = Signed11( word[1 + 2 * step] >> 16 ) + draw.ofsY;
    if ( y0 <= y1 ) {
        Heighten( top, &y0, &y1 );
    }
    for ( i = 0; i < 4; i++ ) {
        int right = i % 2;

        x = Signed11( word[1 + i * step] ) + draw.ofsX;
        if ( Signed11( word[1] ) > Signed11( word[1 + step] ) ) {
            right = !right;
        }
        if ( right ? x < PICTURE_W : x > 0 ) {
            return word;
        }
        y = i < 2 ? y0 : y1;
        wider[1 + i * step] = Place( right ? scene.right : scene.left, y );
    }
    return wider;
}

// The highest and the lowest row of a polygon or a rectangle and its width, in the picture. 0: it is a line.
static int Extent( const unsigned long *word, int *y0, int *y1, int *w )
{
    int code = *word >> 24, step = 1 + ( code >> 2 & 1 ) + ( code >> 4 & 1 ), corners = code & 8 ? 4 : 3, down = draw.ofsY - Top(), i;
    int x0 = 0x7FFF, x1 = -0x8000;

    if ( code >= 0x40 && code < 0x60 ) {
        return 0;
    }
    if ( code >= 0x60 ) {
        const unsigned long size = code & 0x18 ? 0 : word[code & 4 ? 3 : 2];

        *y0 = Signed11( word[1] >> 16 ) + down;
        *y1 = *y0 + ( size >> 16 & 0x1FF );
        *w = size & 0x3FF;
        return 1;
    }
    *y0 = 0x7FFF;
    *y1 = -0x8000;
    for ( i = 0; i < corners; i++ ) {
        int x = Signed11( word[1 + i * step] ), y = Signed11( word[1 + i * step] >> 16 ) + down;

        *y0 = y < *y0 ? y : *y0;
        *y1 = y > *y1 ? y : *y1;
        x0 = x < x0 ? x : x0;
        x1 = x > x1 ? x : x1;
    }
    *w = x1 - x0;
    return 1;
}

// A primitive of the field, the game's own or one of a strip at the side. Near the upper and lower end of a room the picture lies
// a few rows further up or down than the console's (rise). What a map's program lays over the screen (darkness, waves, a sky) has
// just 240 rows, as the console's picture has, and would end before this one does:
// - What covers all of them does not move with the ground. It covers this picture just so.
// - Others are part of something that does, such as a wave of 120 polygons. Those move, and the rows that are left at the end get what the
//   effect has there without that: its last rows once more.
// - A sky made of small pieces (STAYS) covers all rows together, and stays as well.
#define LARGE_H         200
#define LARGE_W         300

// Made for the rows the game shows: to the end of those of the picture. (A wave's are lower: there are others above and below)
const unsigned long *Wide_Lengthen( const unsigned long *word, int length, int kind )
{
    static unsigned long    longer[12];
    static unsigned         kept[12];
    STATE_OUT( "used at once", longer, kept );
    int                     y0, y1, w, i;

    if ( tallBy && kind && Extent( word, &y0, &y1, &w ) && *word >> 24 < 0x40 && ( w >= LARGE_W || kind & STAYS ) && y1 - y0 >= STRIP
         && ( ( y0 > 0 && y0 <= STRIP + 1 ) || ( y1 >= PICTURE_H - STRIP && y1 < PICTURE_H ) ) ) {
        int step = 1 + ( *word >> 26 & 1 ) + ( *word >> 28 & 1 ), corners = *word >> 27 & 1 ? 4 : 3, down = draw.ofsY - Top();

        memcpy( longer, word, length * sizeof( *word ) );
        Corner_Keep( word, length, kept );          // the edge that stays has to meet what lies beside it
        Corner_Give( longer, length, kept );
        for ( i = 0; i < corners; i++ ) {
            int y = Signed11( word[1 + i * step] >> 16 ) + down, was = y;

            y = y > 0 && y <= STRIP + 1 && y == y0 ? 0 : y >= PICTURE_H - STRIP && y < PICTURE_H && y == y1 ? PICTURE_H : y;
            kept[1 + i * step] &= y == was ? 0xFFFFFFFF : 0xFFFF0000;
            longer[1 + i * step] = ( ( y - down ) & 0xFFFF ) << 16 | ( word[1 + i * step] & 0xFFFF );
        }
        return longer;
    }
    return word;
}

static void InField( const unsigned long *word, int length, int by, int x0, int x1, int kind )
{
    int     rise = scene.rise, top = Top(), clipY0 = draw.clipY0, clipY1 = draw.clipY1, y0, y1, w;

    if ( !tallBy || !kind || !Extent( word, &y0, &y1, &w ) || ( !( kind & STAYS ) && w < LARGE_W && y1 - y0 < LARGE_H ) ) {
        OnStage( word, length, by, rise, x0, x1 );
        return;
    }
    word = Wide_Lengthen( word, length, kind );
    Extent( word, &y0, &y1, &w );
    if ( kind & STAYS || ( y0 >= -2 && y0 <= 0 && y1 >= PICTURE_H && y1 <= PICTURE_H + 2 ) ) {
        OnStage( word, length, by, 0, x0, x1 );
        return;
    }
    OnStage( word, length, by, rise, x0, x1 );
    if ( rise > 0 && y1 > PICTURE_H - rise && y1 <= PICTURE_H + 2 ) {
        draw.clipY0 = top + Between( ( y1 > PICTURE_H ? y1 : PICTURE_H ) - rise, clipY0 - top, PICTURE_H );
        OnStage( word, length, by, 0, x0, x1 );
    } else if ( rise < 0 && y0 < -rise && y0 >= -2 ) {
        draw.clipY1 = top + Between( ( y0 < 0 ? y0 : 0 ) - rise - 1, -1, clipY1 - top );
        OnStage( word, length, by, 0, x0, x1 );
    }
    draw.clipY0 = clipY0;
    draw.clipY1 = clipY1;
}

// A black cover that comes in from the left edge while the map scrolls, up to column COVER_MOST. Here it comes from this picture's edge and
// has to be at the same column in the end, so it is a little faster. It is drawn once, with the game's own primitives.
#define COVER_MOST      160

static const unsigned long *Cover( const unsigned long *word )
{
    static unsigned long    wider[3];
    STATE_OUT( "used at once", wider );
    int                     w = word[2] & 0x3FF, left = scene.left + scene.shift;

    if ( w == 0 || left >= 0 ) {
        return word;
    }
    if ( w < COVER_MOST ) {
        w = left + w * ( COVER_MOST - left ) / COVER_MOST;
    }
    wider[0] = word[0];
    wider[1] = Place( left, Signed11( word[1] >> 16 ) + draw.ofsY );
    wider[2] = ( word[2] & 0xFFFF0000 ) | ( w - left );
    return wider;
}

static void DrawSides( void )
{
    int i, at;

    for ( i = 0; i < sideCount; i++ ) {
        const side_t    *s = &sides[i];
        drawState_t     usual = draw;
        int             left = s->left, right = s->right;

        if ( scene.isWindow ) {
            left = left > scene.windowLeft ? left : scene.windowLeft;
            right = right < scene.windowRight ? right : scene.windowRight;
        }
        for ( at = 0; at < s->words; at += 1 + 2 * ( s->packets[at] & WORDS ) ) {
            const unsigned long *word = &s->packets[at + 1];
            int                 length = s->packets[at] & WORDS;

            switch ( *word >> 24 ) {
            case 0xE1:
                draw.mode = *word;
                break;
            case 0xE2:
                draw.window = *word;
                break;
            case 0xE6:
                draw.mask = *word;
                break;
            default:
                if ( *word >> 24 >= 0x20 && *word >> 24 < 0x80 && !( s->packets[at] & COVER ) ) {
                    Corner_Give( word, length, (const unsigned *)( word + length ) );
                    InField( word, length, STAGE_X + s->by - scene.shift, STAGE_X + left,
                             STAGE_X + right - 1, s->packets[at] & ~WORDS );
                }
                break;
            }
        }
        draw = usual;
    }
    Corner_Give( NULL, 0, NULL );
}

// A primitive that lies on the screen over the zoomed field, by dots to the side and down, from column x0 to x1 - 1 of the console's.
void Wide_OnScreen( const unsigned long *word, int length, int kind, int by, int down, int x0, int x1 )
{
    drawState_t before = draw;

    draw.ofsX = draw.ofsY = 0;
    draw.ofsY = Top();
    draw.clipY0 = Top() + STRIP;
    draw.clipY1 = Top() + PICTURE_H - 1 - STRIP;
    WithStrips( 1, 0 );
    x0 = x0 > scene.left ? x0 : scene.left;
    x1 = x1 < scene.right ? x1 : scene.right;
    if ( kind & COVER ) {
        if ( by != 0 ) {
            return;                                 // it is not at the sides as well
        }
        word = Cover( word );
        x0 = scene.left;
    }
    if ( down != 0 ) {
        OnStage( word, length, STAGE_X + by, -down, STAGE_X + x0, STAGE_X + x1 - 1 );
    } else {
        InField( word, length, STAGE_X + by, STAGE_X + x0, STAGE_X + x1 - 1, kind );
    }
    before.mode = draw.mode;
    draw = before;
}

// One of the ground, "by" times as large, right on the stage. left, top: what lies at the picture's upper left corner.
void Wide_OnGround( const unsigned long *word, int length, double by, double left, double top )
{
    drawState_t before = draw;
    int         first = Top() + Stage_Down( IsSecond() );

    draw.part = DRAW_STAGE;
    draw.ofsX = draw.stageX = STAGE_X;
    draw.ofsY = draw.stageY = first;
    draw.stageRise = 0;
    draw.clipX0 = STAGE_X + scene.left;
    draw.clipX1 = STAGE_X + scene.right - 1;
    draw.clipY0 = first + ( tallBy ? 0 : STRIP );
    draw.clipY1 = first + PICTURE_H - 1 - ( tallBy ? 0 : STRIP );
    drawScale.by = by;
    drawScale.x = STAGE_X - wideBy - left * by;
    drawScale.y = first - top * by;
    Raster_Draw( word, length );
    drawScale.by = 0;
    before.mode = draw.mode;
    draw = before;
}

// One of the game's primitives.
void Wide_Draw( const unsigned long *word, int length )
{
    drawState_t before;
    int         by = STAGE_X, rise = 0, isFree = 0, moved, down, x0, x1, whole;

    if ( draw.clipX1 >= PICTURE_W || draw.clipY1 >= PICTURES_H || draw.clipY1 - draw.clipY0 >= PICTURE_H ) {
        Raster_Draw( word, length );                // a texture is made, or it is a picture of 640 x 480
        if ( draw.clipX0 < PICTURE_W && draw.clipY0 < PICTURES_H ) {
            Stage_Stale();
        }
        return;
    }
    before = draw;
    if ( !Strips_Has( word ) ) {
        draw.part = DRAW_CONSOLE;
        Raster_Draw( word, length );
        before.mode = draw.mode;
        draw = before;
    }
    if ( !onScreen && Zoomed_IsThere() ) {
        return;
    }
    if ( lowerTakes && onScreen && Lower_IsBattles( word ) ) {
        return;                                     // it is on the second screen alone
    }
    if ( scene.kind == WIDE_FIELD && !onScreen ) {
        by -= scene.shift;
        rise = scene.rise;
    } else if ( onScreen && Zoomed_Follows( word, &moved, &down ) ) {
        by += moved;
        rise = -down;
    } else if ( onScreen && Zoomed_IsThere() && ( rise = Windows_Lift( word ) ) != 0 ) {
        if ( draw.clipY0 - Top() >= rise ) {        // the inside of the box
            draw.clipY0 -= rise;
            draw.clipY1 -= rise;
        }
    } else if ( onScreen && wideBy ) {
        by += Windows_Shift( word, scene.left, scene.right, &isFree );
    }
    whole = IsWholeWidth();
    WithStrips( scene.kind == WIDE_FIELD && !onScreen, rise );
    if ( !sidesDrawn ) {
        sidesDrawn = 1;
        DrawSides();
    }
    if ( scene.kind == WIDE_WIPE && wideBy ) {
        // the tiles take the picture of the field from the video memory. Drawn once more one picture further to each side, they
        // take what lies there on the stage
        OnStage( word, length, by - PICTURE_W, 0, STAGE_X + scene.left, STAGE_X - 1 );
        OnStage( word, length, by + PICTURE_W, 0, STAGE_X + PICTURE_W, STAGE_X + scene.right - 1 );
    }
    if ( scene.kind == WIDE_WIPE && tallBy ) {      // the tiles begin at row 8. The row above them is made of the last one
        OnStage( word, length, by, PICTURE_H, STAGE_X, STAGE_X + PICTURE_W - 1 );
        OnStage( word, length, by - PICTURE_W, PICTURE_H, STAGE_X + scene.left, STAGE_X - 1 );
        OnStage( word, length, by + PICTURE_W, PICTURE_H, STAGE_X + PICTURE_W, STAGE_X + scene.right - 1 );
    }
    x0 = by + draw.clipX0;
    x1 = by + draw.clipX1;
    if ( scene.kind == WIDE_FIELD && !onScreen && scene.isWindow ) {
        x0 = by > STAGE_X + scene.windowLeft ? by : STAGE_X + scene.windowLeft;
        x1 = by + PICTURE_W < STAGE_X + scene.windowRight ? by + PICTURE_W - 1 : STAGE_X + scene.windowRight - 1;
    }
    if ( whole && ( onScreen || scene.kind == WIDE_BATTLE ) ) {
        const unsigned long *wider = Stretch( word, length );

        if ( wider != word || !onScreen || isFree ) {
            x0 = STAGE_X + scene.left;
            x1 = STAGE_X + scene.right - 1;
            word = wider;
        }
    }
    x0 = x0 < STAGE_X + scene.left ? STAGE_X + scene.left : x0;
    x1 = x1 >= STAGE_X + scene.right ? STAGE_X + scene.right - 1 : x1;
    if ( scene.kind == WIDE_FIELD && !onScreen ) {
        int kind = Wide_KindOf( word );

        if ( kind & COVER ) {
            word = Cover( word );
            x0 = STAGE_X + scene.left;
        }
        InField( word, length, by, x0, x1, kind );
    } else {
        OnStage( word, length, by, rise, x0, x1 );
    }
    before.mode = draw.mode;
    draw = before;
}

/* ===== Save states (state.h) ===== */

// Another game is taken up: what the next picture shows beside the console's is unknown until the game puts one together.
void Wide_TakenUp( void )
{
    scene = usual;
    screenFrom = screenTo = 0;
    onScreen = sidesDrawn = sideCount = 0;
    Zoomed_Forget();
    Zoom_Reset( 0 );
    Strips_Forget();
    Windows_EndFrame();
}

STATE_PART( 1, wipeRunning, wipeQuick );
STATE_OUT( "of one picture (Wide_TakenUp)", scene, screenFrom, screenTo, onScreen, sidesDrawn, sides, sideCount );
