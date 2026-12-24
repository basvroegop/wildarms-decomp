// backdrops.c -- a wider picture: the effects of the maps' own programs, beside the game's 320 dots (sides.c)
//
// Many maps have effects of their own that lie on the screen and not on the ground: clouds, water, a light round the leader. They
// are as wide as the console's picture, and the camera that stands SIDE_BY dots aside for a strip sees the same as ever. So a strip
// repeats what is 256 dots further to the middle. That is right for all that repeats every 256 dots, or 128, or 64, and for what
// is alike from left to right. For the others this file moves the primitives of such a strip once the map's program has
// made them, so that they go on where the console's picture ends. sides.c puts them back.
//
// The primitives are the program's own (src/cdstgNNN), at an address that is in config/symbols.cdstgNNN.txt.
// Maps that have only rooms as wide as the console's picture have no strips, and are not in the table.
#include "common.h"
#include "main/main.h"
#include "sides.h"

extern int Module_MapAt( unsigned entry );      // port/sys/modules.c

typedef enum {
    PERIOD,         // repeats every so many dots, more than 256
    MIRROR,         // does not repeat: turned over at its edge, so that it goes on from there without a seam
    SCATTER,        // single pictures that come back after so many dots: each one stays whole
    EDGE,           // what the picture has at its edge goes on
    FRAME,          // the same for a frame in three sprites: a wide one in the middle, a pattern of 16 dots on the left and right
    WAVE,           // strips of 448 dots whose texture has 128
    ROW             // a row whose texture follows the ground's scroll: half a period off
} kind_t;

typedef struct {
    s32     map;
    kind_t  kind;
    char    *prims;                     // for the first of the two pictures, those for the second follow
    s32     size, count;                // of one, and how many for a picture
    s32     period;
} backdrop_t;

static const backdrop_t backdrops[] = {
    { 3,   SCATTER, (char *)0x8015D040, sizeof( POLY_FT4 ), 15, 448 },      // Map_StepSpriteField
    { 20,  SCATTER, (char *)0x8015D388, sizeof( POLY_FT4 ), 15, 448 },
    { 35,  WAVE,    (char *)0x8015BF58, sizeof( POLY_FT4 ), 120 },          // Map_StepWaveStrips
    { 36,  WAVE,    (char *)0x8015DA50, sizeof( POLY_FT4 ), 120 },
    { 47,  WAVE,    (char *)0x8015AB18, sizeof( POLY_FT4 ), 120 },
    { 49,  WAVE,    (char *)0x8015C178, sizeof( POLY_FT4 ), 120 },
    { 59,  WAVE,    (char *)0x80155900, sizeof( POLY_FT4 ), 120 },
    { 118, WAVE,    (char *)0x80158058, sizeof( POLY_FT4 ), 120 },
    { 37,  SCATTER, (char *)0x8015F150, sizeof( POLY_G4 ), 6, 344 },        // Map_StepLightBeams
    { 119, SCATTER, (char *)0x8015C920, sizeof( POLY_G4 ), 6, 344 },
    { 38,  MIRROR,  (char *)0x80159DF0, sizeof( POLY_FT4 ), 4, 320 },       // Map_StepHorizon: the sky and the clouds
    { 38,  ROW,     (char *)0x8015A058, sizeof( POLY_FT4 ), 5 },            // and what moves under them
    { 40,  EDGE,    (char *)0x8015F1F0, sizeof( POLY_G4 ), 1 },             // Map_StepColourBackdrop
    { 49,  EDGE,    (char *)0x8015F3B0, sizeof( POLY_G4 ), 1 },
    { 58,  EDGE,    (char *)0x80159B50, sizeof( POLY_G4 ), 1 },
    { 65,  EDGE,    (char *)0x8015AC38, sizeof( POLY_G4 ), 1 },
    { 41,  PERIOD,  (char *)0x8015A240, sizeof( SPRT ), 4, 320 },           // Map_StepTiledBackdrop
    { 87,  PERIOD,  (char *)0x80157760, sizeof( SPRT ), 4, 320 },
    { 45,  EDGE,    (char *)0x80157688, sizeof( POLY_FT4 ), 1 },            // Map_StepScreenTexture
    { 45,  FRAME,   (char *)0x801576D8, sizeof( SPRT ), 1 },                // Map_StepScreenFrame
    { 50,  FRAME,   (char *)0x8015C2F0, sizeof( SPRT ), 1 },
    { 46,  SCATTER, (char *)0x8015A650, sizeof( SPRT ), 4, 464 },           // Map_StepFloatScreen
    { 62,  SCATTER, (char *)0x80159960, sizeof( SPRT ), 4, 464 },           // Map_StepFloatLayers: behind the map
    { 62,  SCATTER, (char *)0x80159A00, sizeof( SPRT ), 4, 464 },           // and before it
    { 51,  PERIOD,  (char *)0x8015C980, sizeof( POLY_FT4 ), 2, 320 },       // Map_StepStillBackdrop: the lower part
    { 53,  PERIOD,  (char *)0x8015AE20, sizeof( POLY_FT4 ), 6, 320 },       // Map_StepMirrorScroll
    { 66,  EDGE,    (char *)0x8015AEA0, sizeof( POLY_G3 ), 2 }              // Map_StepCornerShade
};

