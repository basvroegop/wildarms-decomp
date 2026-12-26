// zoomed.c -- the field from nearer or farther: its picture is made from a list of its own, and put on the stage larger or smaller
//
// port/game/zoom.c has the game draw all that is seen from there, more or less than the console's picture holds. With a zoom of 1/2 that
// is 640 x 480 dots of the ground and more, all in the console's own dots: a list as the console draws it, only larger. It is drawn
// into rows of video memory below the stage by the console's rules (raster.c, DRAW_ZOOMED). Then the stage gets that picture (Zoomed_Paint): each
// dot of it becomes a block of the finer picture's, of the same size everywhere when zoom times resolution is a whole number.
//
// What lies on the screen keeps its size: the light of an evening, rain, clouds before the camera, which a map's program draws. That has
// to go through the same picture, for it blends with what is under it and may have figures before it. So it is drawn larger there by as much as the
// picture becomes smaller. But mostly nothing of the ground comes after it, and then it goes on the stage by itself, as without a zoom.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "raster.h"
#include "laid.h"
#include "wide.h"
#include "zoomed.h"
#include "state.h"

#define PICTURE_W       320
#define PICTURE_H       240
#define PARTS           64
// what stands before each command
#define LENGTH          0xFF                        // in words
#define PART( head )    ( ( head ) >> 8 & 0xFF )
#define KIND( head )    ( ( head ) >> 16 )

static zoomView_t       view;
static zoomPart_t       parts[PARTS];
static int              partCount;
static unsigned long    *words;
static int              wordCount, wordRoom;
static int              isThere;

// how each of the two pictures lies on the stage, for Zoomed_Paint
typedef struct {
    short   columns[STAGE_W * FINE_MOST];           // of the zoomed picture, for each finer dot,
    short   rows[PICTURE_H * FINE_MOST];
    short   coarseColumns[STAGE_W], coarseRows[PICTURE_H];      // and for each of the console's
    int     x0, x1, top;                            // columns of the stage, the last one included; its first row
    int     block;                                  // finer dots that each dot becomes, when that is the same everywhere
} placed_t;

static placed_t         placed[2];

/* ===== The list ===== */

void Zoomed_Begin( const zoomView_t *next )
{
    view = *next;
    partCount = wordCount = 0;
    isThere = 0;
}

int Zoomed_AddPart( const zoomPart_t *part )
{
    if ( partCount == PARTS ) {
        return PARTS - 1;
    }
    parts[partCount] = *part;
    return partCount++;
}

void Zoomed_Add( const unsigned long *word, int length, int part, int kind )
{
    if ( wordCount + 1 + length > wordRoom ) {
        wordRoom = wordRoom ? wordRoom * 2 : 65536;
        words = realloc( words, wordRoom * sizeof( *words ) );
        if ( !words ) {
            Port_Stop( "no memory for a picture from farther away" );
        }
    }
    words[wordCount++] = length | part << 8 | kind << 16;
    memcpy( &words[wordCount], word, length * sizeof( *word ) );
    wordCount += length;
}

void Zoomed_End( void )
{
    isThere = 1;
}

int Zoomed_IsThere( void )
{
    return isThere;
}

void Zoomed_Forget( void )
{
    isThere = 0;
}

void Zoomed_Say( stageRange_t *range )
{
    if ( isThere ) {
        range->zoom = view.by;
        range->zoomLeft = view.left;
        range->zoomTop = view.top;
    }
}

int Zoomed_Follows( const unsigned long *word, int *x, int *y )
{
    if ( !isThere || (const char *)word < (const char *)view.follows || (const char *)word >= (const char *)view.follows + view.followsSize ) {
        return 0;
    }
    *x = view.followsX;
    *y = view.followsY;
    return 1;
}

/* ===== Drawing it ===== */

static int Floor( double n )
{
    return (int)( n + 4096 ) - 4096;
}

static int Between( int n, int least, int most )
{
    return Min( Max( n, least ), most );
}

// The first column and row of the picture in the list's places.
static int Left( void )
{
    return Floor( view.left );
}

static int Top( void )
{
    return Floor( view.top );
}

