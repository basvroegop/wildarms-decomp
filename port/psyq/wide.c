// wide.c -- a picture that shows more than the console's: what is drawn beside its 320 dots, and in the rows it leaves black
//
// The game knows nothing of it. Its list is drawn into the console's video memory as ever, and every primitive of it once more
// on the stage (port/sys/stage.c), where the drawing area may reach further to the sides. What that gives depends on what
// the game draws:
// - In a battle the models, the ground and the sky go on beyond the edge of the picture: the area is simply wider.
// - On the field the game draws no more tiles and figures than the picture holds. port/game/sides.c lets it draw what lies
//   beside its picture in lists of their own (Wide_AddSide), and here they are put in their place.
// - What lies on the screen (windows, letters) stays in the middle, where it is on the console. A plain rectangle over the
//   whole width of the picture, like a fade, a flash or the bar behind a message, goes over the whole width of this one too.
// - The wipe before a battle takes the picture of the field apart, in tiles, and the sides in the same way.
// - Everything else stays in the middle with black beside it.
//
// Above and below, the game keeps the first and the last 8 of its 240 rows black: what it draws there is cut off. With the
// option "Black strips" it is not (WithStrips). The models of a battle, figures and effects go on there by themselves; rows of
// tiles for the field come from port/game/strips.c.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "raster.h"
#include "wide.h"

#define PICTURE_W       320
#define PICTURE_H       240

typedef struct {
    int     kind;                               // wideScene_t
    int     left, right, shift, rise;
} scene_t;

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
    unsigned long   *packets;                   // each command with its number of words before it
} side_t;

static side_t   sides[SIDES];
static int      sideCount;

static void Take( const unsigned long *word, int length )
{
    side_t *s = &sides[sideCount];

    if ( s->words + 1 + length > s->room ) {
        s->room = s->room ? s->room * 2 : 65536;
        s->packets = realloc( s->packets, s->room * sizeof( *s->packets ) );
        if ( !s->packets ) {
            Port_Stop( "no memory for a wider picture" );
        }
    }
    s->packets[s->words++] = length;
    memcpy( &s->packets[s->words], word, length * sizeof( *word ) );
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
        const stageRange_t range = { scene.left, scene.right, scene.shift, scene.rise };

        Stage_SetRange( IsSecond(), &range );
        Stage_Settle();
    }
}

void Wide_EndFrame( void )
{
    Wide_SetScene( WIDE_NOT, 0, PICTURE_W, 0, 0 );
    Strips_TakeOut();
    sideCount = 0;
}

// The entries of an ordering table say which list the packets after them belong to.
void Wide_Tag( const unsigned long *tag )
{
    if ( *tag >> 24 == 0 ) {
        onScreen = (unsigned)tag >= screenFrom && (unsigned)tag < screenTo;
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
    if ( tallBy && *y0 <= top + STRIP && *y1 >= top + PICTURE_H - STRIP ) {
        *y0 = *y0 < top ? *y0 : top;
        *y1 = *y1 > top + PICTURE_H ? *y1 : top + PICTURE_H;
    }
}

// A plain rectangle over the whole width, or more, as one over the width of the wider picture; one over the game's whole height
// covers the strips as well. Others are given back as they are.
static const unsigned long *Stretch( const unsigned long *word, int length )
{
    static unsigned long    wider[12];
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

static void DrawSides( void )
{
    int i, at;

    for ( i = 0; i < sideCount; i++ ) {
        const side_t    *s = &sides[i];
        drawState_t     usual = draw;

        for ( at = 0; at < s->words; at += 1 + s->packets[at] ) {
            const unsigned long *word = &s->packets[at + 1];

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
                if ( *word >> 24 >= 0x20 && *word >> 24 < 0x80 ) {
                    OnStage( word, s->packets[at], STAGE_X + s->by - scene.shift, scene.rise, STAGE_X + s->left, STAGE_X + s->right - 1 );
                }
                break;
            }
        }
        draw = usual;
    }
}

// One of the game's primitives.
void Wide_Draw( const unsigned long *word, int length )
{
    drawState_t before;
    int         by = STAGE_X, rise = 0, x0, x1, whole;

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
    if ( scene.kind == WIDE_FIELD && !onScreen ) {
        by -= scene.shift;
        rise = scene.rise;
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
    if ( whole && ( onScreen || scene.kind == WIDE_BATTLE ) ) {
        const unsigned long *wider = Stretch( word, length );

        if ( wider != word || !onScreen ) {
            x0 = STAGE_X + scene.left;
            x1 = STAGE_X + scene.right - 1;
            word = wider;
        }
    }
    OnStage( word, length, by, rise, x0 < STAGE_X + scene.left ? STAGE_X + scene.left : x0,
             x1 >= STAGE_X + scene.right ? STAGE_X + scene.right - 1 : x1 );
    before.mode = draw.mode;
    draw = before;
}