/* ===== The corners of a primitive ===== */

// In all of these each corner's x comes 8 bytes after the one before it.
#define X( prim, i )        ( ( (s16 *)( prim ) )[4 + ( i ) * 4] )

static s32 Corners( const backdrop_t *b )
{
    return b->size == sizeof( SPRT ) ? 1 : b->size == sizeof( POLY_G3 ) ? 3 : 4;
}

static void Extent( const backdrop_t *b, char *prim, s32 *least, s32 *most )
{
    s32 i;

    for ( i = 0; i < Corners( b ); i++ ) {
        s32 x = X( prim, i );

        *least = x < *least ? x : *least;
        x += Corners( b ) == 1 ? ( (SPRT *)prim )->w : 0;
        *most = x > *most ? x : *most;
    }
}

static void Move( const backdrop_t *b, char *prim, s32 dx )
{
    s32 i;

    for ( i = 0; i < Corners( b ); i++ ) {
        X( prim, i ) += dx;
    }
}

/* ===== What goes on beyond the edge ===== */

// side: 1 on the right, -1 on the left. The console's picture lies from edge - 320 to edge there, or from edge to edge + 320.
// spare: the primitives for the other picture. sides.c puts these back as well.
static void GoOn( const backdrop_t *b, char *prims, char *spare, s32 side )
{
    s32         least = 0x7FFF, most = -0x8000, i, dx, edge;
    POLY_G4     *g4 = (POLY_G4 *)prims;
    POLY_G3     *g3 = (POLY_G3 *)prims;
    POLY_FT4    *ft4 = (POLY_FT4 *)prims, *turned = (POLY_FT4 *)spare;
    SPRT        *sprt = (SPRT *)prims;

    for ( i = 0; i < b->count; i++ ) {
        Extent( b, prims + i * b->size, &least, &most );
    }
    switch ( b->kind ) {
    case PERIOD:                        // those that follow the view are larger when it is nearer
        dx = side * ( most - least ) * ( b->period - SIDE_BY ) / b->period;
        for ( i = 0; i < b->count; i++ ) {
            Move( b, prims + i * b->size, dx );
        }
        break;
    case MIRROR:                        // twice: turned over, and where the console has it, as a nearer view goes on there
        dx = side * ( most - least ) * SIDE_BY / b->period;
        edge = side > 0 ? most - 3 : least;             // the last columns of the texture are not seen on the console
        for ( i = 0; i < b->count; i++, ft4++, turned++ ) {
            *turned = *ft4;
            turned->x0 = 2 * edge - dx - ft4->x0;
            turned->x1 = 2 * edge - dx - ft4->x1;
            turned->x2 = 2 * edge - dx - ft4->x2;
            turned->x3 = 2 * edge - dx - ft4->x3;
            Move( b, (char *)ft4, -dx );
            addPrim( ft4, turned );
        }
        break;
    case SCATTER:
        for ( i = 0; i < b->count; i++ ) {
            least = 0x7FFF;
            most = -0x8000;
            Extent( b, prims + i * b->size, &least, &most );
            edge = Sides_Edge( side );
            // where the console has it, if it reaches over the edge there, or else one period further
            dx = -side * SIDE_BY;
            if ( side > 0 ? most + dx <= edge : least + dx >= edge ) {
                dx += side * b->period;
            }
            Move( b, prims + i * b->size, dx );
        }
        break;
    case EDGE:
        if ( side > 0 ) {
            least = most - SIDE_BY;
        } else {
            most = least + SIDE_BY;
        }
        if ( b->size == sizeof( POLY_FT4 ) ) {
            ft4->x0 = ft4->x2 = least;
            ft4->x1 = ft4->x3 = most;
            if ( side > 0 ) {
                ft4->u0 = ft4->u2 = ft4->u1;
            } else {
                ft4->u1 = ft4->u3 = ft4->u0;
            }
        } else if ( b->size == sizeof( POLY_G4 ) ) {
            g4->x0 = g4->x2 = least;
            g4->x1 = g4->x3 = most;
            if ( side > 0 ) {
                setRGB0( g4, g4->r1, g4->g1, g4->b1 );
                setRGB2( g4, g4->r3, g4->g3, g4->b3 );
            } else {
                setRGB1( g4, g4->r0, g4->g0, g4->b0 );
                setRGB3( g4, g4->r2, g4->g2, g4->b2 );
            }
        } else {                        // two triangles: left and right above and left below, and the other way round
            g3[0].x0 = g3[0].x2 = g3[1].x1 = least;
            g3[0].x1 = g3[1].x0 = g3[1].x2 = most;
            if ( side > 0 ) {
                setRGB0( &g3[0], g3[0].r1, g3[0].g1, g3[0].b1 );
                setRGB2( &g3[0], g3[1].r0, g3[1].g0, g3[1].b0 );
                setRGB1( &g3[1], g3[1].r0, g3[1].g0, g3[1].b0 );
            } else {
                setRGB1( &g3[0], g3[0].r0, g3[0].g0, g3[0].b0 );
                setRGB0( &g3[1], g3[0].r2, g3[0].g2, g3[0].b2 );
                setRGB2( &g3[1], g3[0].r0, g3[0].g0, g3[0].b0 );
            }
        }
        break;
    case FRAME:                         // two of each: the wide ones, then the left and the right ones
        sprt[0].w = sprt[2].w = sprt[4].w = 0;
        sprt[side > 0 ? 4 : 2].w = 32 + SIDE_BY;
        sprt[4].x0 -= SIDE_BY;
        break;
    case WAVE:                          // they do not follow the screen. 288 dots further: 82 of the texture's
        for ( i = 0; i < b->count; i++, ft4++ ) {
            Move( b, (char *)ft4, Sides_Edge( side ) - ( side > 0 ? 32 : 288 ) );
            ft4->u0 = ft4->u2 = ( ft4->u0 + 128 + side * 82 ) % 128;
            ft4->u1 = ft4->u3 = ft4->u0 + 127;
        }
        break;
    case ROW:
        for ( i = 0; i < b->count; i++, ft4++ ) {
            dx = ft4->u0 >= 64 ? -64 : 64;
            ft4->u0 = ft4->u2 = ft4->u0 + dx;
            ft4->u1 = ft4->u3 = ft4->u1 + dx;
        }
        break;
    }
}

// After the map's program has run for the strip on that side. On the way to another map gameState.map is that one already.
void Backdrops_GoOn( s32 buf, s32 side )
{
    const backdrop_t    *b;
    s32                 map = fldMap.exec != NULL ? Module_MapAt( fldMap.exec->pc0 ) : -1;

    for ( b = backdrops; b < backdrops + sizeof( backdrops ) / sizeof( backdrops[0] ); b++ ) {
        if ( b->map == map ) {
            GoOn( b, b->prims + buf * b->count * b->size, b->prims + !buf * b->count * b->size, side );
        }
    }
}