static void FindPlaces( placed_t *p, int second )
{
    int     w = PICTURE_W + 2 * wideBy, i;
    double  block = view.by * fineBy;

    p->x0 = STAGE_X - wideBy;
    p->x1 = p->x0 + w - 1;
    p->top = VRAM_H + second * STAGE_STEP;
    for ( i = 0; i < w * fineBy; i++ ) {
        p->columns[i] = Between( Floor( view.left + ( i + 0.5 ) / block ) - Left(), 0, VRAM_W - 1 );
    }
    for ( i = 0; i < PICTURE_H * fineBy; i++ ) {
        p->rows[i] = Between( Floor( view.top + ( i + 0.5 ) / block ) - Top(), 0, ZOOMED_ROWS - 1 );
    }
    for ( i = 0; i < w; i++ ) {
        p->coarseColumns[i] = p->columns[i * fineBy + fineBy / 2];
    }
    for ( i = 0; i < PICTURE_H; i++ ) {
        p->coarseRows[i] = p->rows[i * fineBy + fineBy / 2];
    }
    p->block = block == (int)block && view.left == Left() ? (int)block : 0;
}

// Among the dots the picture is made of. A shape of the screen's becomes larger there by "scale".
static void DrawPart( const unsigned long *word, int length, const zoomPart_t *part, int kind, int second )
{
    drawState_t         usual = draw;
    int                 row = ZOOMED_TOP + second * ZOOMED_ROWS;
    double              scale = 1 / view.by, x0 = part->x0, y0 = part->y0, x1 = part->x1, y1 = part->y1;

    if ( part->isOnScreen ) {
        draw.ofsX = 0;
        draw.ofsY = second ? SECOND_TOP : 0;
        word = Wide_Lengthen( word, length, kind );
        drawScale.by = scale;
        drawScale.x = ( part->x + wideBy ) * scale + view.left - Left();
        drawScale.y = part->y * scale + view.top - Top() + row;
        x0 = ( x0 + wideBy ) * scale + view.left;
        x1 = ( x1 + wideBy ) * scale + view.left;
        y0 = y0 * scale + view.top;
        y1 = y1 * scale + view.top;
    }
    draw.part = DRAW_ZOOMED;
    draw.ofsX = draw.stageX = part->x - Left();
    draw.ofsY = draw.stageY = part->y - Top() + row;
    draw.clipX0 = Max( Floor( x0 + 0.5 ), view.x0 ) - Left();
    draw.clipX1 = Min( Floor( x1 + 0.5 ), view.x1 ) - Left() - 1;
    draw.clipY0 = Max( Floor( y0 + 0.5 ), view.y0 ) - Top();
    draw.clipY1 = Min( Floor( y1 + 0.5 ), view.y1 ) - Top() - 1;
    draw.clipX0 = Max( draw.clipX0, 0 );
    draw.clipX1 = Min( draw.clipX1, ZOOMED_WIDEST + 15 );
    draw.clipY0 = Max( draw.clipY0, 0 ) + row;
    draw.clipY1 = Min( draw.clipY1, ZOOMED_ROWS - 1 ) + row;
    if ( draw.clipX0 <= draw.clipX1 && draw.clipY0 <= draw.clipY1 ) {
        Raster_Draw( word, length );
    }
    draw = usual;
    drawScale.by = 0;
}

// All that the picture shows gets the colour of nothing.
static void Clear( int second )
{
    unsigned long   word[3];
    drawState_t     usual = draw;
    const int       w = ( PICTURE_W + 2 * wideBy ) / view.by + 2, h = PICTURE_H / view.by + 2, row = ZOOMED_TOP + second * ZOOMED_ROWS;
    int             done;

    draw.part = DRAW_ZOOMED;
    draw.ofsX = draw.stageX = 0;
    draw.ofsY = draw.stageY = row;
    draw.mask = 0;
    draw.clipX0 = 0;
    draw.clipX1 = Min( w, ZOOMED_WIDEST + 16 ) - 1;
    draw.clipY0 = row;
    draw.clipY1 = row + Min( h, ZOOMED_ROWS ) - 1;
    word[0] = 0x60000000 | ( view.colour & 31 ) << 3 | ( view.colour >> 5 & 31 ) << 11 | ( view.colour >> 10 & 31 ) << 19;
    for ( done = 0; done < w; done += 512 ) {
        word[1] = done;
        word[2] = ZOOMED_ROWS << 16 | 512;
        Raster_Draw( word, 3 );
    }
    draw = usual;
}

// What comes after this place in the list lies on the screen: it needs no zoom.
static int LastOfGround( void )
{
    int at, last = 0;

    for ( at = 0; at < wordCount; at += 1 + ( words[at] & LENGTH ) ) {
        int code = words[at + 1] >> 24;

        if ( code >= 0x20 && code < 0x80 && !parts[PART( words[at] )].isOnScreen ) {
            last = at + 1;
        }
    }
    // a window round the leader lies among the dots of the picture
    return view.x0 > view.left || view.y0 > view.top ? wordCount : last;
}

