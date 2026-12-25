// laid.c -- shapes that are laid down first and drawn later: by several cores at once, or not at all
//
// raster.c finds out what a primitive is: its corners, its colours, its texture, what of it is seen. That is quick. Its dots are what
// takes time, and more of it with each step of the resolution. So what goes into one of the game's pictures is only laid down here
// while the game's list is walked, in a set for each picture. At the end of the list the sets are drawn in bands of 16 rows, each band by
// whatever thread is free. In every band the shapes come in their order, so all dots are the same as when they were drawn one after another.
//
// That holds as long as nobody notices that they are not drawn yet:
// - Whoever reads dots of a picture (a texture that is taken from it, a copy, the window, a test) has them drawn first: Laid_Read.
// - Whoever changes video memory (a loaded texture, a fill, something drawn into a texture) may change what a shape that waits still has
//   to read: Laid_Change.
//
// In fast forward most pictures are never shown. There the sets wait on, beyond the end of the list, until somebody reads the picture; most
// often that is the window, or nobody. When the game clears the picture for its next one, they are forgotten: Laid_Clear. The dots would be gone
// as well. The game goes on loading textures meanwhile, and a set needs them as they were. So what a load covers is kept, and changed back
// for the moment in which the set is drawn (kept). A set whose textures are pictures themselves is drawn before any change.
#include <string.h>
#include "port.h"
#include "../psyq/laid.h"

#define LAID            4096                    // shapes of a set
#define BAND            16                      // rows
#define BANDS           ( LAID_SETS * ( VRAM_ROWS / BAND + 1 ) )
#ifndef WORTH_IT                                // a test draws all in bands
#define WORTH_IT        40000                   // dots, below which waking others takes longer than doing it. A Deck draws those in 0.2 ms
#endif

typedef struct {
    int     count;
    int     work;                               // about as many dots
    int     mark;                               // so many changes were kept when it was laid down
    int     hasReads;
    box_t   box;                                // of all its shapes,
    box_t   dots;                               // and without tiles: what it changes of the console's dots
    box_t   reads;                              // of the textures that are pictures
} set_t;

static set_t    sets[LAID_SETS];
static laid_t   laid[LAID_SETS][LAID];
static struct {
    short   from, to;
}               rows[LAID_SETS][LAID];          // of each shape, for a quick look

/* ===== What was changed since ===== */

#define KEPT            256
#define KEPT_DOTS       ( 256 * 1024 )

static struct {
    int     x, y, w, h;
    int     at;                                 // in keptDots
} kept[KEPT];
static unsigned short   keptDots[KEPT_DOTS];
static int              keptCount, keptSize;

// The dots of video memory and those that were kept of the same place.
static void Exchange( int number )
{
    unsigned short  *from = &keptDots[kept[number].at];
    int             x, y;

    for ( y = kept[number].y; y < kept[number].y + kept[number].h; y++ ) {
        unsigned short *dot = &vram[y][kept[number].x];

        for ( x = 0; x < kept[number].w; x++ ) {
            unsigned short now = dot[x];

            dot[x] = *from;
            *from++ = now;
        }
    }
}

static int Keep( const box_t *box )
{
    int w = box->x1 - box->x0 + 1, h = box->y1 - box->y0 + 1, y;

    if ( keptCount == KEPT || keptSize + w * h > KEPT_DOTS ) {
        return 0;
    }
    kept[keptCount].x = box->x0;
    kept[keptCount].y = box->y0;
    kept[keptCount].w = w;
    kept[keptCount].h = h;
    kept[keptCount++].at = keptSize;
    for ( y = box->y0; y <= box->y1; y++, keptSize += w ) {
        memcpy( &keptDots[keptSize], &vram[y][box->x0], w * sizeof( *keptDots ) );
    }
    return 1;
}

/* ===== Drawing them ===== */

typedef struct {
    int     set, from, to;                      // rows, the last one included
} band_t;

