// libgte.c -- libgte: matrices, angles, roots, and the settings of the geometry unit (gte.c)
//
// An angle is 4096 to a turn, a sine or matrix element 4096 to one. The results are the library's to the last bit,
// rounding included: every product is cut on its own.
#include <sys/types.h>
#include <libgte.h>
#include "gte.h"
#include "between.h"
#include "port.h"
#include "tables.h"
#include "state.h"

#define MATRIX_LEVELS       20              // PushMatrix

// The library's table of arc tangents (0..1 in 1024 steps) follows no formula to the last bit, so it is read where the
// game's program has it.
#define ATAN_TABLE          ( (const short *)0x800CFE44 )

static short            sine[1025];         // the first quarter
static short            turnSin[4096], turnCos[4096];   // RotMatrix's own table: the falling quarters are one step off
static unsigned short   root[192], inverseRoot[192];

static struct {
    short   rot[3][3];
    int     trans[3];
} stack[MATRIX_LEVELS];
static int              level;

/* ===== The unit's settings ===== */

static int QuarterStep( int i )
{
    int step = i & 1023;
    int value = i >> 10 & 1 ? sine[1023 - step] : sine[step];

    return i & 2048 ? -value : value;
}

void InitGeom( void )
{
    int i;

    Log_Print( LOG_SYS, "InitGeom()" );
    Table_Sine( sine );
    Table_Roots( root, inverseRoot );
    for ( i = 0; i < 4096; i++ ) {
        turnSin[i] = QuarterStep( i );
        turnCos[i] = QuarterStep( i + 1024 );
    }
    gte.zsf3 = 0x155;
    gte.zsf4 = 0x100;
    gte.h = 1000;
    gte.dqa = -0x1062;
    gte.dqb = 0x1400000;
    gte.ofx = gte.ofy = 0;
}

void SetGeomOffset( long ofx, long ofy )
{
    gte.ofx = ofx << 16;
    gte.ofy = ofy << 16;
}

void SetGeomScreen( long h )
{
    gte.h = h;
}

void SetRotMatrix( MATRIX *m )
{
    Gte_LoadMatrix( gte.rot, m );
}

void SetTransMatrix( MATRIX *m )
{
    Gte_LoadTrans( gte.trans, m );
}

void SetLightMatrix( MATRIX *m )
{
    Gte_LoadMatrix( gte.light, m );
}

void SetColorMatrix( MATRIX *m )
{
    Gte_LoadMatrix( gte.lightColor, m );
}

void SetBackColor( long rbk, long gbk, long bbk )
{
    gte.back[0] = rbk << 4;
    gte.back[1] = gbk << 4;
    gte.back[2] = bbk << 4;
}

void PushMatrix( void )
{
    int i;

    if ( level == MATRIX_LEVELS ) {
        Log_Always( "PushMatrix: more than %d levels", MATRIX_LEVELS );
        return;
    }
    for ( i = 0; i < 9; i++ ) {
        stack[level].rot[i / 3][i % 3] = gte.rot[i / 3][i % 3];
    }
    for ( i = 0; i < 3; i++ ) {
        stack[level].trans[i] = gte.trans[i];
    }
    level++;
}

void PopMatrix( void )
{
    int i;

    if ( level == 0 ) {
        Log_Always( "PopMatrix: nothing was pushed" );
        return;
    }
    level--;
    for ( i = 0; i < 9; i++ ) {
        gte.rot[i / 3][i % 3] = stack[level].rot[i / 3][i % 3];
    }
    for ( i = 0; i < 3; i++ ) {
        gte.trans[i] = stack[level].trans[i];
    }
}

/* ===== Angles ===== */

static int Sine( int a )
{
    int step = a & 1023;
    int value = a >> 10 & 1 ? sine[1024 - step] : sine[step];

    return a & 2048 ? -value : value;
}

int rsin( int a )
{
    return a < 0 ? -Sine( -a & 0xFFF ) : Sine( a & 0xFFF );
}

int rcos( int a )
{
    return Sine( ( ( a < 0 ? -a : a ) + 1024 ) & 0xFFF );
}

// the arc tangent of a / b, 0 <= a <= b
static int AtanRatio( unsigned a, unsigned b )
{
    return ATAN_TABLE[a & 0x7FE00000 ? a / ( b >> 10 ) : ( a << 10 ) / b];
}

long ratan2( long y, long x )
{
    int     left = x < 0, below = y < 0;
    int     r;

    x = left ? -x : x;
    y = below ? -y : y;
    if ( x == 0 && y == 0 ) {
        return 0;
    }
    r = y < x ? AtanRatio( y, x ) : 0x400 - AtanRatio( x, y );
    r = left ? 0x800 - r : r;
    return below ? -r : r;
}

