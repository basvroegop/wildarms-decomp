// backdrops.c -- a wider picture: the effects of the maps' own programs, beside the game's 320 dots (sides.c)
//
// Many maps have effects of their own that lie on the screen and not on the ground: clouds, water, a light round the leader. They
// are as wide as the console's picture, and the camera that stands SIDE_BY dots aside for a strip sees the same as ever. So a strip
// repeats what is 256 dots further to the middle. That is right for all that repeats every 256 dots, or 128, or 64, and for what
// is alike from left to right. For the others this file moves the primitives of such a strip once the map's program has
// made them, so that they go on where the console's picture ends. sides.c puts them back.
// With the field from nearer or farther (zoom.c) the same is done for what is seen beside the console's picture then.
//
// The primitives are the program's own (src/cdstgNNN), at an address that is in config/symbols.cdstgNNN.txt.
// What belongs to a record of the program's as an animation of the game's (birds, clouds over the world, snow, sparks) needs neither: it is
// drawn where it is, also beside the console's picture, and only what fills the whole picture comes back beside it, by a table of its own.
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
    { 0,   ROW,     (char *)0x80160258, sizeof( POLY_FT4 ), 6 },            // Map_StepFlightSky
    { 3,   SCATTER, (char *)0x8015D040, sizeof( POLY_FT4 ), 15, 448 },      // Map_StepSpriteField
    { 16,  EDGE,    (char *)0x8015A2C8, sizeof( POLY_FT4 ), 1 },            // Map_StepScreenTexture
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
        if ( most == least ) {
            break;                      // it has not been drawn yet
        }
        if ( b->size == sizeof( POLY_FT4 ) ) {      // it may reach over the edge: the texture as it is right there
            edge = gameSettings.screenX + ( side > 0 ? PICTURE_W - 1 : 0 );
            ft4->u0 = ft4->u1 = ft4->u2 = ft4->u3 = ft4->u0 + ( ft4->u1 - ft4->u0 ) * ( edge - least ) / ( most - least );
        }
        least = Sides_Edge( side ) - ( side > 0 ? 0 : SIDE_BY );
        most = least + SIDE_BY;
        if ( b->size == sizeof( POLY_FT4 ) ) {
            ft4->x0 = ft4->x2 = least;
            ft4->x1 = ft4->x3 = most;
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
            // Its upper side is nearer and so larger. A camera that has moved aside sees that further off than one that has not
            dx = ( PICTURE_W - Sides_Edge( 1 ) ) * ( ( ft4->x3 - ft4->x2 ) - ( ft4->x1 - ft4->x0 ) ) / 64;
            ft4->x2 += dx;
            ft4->x3 += dx;
        }
        break;
    }
}

static s32 MapNow( void )
{
    return fldMap.exec != NULL ? Module_MapAt( fldMap.exec->pc0 ) : -1;
}

// Of a sky that lies on the screen in many small pieces (Map_StepHorizon's four quads, two bands and the row under them): with the strips
// above and below filled the ground may be drawn some rows off (wide.c), and the sky then stays.
int Backdrops_Stays( const unsigned long *word )
{
    return (unsigned)word >= 0x80159DA8 && (unsigned)word < 0x8015A2A0 && MapNow() == 38;
}

// The black cover that comes in from the left of the picture in a scene of map 77, with names on it (Map_StepLeftCover). It has to begin at the
// edge of the wider picture, and is not at the sides as well: wide.c draws it.
int Backdrops_Covers( const unsigned long *word )
{
    return (unsigned)word >= 0x801545E0 && (unsigned)word < 0x801545E0 + 2 * sizeof( TILE ) && MapNow() == 77;
}

// Whether this primitive of the program's is one of those above. They all lie on the screen.
s32 Backdrops_IsKnown( const u_long *word )
{
    const backdrop_t    *b;
    s32                 map = MapNow();

    for ( b = backdrops; b < backdrops + sizeof( backdrops ) / sizeof( backdrops[0] ); b++ ) {
        if ( b->map == map && (char *)word >= b->prims && (char *)word < b->prims + 2 * b->count * b->size ) {
            return 1;
        }
    }
    return 0;
}