static void PaintBand( const void *on, int who, int number, int end )
{
    const band_t    *b = (const band_t *)on + number;
    int             i;

    for ( ; number < end; number++, b++ ) {
        for ( i = 0; i < sets[b->set].count; i++ ) {
            if ( rows[b->set][i].from <= b->to && rows[b->set][i].to >= b->from ) {
                Raster_Paint( &laid[b->set][i], b->from, b->to, who );
            }
        }
    }
}

// which: a bit for each set
static void Paint( unsigned which )
{
    static band_t   bands[BANDS];
    int             count = 0, work = 0, i, y;

    for ( i = LAID_SETS - 1; i >= 0; i-- ) {            // the stage first, it has more to do
        if ( which >> i & 1 && sets[i].count ) {
            work += sets[i].work;
            for ( y = sets[i].box.y0; y <= sets[i].box.y1; y = bands[count++].to + 1 ) {
                bands[count].set = i;
                bands[count].from = y;
                bands[count].to = Min( y | ( BAND - 1 ), sets[i].box.y1 );
            }
        }
    }
    if ( work >= WORTH_IT && Rows_Threads() > 1 ) {
        Rows_Do( PaintBand, bands, count, 1 );
    } else {
        for ( i = 0; i < LAID_SETS; i++ ) {
            for ( y = 0; which >> i & 1 && y < sets[i].count; y++ ) {
                Raster_Paint( &laid[i][y], 0, VRAM_ALL - 1, 0 );
            }
        }
    }
    for ( i = 0; i < LAID_SETS; i++ ) {
        if ( which >> i & 1 ) {
            sets[i].count = 0;
        }
    }
}

static void Settle( unsigned which );

// A picture on the stage may take over the zoomed one (port/psyq/zoomed.c), so that has to be there first.
static void SettleZoomed( unsigned which )
{
    unsigned zoomed = 0;
    int      i;

    for ( i = 0; i < 2; i++ ) {
        zoomed |= (unsigned)( which >> ( LAID_STAGE + i ) & 1 && sets[LAID_ZOOMED + i].count ) << ( LAID_ZOOMED + i );
    }
    if ( zoomed && zoomed != which ) {
        Settle( zoomed );
    }
}

// Every set with the textures of its time.
static void Settle( unsigned which )
{
    int i, j, left = 0;

    SettleZoomed( which );
    for ( i = 0; i < LAID_SETS; i++ ) {
        if ( which >> i & 1 && sets[i].count ) {
            unsigned    alike = 0;
            int         mark = sets[i].mark;

            for ( j = i; j < LAID_SETS; j++ ) {
                alike |= ( which >> j & 1 && sets[j].mark == mark ) << j;
            }
            for ( j = keptCount - 1; j >= mark; j-- ) {
                Exchange( j );
            }
            Paint( alike );
            for ( j = mark; j < keptCount; j++ ) {
                Exchange( j );
            }
        }
    }
    for ( i = 0; i < LAID_SETS; i++ ) {
        left |= sets[i].count;
    }
    if ( !left ) {
        keptCount = keptSize = 0;
    }
}

void Laid_Settle( void )
{
    Settle( ~0u );
}

// The end of a list.
void Laid_EndList( void )
{
    if ( Clock_Speed() == 1 || keptVram ) {
        Laid_Settle();
    }
}

/* ===== Laying down ===== */

static const box_t nothing = { VRAM_W, VRAM_ROWS, -1, -1 };

