// gte.c -- the geometry unit's operations as plain C (port/include/gte.h)
//
// The arithmetic is the chip's, as it is publicly documented: 44-bit sums, results cut to their fields with a bit in the
// flag word for each cut, and a division that is a table and two steps of Newton's method instead of an exact one.
#include "gte.h"
#include "corners.h"
#include "between.h"
#include "state.h"

gteState_t gte;
gteNotes_t gteNotes;

/* ===== The flag word ===== */

#define FLAG_MAC1_POS       ( 1u << 30 )
#define FLAG_MAC1_NEG       ( 1u << 27 )
#define FLAG_IR1            ( 1u << 24 )
#define FLAG_RED            ( 1u << 21 )
#define FLAG_SZ             ( 1u << 18 )
#define FLAG_DIVIDE         ( 1u << 17 )
#define FLAG_MAC0_POS       ( 1u << 16 )
#define FLAG_MAC0_NEG       ( 1u << 15 )
#define FLAG_SX             ( 1u << 14 )
#define FLAG_SY             ( 1u << 13 )
#define FLAG_IR0            ( 1u << 12 )
#define FLAG_ERRORS         0x7F87E000u     // the ones bit 31 sums up

static int Limit( long long value, int low, int high, unsigned flag )
{
    if ( value < low ) {
        gte.flag |= flag;
        return low;
    }
    if ( value > high ) {
        gte.flag |= flag;
        return high;
    }
    return value;
}

static void EndFlags( void )
{
    if ( gte.flag & FLAG_ERRORS ) {
        gte.flag |= 1u << 31;
    }
}

// a sum of MAC1..3 has 44 bits
static long long Check44( int i, long long value )
{
    if ( value > 0x7FFFFFFFFFFLL ) {
        gte.flag |= FLAG_MAC1_POS >> i;
    } else if ( value < -0x80000000000LL ) {
        gte.flag |= FLAG_MAC1_NEG >> i;
    }
    return value << 20 >> 20;
}

static void SetMac( int i, long long value, int shift )
{
    gte.mac[i] = value >> shift;
}

static void SetIr( int i, int lm )
{
    gte.ir[i] = Limit( gte.mac[i], lm ? 0 : -0x8000, 0x7FFF, FLAG_IR1 >> i );
}

static int SetMac0( long long value )
{
    if ( value > 0x7FFFFFFFLL ) {
        gte.flag |= FLAG_MAC0_POS;
    } else if ( value < -0x80000000LL ) {
        gte.flag |= FLAG_MAC0_NEG;
    }
    return gte.mac0 = value;
}

/* ===== Storing ===== */

void Gte_StorePlace( void *to, int i )
{
    *(int *)to = *(int *)gte.sxy[i];
    Corner_Note( to, gteNotes.fraction[i][0], gteNotes.fraction[i][1] );
    Between_Store( to, gteNotes.corner[i] );
}

/* ===== Loading ===== */

void Gte_LoadVector( int i, const void *sv )
{
    const short *v = sv;

    gte.v[i][0] = v[0];
    gte.v[i][1] = v[1];
    gte.v[i][2] = v[2];
    gteNotes.from[i] = sv;
}

void Gte_LoadColumn( const void *m )
{
    const short *v = m;

    gte.ir[0] = v[0];
    gte.ir[1] = v[3];
    gte.ir[2] = v[6];
}

void Gte_LoadMatrix( short dst[3][3], const void *m )
{
    const short *from = m;
    int         i;

    for ( i = 0; i < 9; i++ ) {
        dst[i / 3][i % 3] = from[i];
    }
}

void Gte_LoadTrans( int dst[3], const void *m )
{
    const int   *from = (const int *)( (const char *)m + 20 );      // MATRIX.t
    int         i;

    for ( i = 0; i < 3; i++ ) {
        dst[i] = from[i];
    }
}

/* ===== Multiplying ===== */

