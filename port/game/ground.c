// ground.c -- the ground of a battle right before the camera, for a picture without black strips (option "Black strips")
//
// The geometry unit cannot project a corner that is nearer than half the distance of the screen, or behind the camera, and the graphics unit
// leaves out a triangle of 512 rows or more. So when the camera is low or close, the last faces of the ground are missing: on
// the console a dark edge at the bottom, most of it in the rows that a television hid. Here such a face is cut off at the edges of the picture
// first, and what is left of it is drawn. Like the rows of tiles of strips.c these pieces are only in the picture that the window shows.
//
// A texture lies flat in a triangle, without perspective. Where one end of a piece is much nearer than the other it is divided.
#include "common.h"
#include "main/main.h"
#include "gte.h"
#include "sides.h"
#include "../psyq/corners.h"
#include "../psyq/between.h"

#define MARGIN          16              // dots beyond the picture, which may shake
#define SIDEWAYS        256             // the widest picture and more
#define NEAR            16.0
#define CORNERS         10              // three, and one more for each of the five planes, and room
#define DEEPEST         4

groundFace_t groundFace = { NULL };

typedef struct {
    double  x, y, z, u, v;              // before the camera, and the place in the texture
} corner_t;

// In whole numbers, as the unit has them for the faces next to this one: right before the camera the difference is a slit of a row or two.
static corner_t Turned( const short from[3], s32 u, s32 v )
{
    corner_t    c;
    const short (*m)[3] = gte.rot;

    c.x = ( ( m[0][0] * from[0] + m[0][1] * from[1] + m[0][2] * from[2] ) >> 12 ) + gte.trans[0];
    c.y = ( ( m[1][0] * from[0] + m[1][1] * from[1] + m[1][2] * from[2] ) >> 12 ) + gte.trans[1];
    c.z = ( ( m[2][0] * from[0] + m[2][1] * from[1] + m[2][2] * from[2] ) >> 12 ) + gte.trans[2];
    c.u = u;
    c.v = v;
    return c;
}

static corner_t Between( const corner_t *a, const corner_t *b, double t )
{
    corner_t c = { a->x + ( b->x - a->x ) * t, a->y + ( b->y - a->y ) * t, a->z + ( b->z - a->z ) * t,
                   a->u + ( b->u - a->u ) * t, a->v + ( b->v - a->v ) * t };

    return c;
}

static double Across( const corner_t *c )
{
    return gte.ofx / 65536.0 + c->x * gte.h / c->z;
}

static double Down( const corner_t *c )
{
    return gte.ofy / 65536.0 + c->y * gte.h / c->z;
}

/* ===== Which faces ===== */

// Whether the console leaves the face out that has just been projected, or draws it with corners that are not where they belong.
static s32 IsLost( void )
{
    s32 i, x0 = 0x7FFF, x1 = -0x8000, y0 = 0x7FFF, y1 = -0x8000;

    for ( i = 0; i < 3; i++ ) {
        s32 x = gte.sxy[i][0], y = gte.sxy[i][1];

        if ( gte.sz[i + 1] * 2 <= gte.h || x == -0x400 || x == 0x3FF || y == -0x400 || y == 0x3FF ) {
            return 1;
        }
        x0 = x < x0 ? x : x0;
        x1 = x > x1 ? x : x1;
        y0 = y < y0 ? y : y0;
        y1 = y > y1 ? y : y1;
    }
    return x1 - x0 >= 1024 || y1 - y0 >= 512;
}

/* ===== Cutting ===== */

// How far within the picture: nearer than nothing, or beyond its left, right, upper and lower edge.
static double Within( const corner_t *c, s32 plane )
{
    double x = gte.ofx / 65536.0, y = gte.ofy / 65536.0;

    switch ( plane ) {
    case 0:     return c->z - NEAR;
    case 1:     return c->x * gte.h - ( -SIDEWAYS - x ) * c->z;
    case 2:     return ( PICTURE_W + SIDEWAYS - x ) * c->z - c->x * gte.h;
    case 3:     return c->y * gte.h - ( -MARGIN - y ) * c->z;
    default:    return ( PICTURE_H + MARGIN - y ) * c->z - c->y * gte.h;
    }
}