laid_t *Laid_Add( int set, kind_t kind, const box_t *box )
{
    set_t   *s = &sets[set];
    int     i;

    if ( s->count == LAID || ( s->count && s->mark != keptCount ) ) {
        Settle( 1 << set );                                 // the textures are others by now
    }
    for ( i = 0; i < LAID_SETS; i++ ) {
        if ( sets[i].count && ( ( sets[i].hasReads && IsTouching( &sets[i].reads, box ) )
                                || ( i == ( set ^ 1 ) && IsTouching( &sets[i].box, box ) ) ) ) {
            Settle( 1 << i );                               // it still has to read there, or shares a strip with this one
        }
    }
    if ( s->count == 0 ) {
        s->box = *box;
        s->dots = nothing;
        s->mark = keptCount;
        s->work = s->hasReads = 0;
    }
    WidenBox( &s->box, box );
    if ( kind != TILES ) {
        WidenBox( &s->dots, box );
    }
    s->work += ( box->x1 - box->x0 + 1 ) * ( box->y1 - box->y0 + 1 ) / 2 * ( set < LAID_ZOOMED ? 1 + fineBy * fineBy / 2 : 1 );
    rows[set][s->count].from = box->y0;
    rows[set][s->count].to = box->y1;
    laid[set][s->count].kind = kind;
    laid[set][s->count].box = *box;
    return &laid[set][s->count++];
}

void Laid_Reads( int set, const box_t *box )
{
    set_t *s = &sets[set];

    if ( s->hasReads ) {
        WidenBox( &s->reads, box );
    } else {
        s->hasReads = 1;
        s->reads = *box;
    }
}

/* ===== What others do with video memory ===== */

void Laid_Read( int x0, int y0, int x1, int y1 )
{
    const box_t box = { x0, y0, x1, y1 };
    unsigned    which = 0;
    int         i;

    for ( i = 0; i < LAID_SETS; i++ ) {
        which |= (unsigned)( sets[i].count && IsTouching( &sets[i].box, &box ) ) << i;
    }
    if ( which ) {
        Settle( which );
    }
}

void Laid_Change( int x0, int y0, int x1, int y1 )
{
    const box_t box = { x0, y0, x1, y1 };
    unsigned    which = 0, others = 0;
    int         i;

    for ( i = 0; i < LAID_SETS; i++ ) {
        if ( sets[i].count ) {
            if ( Clock_Speed() == 1 || sets[i].hasReads || IsTouching( &sets[i].box, &box ) ) {
                which |= 1 << i;
            } else {
                others = 1;
            }
        }
    }
    if ( which ) {
        Settle( which );
    }
    // the game's pictures are no textures of the sets that are left
    if ( others && !( x1 < PICTURES_W && y1 < SECOND_TOP * 2 )
         && ( x0 < 0 || y0 < 0 || x1 >= VRAM_W || y1 >= VRAM_ROWS || !Keep( &box ) ) ) {
        Laid_Settle();
    }
}

static void Forget( int set )
{
    set_t   *s = &sets[set];
    int     i;

    for ( i = s->count - 1; i >= 0; i-- ) {
        const laid_t *l = &laid[set][i];

        if ( l->kind == TILES ) {
            Fine_TakeBack( l->box.x0, l->box.y0, l->box.x1, l->box.y1, l->count );
        }
    }
    s->count = 0;
}

void Laid_Clear( int x0, int y0, int x1, int y1 )
{
    int i, from, to;

    for ( i = 0; i < LAID_MIDDLE; i++ ) {
        const box_t *box = &sets[i].dots;

        if ( !sets[i].count ) {
            continue;
        }
        if ( i < LAID_STAGE ? box->x0 >= x0 && box->y0 >= y0 && box->x1 <= x1 && box->y1 <= y1
             : Stage_IsCleared( i - LAID_STAGE, x0, y0, x1, y1, &from, &to ) && box->y0 >= from && box->y1 <= to ) {
            Forget( i );
            if ( i >= LAID_STAGE ) {
                Forget( LAID_ZOOMED + i - LAID_STAGE );
            }
        }
    }
}

// Another game is taken up: none of them is part of it.
void Laid_Forget( void )
{
    int i;

    for ( i = 0; i < LAID_SETS; i++ ) {
        Forget( i );
    }
    keptCount = keptSize = 0;
}