// After the map's program has run for the strip on that side. On the way to another map gameState.map is that one already.
void Backdrops_GoOn( s32 buf, s32 side )
{
    const backdrop_t    *b;
    s32                 map = MapNow();

    for ( b = backdrops; b < backdrops + sizeof( backdrops ) / sizeof( backdrops[0] ); b++ ) {
        if ( b->map == map ) {
            GoOn( b, b->prims + buf * b->count * b->size, b->prims + !buf * b->count * b->size, side );
        }
    }
}

// The sky of a flight from nearer or farther. Its rows of clouds lean away from the camera, so a period, of two pieces, is not as wide below as
// above. The bands of light are alike from left to right, and here just as wide as they have to be: the console draws none that is 1024 dots wide.
// side 0: in the middle.
#define SKY_BANDS       3
#define SKY_PIECES      6

void Backdrops_SkyOn( s32 buf, s32 side )
{
    POLY_G4     *band = &( (POLY_G4 *)0x80160160 )[buf * SKY_BANDS];
    POLY_FT4    *piece = &( (POLY_FT4 *)0x80160258 )[buf * SKY_PIECES];
    s32         i, below = piece[2].x0 - piece[0].x0, above = piece[2].x2 - piece[0].x2;

    for ( i = 0; i < SKY_BANDS; i++ ) {
        band[i].x0 = band[i].x2 = -SIDE_BY;
        band[i].x1 = band[i].x3 = PICTURE_W + SIDE_BY;
    }
    for ( i = 0; i < SKY_PIECES; i++ ) {
        piece[i].x0 += side * below;
        piece[i].x1 += side * below;
        piece[i].x2 += side * above;
        piece[i].x3 += side * above;
    }
}

/* ===== The animations of the program's records ===== */

typedef struct {
    s16 map, handler;
    s16 period;                         // what goes on over the whole picture comes back after so many dots, a little more than it covers
    s16 end;                            // farther from the middle than this it is taken away and comes in on the other side,
    s16 endY;                           // up and down as well
    s16 endInPlane;                     // the end while the leader is in the plane, which sees farther. 0: they wait then, and are not seen
} swarm_t;

static const swarm_t swarms[] = {
    { 0,   2, 0,   256, 184, 352 },     // Map_StepWorldDrifters: the clouds over the world
    { 0,   4, 0,   176, 120, 0 },       // Map_StepPassers: two birds. They wait at 208 dots
    { 38,  2, 488 }, { 77,  1, 488 }, { 79,  2, 488 }, { 102, 1, 488 },                 // Map_StepDiagonalFallers
    { 41,  2, 352 }, { 44,  3, 352 }, { 122, 3, 352 },                                  // Map_StepDriftField
    { 5,   2, 488 }, { 27,  8, 488 }, { 29,  8, 488 }, { 76,  9, 488 }, { 117, 8, 488 },    // Map_StepDrifters
    { 35,  1, 336 }, { 48,  3, 336 }, { 118, 1, 336 }, { 124, 3, 336 },                 // Map_StepFallers
    { 92,  1, 300 }, { 92,  3, 300 }, { 107, 2, 300 },                                  // and Map_StepRisers
    { 27,  5, 336 }, { 29,  5, 336 }, { 48,  4, 336 }, { 117, 5, 336 }, { 124, 4, 336 },    // Map_StepScreenRisers
    { 35,  3, 352 }, { 118, 3, 352 }                                                    // Map_StepCirclers
};

#define FADE            32              // dots before a swarm's end: from there on it cannot be seen in the console's picture any more