void Gte_Mvmva( int matrix, const int in[3], int trans, int shift, int lm )
{
    static const int    none[3];
    const short         (*m)[3] = matrix == GTE_ROT ? gte.rot : matrix == GTE_LIGHT ? gte.light : gte.lightColor;
    const int           *t = trans == GTE_TR ? gte.trans : trans == GTE_BK ? gte.back : trans == GTE_FC ? gte.farColor : none;
    int                 v[3] = { in[0], in[1], in[2] };
    int                 i;

    gte.flag = 0;
    for ( i = 0; i < 3; i++ ) {
        long long sum = Check44( i, (long long)t[i] * 4096 + m[i][0] * v[0] );

        sum = Check44( i, sum + m[i][1] * v[1] );
        sum = Check44( i, sum + m[i][2] * v[2] );
        SetMac( i, sum, shift );
    }
    for ( i = 0; i < 3; i++ ) {
        SetIr( i, lm );
    }
    EndFlags();
}

void Gte_MvmvaVector( int matrix, int i, int trans, int shift, int lm )
{
    int v[3] = { gte.v[i][0], gte.v[i][1], gte.v[i][2] };

    Gte_Mvmva( matrix, v, trans, shift, lm );
}

/* ===== Projecting ===== */

// h / z as a 1.16 number, with the chip's rounding; at most just below 2
static unsigned Divide( unsigned h, unsigned z )
{
    static unsigned char    table[257];
    STATE_PART( 1, table );
    unsigned                shift, n, d, u;

    if ( table[0] == 0 ) {
        int i;

        for ( i = 0; i < 257; i++ ) {
            int guess = ( 0x40000 / ( i + 0x100 ) + 1 ) / 2 - 0x101;

            table[i] = guess < 0 ? 0 : guess;
        }
    }
    if ( h >= z * 2 ) {
        gte.flag |= FLAG_DIVIDE;
        return 0x1FFFF;
    }
    shift = __builtin_clz( z ) - 16;
    n = h << shift;
    d = z << shift;
    u = table[( d - 0x7FC0 ) >> 7] + 0x101;
    d = ( 0x2000080 - d * u ) >> 8;
    d = ( 0x80 + d * u ) >> 8;
    n = ( (unsigned long long)n * d + 0x8000 ) >> 16;
    return n > 0x1FFFF ? 0x1FFFF : n;
}

static void Project( int i, int last )
{
    int         v[3] = { gte.v[i][0], gte.v[i][1], gte.v[i][2] };
    unsigned    flag = gte.flag;
    long long   scale;

    Gte_Mvmva( GTE_ROT, v, GTE_TR, 12, 0 );
    gte.flag |= flag;
    gte.sz[0] = gte.sz[1];
    gte.sz[1] = gte.sz[2];
    gte.sz[2] = gte.sz[3];
    gte.sz[3] = Limit( gte.mac[2], 0, 0xFFFF, FLAG_SZ );
    scale = Divide( (unsigned short)gte.h, gte.sz[3] );

    *(int *)gte.sxy[0] = *(int *)gte.sxy[1];
    *(int *)gte.sxy[1] = *(int *)gte.sxy[2];
    *(int *)gteNotes.fraction[0] = *(int *)gteNotes.fraction[1];
    *(int *)gteNotes.fraction[1] = *(int *)gteNotes.fraction[2];
    gteNotes.fraction[2][0] = SetMac0( gte.ofx + gte.ir[0] * scale );
    gte.sxy[2][0] = Limit( gte.mac0 >> 16, -0x400, 0x3FF, FLAG_SX );
    gteNotes.fraction[2][1] = SetMac0( gte.ofy + gte.ir[1] * scale );
    gte.sxy[2][1] = Limit( gte.mac0 >> 16, -0x400, 0x3FF, FLAG_SY );
    if ( betweenOn ) {
        gteNotes.corner[0] = gteNotes.corner[1];
        gteNotes.corner[1] = gteNotes.corner[2];
        gteNotes.corner[2] = Between_Corner( i );
    }
    if ( last ) {
        gte.ir0 = Limit( SetMac0( gte.dqb + gte.dqa * scale ) >> 12, 0, 0x1000, FLAG_IR0 );
    }
}