static s32 Cut( corner_t *c, s32 count )
{
    corner_t    kept[CORNERS];
    s32         plane, i, n;

    for ( plane = 0; plane < 5 && count >= 3; plane++ ) {
        for ( i = n = 0; i < count; i++ ) {
            const corner_t  *a = &c[i], *b = &c[( i + 1 ) % count];
            double          here = Within( a, plane ), there = Within( b, plane );

            if ( here >= 0 && n < CORNERS ) {
                kept[n++] = *a;
            }
            if ( ( here >= 0 ) != ( there >= 0 ) && n < CORNERS ) {
                kept[n++] = Between( a, b, here / ( here - there ) );
            }
        }
        for ( i = 0; i < n; i++ ) {
            c[i] = kept[i];
        }
        count = n;
    }
    return count;
}

/* ===== Drawing ===== */

static void PutPlace( s16 *to, const corner_t *c )
{
    s32 x = ( Across( c ) + 1024 ) * 65536, y = ( Down( c ) + 1024 ) * 65536;

    to[0] = ( x >> 16 ) - 1024;
    to[1] = ( y >> 16 ) - 1024;
    Corner_Note( to, x & 0xFFFF, y & 0xFFFF );
}

static void AddPiece( u_long *entry, const POLY_FT3 *face, const corner_t *a, const corner_t *b, const corner_t *c )
{
    POLY_FT3    *p = Strips_New( entry );
    u_long      next;

    if ( p == NULL ) {
        return;
    }
    next = getaddr( p );
    *p = *face;
    setlen( p, 7 );
    setaddr( p, next );
    PutPlace( &p->x0, a );
    PutPlace( &p->x1, b );
    PutPlace( &p->x2, c );
    setUV3( p, a->u, a->v, b->u, b->v, c->u, c->v );
    if ( betweenOn ) {
        static double eye[3][3];                // not on the game's stack, see between.h

        eye[0][0] = a->x, eye[0][1] = a->y, eye[0][2] = a->z;
        eye[1][0] = b->x, eye[1][1] = b->y, eye[1][2] = b->z;
        eye[2][0] = c->x, eye[2][1] = c->y, eye[2][2] = c->z;
        Between_Piece( (u_long *)p + 1, eye );
    }
}

static void Divide( u_long *entry, const POLY_FT3 *face, const corner_t *a, const corner_t *b, const corner_t *c, s32 depth )
{
    const corner_t  *k[5] = { a, b, c, a, b };
    corner_t        middle;
    double          most = 1.25;
    s32             i, at = -1;

    for ( i = 0; i < 3 && depth < DEEPEST; i++ ) {      // the edge whose ends are most unlike
        double ratio = k[i]->z > k[i + 1]->z ? k[i]->z / k[i + 1]->z : k[i + 1]->z / k[i]->z;

        if ( ratio > most ) {
            most = ratio;
            at = i;
        }
    }
    if ( at < 0 ) {
        AddPiece( entry, face, a, b, c );
        return;
    }
    middle = Between( k[at], k[at + 1], 0.5 );
    Divide( entry, face, k[at], &middle, k[at + 2], depth + 1 );
    Divide( entry, face, &middle, k[at + 1], k[at + 2], depth + 1 );
}

// For a face of the ground whose corners the geometry unit has just got, before the game projects them (Btl_DrawFieldBlock).
void Ground_Add( void )
{
    POLY_FT3    face = *groundFace.prim;
    corner_t    c[CORNERS];
    double      area = 0, z = 0;
    s32         i, count, at;

    Gte_Rtpt();
    if ( !IsLost() ) {
        return;
    }
    setRGB0( &face, groundFace.colour->r, groundFace.colour->g, groundFace.colour->b );
    c[0] = Turned( gte.v[0], face.u0, face.v0 );
    c[1] = Turned( gte.v[1], face.u1, face.v1 );
    c[2] = Turned( gte.v[2], face.u2, face.v2 );
    count = Cut( c, 3 );
    if ( count < 3 ) {
        return;
    }
    for ( i = 0; i < count; i++ ) {
        const corner_t *next = &c[( i + 1 ) % count];

        area += Across( &c[i] ) * Down( next ) - Across( next ) * Down( &c[i] );
        z += c[i].z / count;
    }
    if ( area <= 0 ) {
        return;                         // seen from below
    }
    at = (s32)z >> groundFace.shift;
    for ( i = 2; i < count; i++ ) {
        Divide( &groundFace.table[at < groundFace.last ? at : groundFace.last], &face, &c[0], &c[i - 1], &c[i], 0 );
    }
}
