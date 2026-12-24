// wide.c -- a picture that is wider than the console's: what is drawn beside the original 320 dots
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
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "raster.h"
#include "wide.h"
#include "state.h"

#define PICTURE_W       320
#define PICTURE_H       240

typedef struct {
    int     kind;                               // wideScene_t
    int     left, right, shift;
} scene_t;

static scene_t  scene = { WIDE_NOT, 0, PICTURE_W, 0 };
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

void Wide_SetScene( int kind, int left, int right, int shift )
{
    scene.kind = kind;
    scene.left = left < -wideBy ? -wideBy : left;
    scene.right = right > PICTURE_W + wideBy ? PICTURE_W + wideBy : right;
    scene.shift = shift;
}

void Wide_SetScreenList( const void *table, int entries )
{
    screenFrom = (unsigned)table;
    screenTo = screenFrom + entries * sizeof( unsigned long );
}

// The first row of the picture that is drawn. The game's second one may begin a few rows above it.
static int Top( void )
{
    return ( draw.clipY0 + draw.clipY1 ) / 2 >= PICTURE_H ? PICTURE_H : 0;
}

void Wide_BeginFrame( void )
{
    onScreen = 1;
    sidesDrawn = 0;
    if ( wipeRunning ) {
        wipeRunning = 0;
        Wide_SetScene( WIDE_WIPE, -PICTURE_W, 2 * PICTURE_W, 0 );
    } else {
        wipeQuick = quickWipe;
    }
    if ( wideBy ) {
        Stage_SetRange( Top(), scene.left, scene.right, scene.shift );
        Stage_Settle();
    }
}

void Wide_EndFrame( void )
{
    Wide_SetScene( WIDE_NOT, 0, PICTURE_W, 0 );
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

// by: the stage's column for the console's column 0. Nothing goes beyond the stage's columns x0 to x1.
static void OnStage( const unsigned long *word, int length, int by, int x0, int x1 )
{
    drawState_t usual = draw;

    draw.part = DRAW_STAGE;
    draw.stageX = by;
    draw.stageY = VRAM_H;
    draw.ofsX += by;
    draw.ofsY += VRAM_H;
    draw.clipX0 = x0;
    draw.clipX1 = x1;
    draw.clipY0 += VRAM_H;
    draw.clipY1 += VRAM_H;
    if ( x0 <= x1 ) {
        Raster_Draw( word, length );
    }
    draw = usual;
}

static int IsWholeWidth( void )
{
    return draw.clipX0 == 0 && draw.clipX1 == PICTURE_W - 1;
}

static int Signed11( unsigned long n )
{
    return (int)( n << 21 ) >> 21;
}

static unsigned long WithX( unsigned long place, int x )
{
    return ( place & 0xFFFF0000 ) | ( ( x - draw.ofsX ) & 0xFFFF );
}

// A plain rectangle over the whole width, or more, as one over the width of the wider picture. Others are given back as they are.
static const unsigned long *Stretch( const unsigned long *word, int length )
{
    static unsigned long    wider[12];
    STATE_OUT( "used at once", wider );
    int                     code = *word >> 24 & 0xFC, step = code == 0x38 ? 2 : 1, i, x;

    if ( code == 0x60 ) {
        x = Signed11( word[1] ) + draw.ofsX;
        if ( x > 0 || x + (int)( word[2] & 0x3FF ) < PICTURE_W ) {
            return word;
        }
        memcpy( wider, word, length * sizeof( *word ) );
        wider[1] = WithX( word[1], scene.left );
        wider[2] = ( word[2] & 0xFFFF0000 ) | ( scene.right - scene.left );
        return wider;
    }
    if ( code != 0x28 && code != 0x38 ) {
        return word;
    }
    if ( word[1] >> 16 != word[1 + step] >> 16 || word[1 + 2 * step] >> 16 != word[1 + 3 * step] >> 16 ) {
        return word;
    }
    memcpy( wider, word, length * sizeof( *word ) );
    for ( i = 0; i < 4; i++ ) {
        int right = i % 2;

        x = Signed11( word[1 + i * step] ) + draw.ofsX;
        if ( Signed11( word[1] ) > Signed11( word[1 + step] ) ) {
            right = !right;
        }
        if ( right ? x < PICTURE_W : x > 0 ) {
            return word;
        }
        wider[1 + i * step] = WithX( word[1 + i * step], right ? scene.right : scene.left );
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
                    OnStage( word, s->packets[at], STAGE_X + s->by - scene.shift, STAGE_X + s->left, STAGE_X + s->right - 1 );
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
    int         by = STAGE_X, x0, x1;

    // The game's second picture begins at row 232 for what comes after Fld_AddQuadLists' areas, so its rows do not say which it is.
    if ( draw.clipX1 >= PICTURE_W || draw.clipY1 >= STAGE_H || draw.clipY1 - draw.clipY0 >= PICTURE_H ) {
        Raster_Draw( word, length );                // a texture is made, or it is a picture of 640 x 480
        if ( draw.clipX0 < PICTURE_W && draw.clipY0 < STAGE_H ) {
            Stage_Stale();
        }
        return;
    }
    before = draw;
    draw.part = DRAW_CONSOLE;
    Raster_Draw( word, length );
    before.mode = draw.mode;
    draw = before;

    if ( !sidesDrawn ) {
        sidesDrawn = 1;
        DrawSides();
    }
    if ( scene.kind == WIDE_FIELD && !onScreen ) {
        by -= scene.shift;
    }
    if ( scene.kind == WIDE_WIPE ) {
        // the tiles take the picture of the field from the video memory. Drawn once more one picture further to each side, they
        // take what lies there on the stage
        OnStage( word, length, by - PICTURE_W, STAGE_X + scene.left, STAGE_X - 1 );
        OnStage( word, length, by + PICTURE_W, STAGE_X + PICTURE_W, STAGE_X + scene.right - 1 );
    }
    x0 = by + draw.clipX0;
    x1 = by + draw.clipX1;
    if ( scene.kind != WIDE_NOT && IsWholeWidth() ) {
        if ( scene.kind == WIDE_BATTLE || onScreen ) {
            const unsigned long *wider = Stretch( word, length );

            if ( wider != word || !onScreen ) {
                x0 = STAGE_X + scene.left;
                x1 = STAGE_X + scene.right - 1;
                word = wider;
            }
        }
    }
    OnStage( word, length, by, x0 < STAGE_X + scene.left ? STAGE_X + scene.left : x0,
             x1 >= STAGE_X + scene.right ? STAGE_X + scene.right - 1 : x1 );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, scene, onScreen, sidesDrawn, wipeRunning, wipeQuick );
STATE_CONSOLE( 1, screenFrom, screenTo );
STATE_OUT( "the next picture makes them again", sides, sideCount );