void Gte_Rtps( int i, int last )
{
    gte.flag = 0;
    Project( i, last );
    EndFlags();
}

void Gte_Rtpt( void )
{
    gte.flag = 0;
    Project( 0, 0 );
    Project( 1, 0 );
    Project( 2, 1 );
    EndFlags();
}

// twice the signed area of the last three screen places
void Gte_Nclip( void )
{
    long long x0 = gte.sxy[0][0], y0 = gte.sxy[0][1];
    long long x1 = gte.sxy[1][0], y1 = gte.sxy[1][1];
    long long x2 = gte.sxy[2][0], y2 = gte.sxy[2][1];

    gte.flag = 0;
    SetMac0( x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1 );
    EndFlags();
}

void Gte_Avsz3( void )
{
    gte.flag = 0;
    gte.otz = Limit( SetMac0( (long long)gte.zsf3 * ( gte.sz[1] + gte.sz[2] + gte.sz[3] ) ) >> 12, 0, 0xFFFF, FLAG_SZ );
    EndFlags();
}

void Gte_Avsz4( void )
{
    gte.flag = 0;
    gte.otz = Limit( SetMac0( (long long)gte.zsf4 * ( gte.sz[0] + gte.sz[1] + gte.sz[2] + gte.sz[3] ) ) >> 12, 0, 0xFFFF,
                     FLAG_SZ );
    EndFlags();
}

/* ===== Colours ===== */

static void PushColour( void )
{
    int i;

    *(int *)gte.rgb[0] = *(int *)gte.rgb[1];
    *(int *)gte.rgb[1] = *(int *)gte.rgb[2];
    for ( i = 0; i < 3; i++ ) {
        gte.rgb[2][i] = Limit( gte.mac[i] >> 4, 0, 0xFF, FLAG_RED >> i );
    }
    gte.rgb[2][3] = gte.rgbc[3];
}

// the light on normal i, in IR
static void Light( int i )
{
    unsigned flag;

    Gte_MvmvaVector( GTE_LIGHT, i, GTE_NONE, 12, 1 );
    flag = gte.flag;
    Gte_Mvmva( GTE_COLOR, gte.ir, GTE_BK, 12, 1 );
    gte.flag |= flag;
}

// from base (a colour with 16 bits of fraction) towards the far colour, by IR0
static void Cue( const int base[3] )
{
    int i;

    for ( i = 0; i < 3; i++ ) {
        long long away = Check44( i, (long long)gte.farColor[i] * 4096 - base[i] ) >> 12;
        int       step = Limit( (int)away, -0x8000, 0x7FFF, FLAG_IR1 >> i );

        SetMac( i, Check44( i, (long long)step * gte.ir0 + base[i] ), 12 );
    }
}

static void EndColour( int lm )
{
    int i;

    for ( i = 0; i < 3; i++ ) {
        SetIr( i, lm );
    }
    PushColour();
    EndFlags();
}

void Gte_Ncs( int i )
{
    Light( i );
    EndColour( 1 );
}

void Gte_Nccs( int i )
{
    int j;

    Light( i );
    for ( j = 0; j < 3; j++ ) {
        SetMac( j, ( gte.rgbc[j] * gte.ir[j] ) << 4, 12 );
    }
    EndColour( 1 );
}

void Gte_Ncds( int i )
{
    int base[3], j;

    Light( i );
    for ( j = 0; j < 3; j++ ) {
        base[j] = ( gte.rgbc[j] * gte.ir[j] ) << 4;
    }
    Cue( base );
    EndColour( 1 );
}

void Gte_Dpcs( void )
{
    int base[3], j;

    gte.flag = 0;
    for ( j = 0; j < 3; j++ ) {
        base[j] = gte.rgbc[j] << 16;
    }
    Cue( base );
    EndColour( 0 );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, gte );
STATE_OUT( "of what only the port draws", gteNotes );