static const swarm_t *SwarmOf( s32 map, s32 handler )
{
    static const swarm_t    other = { -1 };
    s32                     i;

    for ( i = 0; i < sizeof( swarms ) / sizeof( swarms[0] ); i++ ) {
        if ( swarms[i].map == map && swarms[i].handler == handler ) {
            return &swarms[i];
        }
    }
    return &other;
}

static s32 EndOf( const swarm_t *swarm )
{
    const fldPlayer_t *player = gameState.player;

    return player->vehicle != 0 && player->vehicleKind == 1 ? swarm->endInPlane : swarm->end;     // as these two steps ask it
}

// x: where it is in the game's picture. by: how far to the side of that the strip is.
static void DrawAnim( fldAnim_t *anim, const swarm_t *swarm, s32 isOnGround, s32 x, s32 by, s32 side )
{
    fldAnim_t   usual;
    s32         left;

    if ( isOnGround ) {
        anim->pos.vx = x - by;
        Fld_RunAnim( anim, 0, -1, NULL );
        return;
    }
    left = EndOf( swarm ) - ABS( x );
    if ( swarm->period == 0 && swarm->end != 0 && left <= 0 ) {
        return;                         // the birds, which wait beside the original's picture while the leader flies
    }
    if ( swarm->end != 0 && left < FADE && !( worldMode & WORLDF_FLYING ) ) {
        anim->r = anim->r * left / FADE;
        anim->g = anim->g * left / FADE;
        anim->b = anim->b * left / FADE;
    }
    usual = *anim;
    anim->pos.vx = x - by;
    Fld_RunAnim( anim, 0, -1, NULL );
    if ( swarm->period != 0 ) {
        *anim = usual;
        anim->pos.vx = x - by + side * swarm->period;
        Fld_RunAnim( anim, 0, -1, NULL );
    }
}

// Whether this record's animations lie on the ground, for the field from nearer or farther (zoom.c). Most do: they are at a place of the map, or go by
// the leader's steps, or are where a script wants them in a picture that stands still. On the screen lies what comes back over all of it, and
// what these few have.
s32 Backdrops_IsOnGround( const progRec_t *rec )
{
    static const struct {
        u8  map, handler;
    } onScreen[] = {
        { 0,   3 }, { 2,  1 },                              // Map_StepSwayRisers: from the lower edge to the upper one
        { 68,  6 }, { 86, 6 },                              // the flashes of Map_StepFlashSource, anywhere in the picture
        { 73,  2 }, { 73, 3 }, { 73, 5 }, { 73, 6 },        // Map_StepCentreAnim and others, before the sky
        { 125, 2 }, { 125, 3 }, { 125, 5 }, { 125, 6 },
        { 76, 11 }, { 77, 3 },                              // Map_StepMiddleFallers, Map_StepScrollFallers
        { 83,  2 }                                          // Map_StepFlashTimeline
    };
    s32             i, map = MapNow(), handler = ABS( rec->id );
    const swarm_t   *swarm = SwarmOf( map, handler );

    for ( i = 0; i < sizeof( onScreen ) / sizeof( onScreen[0] ); i++ ) {
        if ( onScreen[i].map == map && onScreen[i].handler == handler ) {
            return 0;
        }
    }
    return swarm->period == 0;
}

// The same for the field from nearer or farther (zoom.c): the camera is the game's own, and all of what is seen is drawn at once. A swarm on
// the screen comes back on both sides.
void Backdrops_DrawAnim( progRec_t *rec, s32 isOnGround )
{
    const swarm_t   *swarm = SwarmOf( MapNow(), ABS( rec->id ) );
    s32             x = rec->anim->pos.vx, left = swarm->endY - ABS( rec->anim->pos.vy );

    if ( isOnGround || swarm->period == 0 ) {
        if ( swarm->end != 0 && !( rec->anim->flags & 8 ) && ( left <= 0 || ABS( x ) >= EndOf( swarm ) ) ) {
            return;                     // it has no colour of its own that could fade
        }
        if ( swarm->end != 0 && left < FADE ) {
            left = left < 0 ? 0 : left;
            rec->anim->r = rec->anim->r * left / FADE;
            rec->anim->g = rec->anim->g * left / FADE;
            rec->anim->b = rec->anim->b * left / FADE;
        }
        DrawAnim( rec->anim, swarm, isOnGround && swarm->end == 0, x, 0, 1 );
    } else {
        fldAnim_t usual = *rec->anim;

        DrawAnim( rec->anim, swarm, 0, x, 0, 1 );
        *rec->anim = usual;
        rec->anim->pos.vx = x - swarm->period;
        Fld_RunAnim( rec->anim, 0, -1, NULL );
    }
}