void Zoomed_Draw( void )
{
    int         second = Stage_Second( draw.clipY0, draw.clipY1 ), at, last = LastOfGround(), isPlaced = view.isDirect;
    drawState_t usual = draw;
    box_t       box;

    draw.window = 0;
    // the last picture that was put there may still wait to be drawn, and has to be before "placed" changes
    Laid_Read( STAGE_X - wideBy, VRAM_H + second * STAGE_STEP, STAGE_X - wideBy, VRAM_H + second * STAGE_STEP );
    if ( !view.isDirect ) {
        FindPlaces( &placed[second], second );
        Clear( second );
    }
    box.x0 = placed[second].x0;
    box.x1 = placed[second].x1;
    box.y0 = placed[second].top + ( tallBy ? 0 : STRIP );
    box.y1 = placed[second].top + PICTURE_H - 1 - ( tallBy ? 0 : STRIP );
    for ( at = 0; at < wordCount; at += 1 + ( words[at] & LENGTH ) ) {
        const unsigned long *word = &words[at + 1];
        const int           length = words[at] & LENGTH, code = *word >> 24;

        if ( at >= last && !isPlaced ) {
            Raster_LayZoomed( second, &box );
            isPlaced = 1;
        }
        if ( code == 0xE1 ) {
            draw.mode = *word;
        } else if ( code == 0xE2 ) {
            draw.window = *word;
        } else if ( code == 0xE6 ) {
            draw.mask = *word;
        } else if ( code < 0x20 || code >= 0x80 ) {
            continue;                                       // the draw area: the list has its own
        } else if ( isPlaced ) {
            const zoomPart_t *part = &parts[PART( words[at] )];

            if ( part->isOnScreen ) {
                Wide_OnScreen( word, length, KIND( words[at] ), part->x, part->y, part->x0, part->x1 );
            } else {
                Wide_OnGround( word, length, view.by, view.left, view.top );
            }
        } else {
            DrawPart( word, length, &parts[PART( words[at] )], KIND( words[at] ), second );
        }
    }
    if ( !isPlaced ) {
        Raster_LayZoomed( second, &box );
    }
    draw = usual;
}

/* ===== On the stage ===== */

static void Widen( unsigned short *to, const unsigned short *from, int count, int by )
{
    int i;

    for ( ; count > 0; count -= by, from++ ) {
        for ( i = 0; i < by; i++ ) {
            *to++ = *from;
        }
    }
}

static void PaintRow( const placed_t *p, unsigned short *to, const unsigned short *from, int count )
{
    int i;

    switch ( p->block ) {                                   // loops of a fixed length
    case 1:
        memcpy( to, from, count * sizeof( *to ) );
        break;
    case 2:
        Widen( to, from, count, 2 );
        break;
    case 3:
        Widen( to, from, count, 3 );
        break;
    case 4:
        Widen( to, from, count, 4 );
        break;
    default:
        for ( i = 0; i < count; i++ ) {
            to[i] = from[p->columns[i]];
        }
        break;
    }
}

void Zoomed_Paint( int second, int row0, int row1 )
{
    const placed_t  *p = &placed[second];
    int             count = p->x1 - p->x0 + 1, y, x, i;

    for ( y = row0; y <= row1; y++ ) {
        const unsigned short *from = vram[ZOOMED_TOP + second * ZOOMED_ROWS + p->coarseRows[y - p->top]];

        for ( x = 0; x < count; x++ ) {
            vram[y][p->x0 + x] = from[p->coarseColumns[x]];
        }
        for ( i = y * fineBy; fineBy > 1 && i < ( y + 1 ) * fineBy; i++ ) {
            unsigned short  *to = &fineDots[i * fineStride + p->x0 * fineBy];
            int             row = p->rows[i - p->top * fineBy];

            if ( i > row0 * fineBy && row == p->rows[i - 1 - p->top * fineBy] ) {
                memcpy( to, to - fineStride, count * fineBy * sizeof( *to ) );
            } else {
                PaintRow( p, to, vram[ZOOMED_TOP + second * ZOOMED_ROWS + row], count * fineBy );
            }
        }
    }
}

/* ===== Save states (state.h) ===== */

STATE_OUT( "of one picture (Wide_TakenUp)", view, parts, partCount, words, wordCount, wordRoom, isThere, placed );