int catan( int a )
{
    static const short  angles[12] = { 511, 302, 159, 81, 41, 20, 10, 5, 3, 1, 0, 0 };
    int                 x = 0x1000, y = a, z = 0;
    int                 i;

    for ( i = 0; i < 12; i++ ) {
        int dx = y >> i, dy = x >> i;

        if ( y < 0 ) {
            x -= dx;
            y += dy;
            z -= angles[i];
        } else {
            x += dx;
            y -= dy;
            z += angles[i];
        }
    }
    return z;
}

/* ===== Roots ===== */

// the number of leading bits equal to the sign
static int LeadingBits( int a )
{
    a = a < 0 ? ~a : a;
    return a ? __builtin_clz( a ) : 32;
}

// a scaled by an even power of two to 64..255; shift is half the power
static int Normalize( int a, int *shift )
{
    int even = LeadingBits( a ) & ~1;

    *shift = ( 31 - even ) >> 1;
    return even >= 24 ? a << ( even - 24 ) : a >> ( 24 - even );
}

long SquareRoot0( long a )
{
    int shift, scaled;

    if ( LeadingBits( a ) == 32 ) {
        return 0;
    }
    scaled = Normalize( a, &shift );
    if ( scaled < 64 || scaled > 255 ) {
        Log_Always( "SquareRoot0( %ld )", a );      // negative: the library reads before its table
        return 0;
    }
    return (unsigned)( root[scaled - 64] << shift ) >> 12;
}

long VectorNormal( VECTOR *v0, VECTOR *v1 )
{
    short   x = v0->vx, y = v0->vy, z = v0->vz;
    int     sum = x * x + y * y + z * z;
    int     shift, scaled, scale;

    if ( sum <= 0 ) {
        if ( sum < 0 ) {
            Log_Always( "VectorNormal( %d, %d, %d ): too long", x, y, z );
        }
        v1->vx = v1->vy = v1->vz = 0;
        return sum;
    }
    scaled = Normalize( sum, &shift );
    scale = inverseRoot[scaled - 64];
    v1->vx = x * scale >> shift;
    v1->vy = y * scale >> shift;
    v1->vz = z * scale >> shift;
    return sum;
}

// CORDIC, hyperbolic: the root of a number near 1/4..1 times the constant that corrects the length
static int RootNearOne( int a )
{
    int x = a + 0x5D50AD, y = a - 0x5D50AD;
    int i, again;

    for ( i = 1; i <= 6; i++ ) {
        for ( again = i == 4; again >= 0; again-- ) {
            int dx = y >> i, dy = x >> i;

            if ( y >= 0 ) {
                x -= dx;
                y -= dy;
            } else {
                x += dx;
                y += dy;
            }
        }
    }
    return x;
}

int csqrt( int a )
{
    int s, k, r;

    if ( a == 0 ) {
        return 0;
    }
    s = 8 - __builtin_clz( a );
    if ( s >= 0 ) {
        k = s >> 1;
        r = RootNearOne( a >> 2 * k );
    } else {
        k = ( s >> 1 ) + 1;
        r = RootNearOne( a << -2 * k );
    }
    k -= 6;
    return k < 0 ? r >> -k : r << k;
}

/* ===== Matrices ===== */

static void SineAndCosine( int angle, int *s, int *c )
{
    if ( angle < 0 ) {
        *s = -turnSin[-angle & 0xFFF];
        *c = turnCos[-angle & 0xFFF];
    } else {
        *s = turnSin[angle & 0xFFF];
        *c = turnCos[angle & 0xFFF];
    }
}

// x, then y, then z
MATRIX *RotMatrix( SVECTOR *r, MATRIX *m )
{
    int sx, cx, sy, cy, sz, cz, t;

    Between_Thing( r );
    SineAndCosine( r->vx, &sx, &cx );
    SineAndCosine( r->vy, &sy, &cy );
    SineAndCosine( r->vz, &sz, &cz );
    m->m[0][2] = sy;
    m->m[1][2] = -( cy * sx ) >> 12;
    m->m[2][2] = cy * cx >> 12;
    m->m[0][0] = cz * cy >> 12;
    m->m[0][1] = -( sz * cy ) >> 12;
    t = cz * -sy >> 12;
    m->m[1][0] = ( sz * cx >> 12 ) - ( t * sx >> 12 );
    m->m[2][0] = ( sz * sx >> 12 ) + ( t * cx >> 12 );
    t = sz * -sy >> 12;
    m->m[1][1] = ( cz * cx >> 12 ) + ( t * sx >> 12 );
    m->m[2][1] = ( cz * sx >> 12 ) - ( t * cx >> 12 );
    return m;
}