// What Fld_RunMapProgram does before the first record.
s32 Backdrops_Begin( s32 buf )
{
    if ( fldMap.exec == NULL || ( runFlags & ( RUNF_BATTLE | RUNF_FIELD_HELD ) ) ) {
        return 0;
    }
    mapIface.runFlags = runFlags;
    mapIface.buf = buf;
    mapIface.actorCount = actorCount;
    mapIface.currentRect = currentRect;
    mapIface.padActions = Sys_GetPadActionsCopy();
    Gfx_SetView( gameState.player->layer->view );
    return 1;
}

// And for each one. Whether it has an animation, which is ready to be drawn then.
s32 Backdrops_Step( progRec_t *rec, u_long **ot )
{
    mapIface.rec = rec;
    Exec( fldMap.exec, 0, (char **)ot );
    if ( mapIface.requests != 0 ) {
        Fld_DoMapRequests( mapIface.requests );
    }
    if ( rec->anim == NULL ) {
        return 0;
    }
    if ( rec->anim->flags & 0x1000 ) {
        rec->anim->flags &= ~0x1000;
        Fld_InitAnim( rec->anim, rec->anim->resId, rec->anim->entry, rec->anim->flags & 1, rec->anim->flags, 0 );
    }
    if ( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) {
        rec->anim->hold++;
    }
    return 1;
}

// What Fld_RunMapProgram does, for the strip whose camera stands by dots aside. trans: NULL, or the view's as it is for the game's picture when
// the strip has a moved one. The animations are then drawn with the game's: each kind of them is moved otherwise with the view.
void Backdrops_Run( u_long **ot, s32 buf, s32 by, const VECTOR *trans )
{
    view_t      *view = gameState.player->layer->view;
    progRec_t   *rec;
    s32         i, map = MapNow();
    s32         before[32];                 // where the animations are in the game's picture
    fldAnim_t   *known[32];

    if ( !Backdrops_Begin( buf ) ) {
        return;
    }
    for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
        known[i] = rec->id != 0 && rec->anim != NULL && !( rec->anim->flags & 0x1000 ) ? rec->anim : NULL;
        before[i] = known[i] != NULL ? known[i]->pos.vx : 0;
    }
    for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
        const swarm_t   *swarm = SwarmOf( map, ABS( rec->id ) );
        VECTOR          moved = view->trans;
        s32             x, isOnGround;

        if ( rec->id == 0 || !Backdrops_Step( rec, ot ) ) {
            continue;
        }
        // The program has moved what lies on the ground, for the strip's camera is elsewhere, but not what takes no notice of the ground.
        // A new one is taken for one on the ground.
        x = rec->anim->pos.vx;
        isOnGround = rec->anim == known[i] ? ABS( x - before[i] + by ) < SIDE_BY / 2 : swarm->map != map;
        x += isOnGround ? by : 0;
        if ( trans != NULL ) {
            view->trans = *trans;
            gameSettings.screenX -= by;
        }
        DrawAnim( rec->anim, swarm, isOnGround, x, trans != NULL ? 0 : by, by > 0 ? 1 : -1 );
        if ( trans != NULL ) {
            view->trans = moved;
            gameSettings.screenX += by;
        }
    }
    Backdrops_GoOn( buf, by > 0 ? 1 : -1 );
}