// y, then x, then z
MATRIX *RotMatrixYXZ( SVECTOR *r, MATRIX *m )
{
    int sx, cx, sy, cy, sz, cz, t;

    Between_Thing( r );
    SineAndCosine( r->vx, &sx, &cx );
    SineAndCosine( r->vy, &sy, &cy );
    SineAndCosine( r->vz, &sz, &cz );
    m->m[1][2] = -sx;
    m->m[0][2] = sy * cx >> 12;
    m->m[2][2] = cy * cx >> 12;
    m->m[1][0] = sz * cx >> 12;
    m->m[1][1] = cz * cx >> 12;
    t = sy * sx >> 12;
    m->m[0][0] = ( cy * cz >> 12 ) + ( t * sz >> 12 );
    m->m[0][1] = -( cy * sz >> 12 ) + ( t * cz >> 12 );
    t = cy * sx >> 12;
    m->m[2][1] = ( sy * sz >> 12 ) + ( t * cz >> 12 );
    m->m[2][0] = -( sy * cz >> 12 ) + ( t * sz >> 12 );
    return m;
}

MATRIX *ScaleMatrix( MATRIX *m, VECTOR *v )
{
    int i;

    for ( i = 0; i < 3; i++ ) {
        m->m[i][0] = m->m[i][0] * v->vx >> 12;
        m->m[i][1] = m->m[i][1] * v->vy >> 12;
        m->m[i][2] = m->m[i][2] * v->vz >> 12;
    }
    return m;
}

MATRIX *TransMatrix( MATRIX *m, VECTOR *v )
{
    m->t[0] = v->vx;
    m->t[1] = v->vy;
    m->t[2] = v->vz;
    return m;
}

// m0 times m1, element by element through the unit; m0 stays its rotation
static void Multiply( const MATRIX *m0, const MATRIX *m1, MATRIX *out )
{
    short   result[3][3];
    int     column, i;

    Gte_LoadMatrix( gte.rot, m0 );
    for ( column = 0; column < 3; column++ ) {
        int v[3] = { m1->m[0][column], m1->m[1][column], m1->m[2][column] };

        Gte_Mvmva( GTE_ROT, v, GTE_NONE, 12, 0 );
        for ( i = 0; i < 3; i++ ) {
            result[i][column] = gte.ir[i];
        }
    }
    for ( i = 0; i < 9; i++ ) {
        out->m[i / 3][i % 3] = result[i / 3][i % 3];
    }
}

MATRIX *MulMatrix0( MATRIX *m0, MATRIX *m1, MATRIX *m2 )
{
    Multiply( m0, m1, m2 );
    return m2;
}

MATRIX *MulMatrix( MATRIX *m0, MATRIX *m1 )
{
    Multiply( m0, m1, m0 );
    return m0;
}

MATRIX *MulMatrix2( MATRIX *m0, MATRIX *m1 )
{
    Multiply( m0, m1, m1 );
    return m1;
}

// m1 seen from m0, the translation too
MATRIX *CompMatrix( MATRIX *m0, MATRIX *m1, MATRIX *m2 )
{
    int v[3] = { (short)m1->t[0], (short)m1->t[1], (short)m1->t[2] };
    int t[3] = { m0->t[0], m0->t[1], m0->t[2] };
    int i;

    Multiply( m0, m1, m2 );
    Gte_Mvmva( GTE_ROT, v, GTE_NONE, 12, 0 );
    for ( i = 0; i < 3; i++ ) {
        m2->t[i] = gte.mac[i] + t[i];
    }
    return m2;
}

VECTOR *ApplyRotMatrix( SVECTOR *v0, VECTOR *v1 )
{
    Gte_LoadVector( 0, v0 );
    Gte_MvmvaVector( GTE_ROT, 0, GTE_NONE, 12, 0 );
    v1->vx = gte.ir[0];
    v1->vy = gte.ir[1];
    v1->vz = gte.ir[2];
    return v1;
}

long RotTransPers( SVECTOR *v0, long *sxy, long *p, long *flag )
{
    Gte_LoadVector( 0, v0 );
    Gte_Rtps( 0, 1 );
    Gte_StorePlace( sxy, 2 );
    *p = gte.ir0;
    *flag = gte.flag;
    return gte.sz[3] >> 2;
}

long RotTransPers4( SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3,
                    long *p, long *flag )
{
    long flagOfThree;

    Gte_LoadVector( 0, v0 );
    Gte_LoadVector( 1, v1 );
    Gte_LoadVector( 2, v2 );
    Gte_Rtpt();
    Gte_StorePlace( sxy0, 0 );
    Gte_StorePlace( sxy1, 1 );
    Gte_StorePlace( sxy2, 2 );
    flagOfThree = gte.flag;
    Gte_LoadVector( 0, v3 );
    Gte_Rtps( 0, 1 );
    Gte_StorePlace( sxy3, 2 );
    *p = gte.ir0;
    *flag = flagOfThree | gte.flag;
    return gte.sz[3] >> 2;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, sine, turnSin, turnCos, root, inverseRoot, stack, level );
