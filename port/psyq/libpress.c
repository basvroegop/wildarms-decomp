// libpress.c -- libpress: the pictures of films, from packed bits to colours
//
// Two steps, as on the console. DecDCTvlc unpacks a frame's bits to the codes the decoder chip (MDEC) reads: for every
// block of 8 x 8 dots the average, then pairs of a run of zeros and a value, with the variable-length codes of the
// MPEG-1 standard. port/sys/filmtwins.c compares that step with the original, code for code. DecDCTin and DecDCTout
// are the chip: they turn the codes into dots after its public descriptions. The chip works beside the program and
// calls back when a strip of dots is done; here the strip is done when DecDCTout returns, and it has called back
// itself.
#include <sys/types.h>
#include <libetc.h>
#include <libpress.h>
#include "port.h"
#include "film.h"

#define CODES_ID            0x3800          // the chip's command, the high half of its first word
#define BLOCK_END           0xFE00
#define PICTURE_END         0x1FF           // where a block's average would be
#define END_CODES           65              // the library writes that many, so that the chip finds an end in any case

// the first word of a frame's codes, DecDCTin's modes put in
#define CODES_16_BIT        0x08000000
#define CODES_BIT_15        0x02000000      // 16 bits: set the highest

/* ===== Unpacking: variable-length codes (ISO/IEC 11172-2, table B.5) ===== */

// Followed by a bit for the sign. The lengths count without it.
static const struct { u_char length, code, run, level; } codes[] = {
    { 2, 0x3, 0, 1 }, { 3, 0x3, 1, 1 }, { 4, 0x4, 0, 2 }, { 4, 0x5, 2, 1 }, { 5, 0x5, 0, 3 }, { 5, 0x7, 3, 1 },
    { 5, 0x6, 4, 1 }, { 6, 0x6, 1, 2 }, { 6, 0x7, 5, 1 }, { 6, 0x5, 6, 1 }, { 6, 0x4, 7, 1 }, { 7, 0x6, 0, 4 },
    { 7, 0x4, 2, 2 }, { 7, 0x7, 8, 1 }, { 7, 0x5, 9, 1 }, { 8, 0x26, 0, 5 }, { 8, 0x21, 0, 6 }, { 8, 0x25, 1, 3 },
    { 8, 0x24, 3, 2 }, { 8, 0x27, 10, 1 }, { 8, 0x23, 11, 1 }, { 8, 0x22, 12, 1 }, { 8, 0x20, 13, 1 },
    { 10, 0xA, 0, 7 }, { 10, 0xC, 1, 4 }, { 10, 0xB, 2, 3 }, { 10, 0xF, 4, 2 }, { 10, 0x9, 5, 2 }, { 10, 0xE, 14, 1 },
    { 10, 0xD, 15, 1 }, { 10, 0x8, 16, 1 },
    { 12, 0x1D, 0, 8 }, { 12, 0x18, 0, 9 }, { 12, 0x13, 0, 10 }, { 12, 0x10, 0, 11 }, { 12, 0x1B, 1, 5 },
    { 12, 0x14, 2, 4 }, { 12, 0x1C, 3, 3 }, { 12, 0x12, 4, 3 }, { 12, 0x1E, 6, 2 }, { 12, 0x15, 7, 2 },
    { 12, 0x11, 8, 2 }, { 12, 0x1F, 17, 1 }, { 12, 0x1A, 18, 1 }, { 12, 0x19, 19, 1 }, { 12, 0x17, 20, 1 },
    { 12, 0x16, 21, 1 },
    { 13, 0x1A, 0, 12 }, { 13, 0x19, 0, 13 }, { 13, 0x18, 0, 14 }, { 13, 0x17, 0, 15 }, { 13, 0x16, 1, 6 },
    { 13, 0x15, 1, 7 }, { 13, 0x14, 2, 5 }, { 13, 0x13, 3, 4 }, { 13, 0x12, 5, 3 }, { 13, 0x11, 9, 2 },
    { 13, 0x10, 10, 2 }, { 13, 0x1F, 22, 1 }, { 13, 0x1E, 23, 1 }, { 13, 0x1D, 24, 1 }, { 13, 0x1C, 25, 1 },
    { 13, 0x1B, 26, 1 },
    { 14, 0x1F, 0, 16 }, { 14, 0x1E, 0, 17 }, { 14, 0x1D, 0, 18 }, { 14, 0x1C, 0, 19 }, { 14, 0x1B, 0, 20 },
    { 14, 0x1A, 0, 21 }, { 14, 0x19, 0, 22 }, { 14, 0x18, 0, 23 }, { 14, 0x17, 0, 24 }, { 14, 0x16, 0, 25 },
    { 14, 0x15, 0, 26 }, { 14, 0x14, 0, 27 }, { 14, 0x13, 0, 28 }, { 14, 0x12, 0, 29 }, { 14, 0x11, 0, 30 },
    { 14, 0x10, 0, 31 },
    { 15, 0x18, 0, 32 }, { 15, 0x17, 0, 33 }, { 15, 0x16, 0, 34 }, { 15, 0x15, 0, 35 }, { 15, 0x14, 0, 36 },
    { 15, 0x13, 0, 37 }, { 15, 0x12, 0, 38 }, { 15, 0x11, 0, 39 }, { 15, 0x10, 0, 40 }, { 15, 0x1F, 1, 8 },
    { 15, 0x1E, 1, 9 }, { 15, 0x1D, 1, 10 }, { 15, 0x1C, 1, 11 }, { 15, 0x1B, 1, 12 }, { 15, 0x1A, 1, 13 },
    { 15, 0x19, 1, 14 },
    { 16, 0x13, 1, 15 }, { 16, 0x12, 1, 16 }, { 16, 0x11, 1, 17 }, { 16, 0x10, 1, 18 }, { 16, 0x14, 6, 3 },
    { 16, 0x1A, 11, 2 }, { 16, 0x19, 12, 2 }, { 16, 0x18, 13, 2 }, { 16, 0x17, 14, 2 }, { 16, 0x16, 15, 2 },
    { 16, 0x15, 16, 2 }, { 16, 0x1F, 27, 1 }, { 16, 0x1E, 28, 1 }, { 16, 0x1D, 29, 1 }, { 16, 0x1C, 30, 1 },
    { 16, 0x1B, 31, 1 },
};
#define ESCAPE_LENGTH       6               // 000001: the next 16 bits are the chip's code itself
#define ESCAPE_CODE         0x1
#define END_LENGTH          2               // 10: the end of the block
#define END_CODE            0x2

// What the next bits mean, by their number: the codes longer than 8 bits all start with six zeros.
typedef struct {
    u_char  length;                         // 0: no code at all
    u_char  run, level;                     // level 0: an escape or the end of the block
} meaning_t;
static meaning_t    shortCodes[1 << 8], longCodes[1 << 10];

static void AddCode( int length, int code, int run, int level )
{
    int         wide = length > 8 ? 16 : 8, i;
    meaning_t   *table = length > 8 ? longCodes : shortCodes;

    for ( i = code << ( wide - length ); i < ( code + 1 ) << ( wide - length ); i++ ) {
        table[i].length = length;
        table[i].run = run;
        table[i].level = level;
    }
}

static void MakeCodes( void )
{
    int i;

    AddCode( ESCAPE_LENGTH, ESCAPE_CODE, 1, 0 );
    AddCode( END_LENGTH, END_CODE, 0, 0 );
    for ( i = 0; i < (int)( sizeof( codes ) / sizeof( codes[0] ) ); i++ ) {
        AddCode( codes[i].length, codes[i].code, codes[i].run, codes[i].level );
    }
}

// The bits come in 16s, the highest first. The next one is the highest of window; 17 or more are always there.
typedef struct {
    const u_short   *next;
    u_long          window;
    int             have;
} bits_t;

static void SkipBits( bits_t *bits, int count )
{
    bits->window <<= count;
    bits->have -= count;
    while ( bits->have <= 16 ) {            // twice when the longest code took the last one
        bits->window |= (u_long)*bits->next++ << ( 16 - bits->have );
        bits->have += 16;
    }
}

// bs: the number of words it unpacks to, the chip's command, the scale of the frame, the version, then the bits.
int DecDCTvlc( u_long *bs, u_long *buf )
{
    const u_short   *head = (const u_short *)bs;
    u_short         *to = (u_short *)buf;
    u_long          scale = head[2] << 10;
    unsigned        started = Clock_Microseconds();
    bits_t          bits = { head + 4, 0, 0 };
    int             i;

    if ( shortCodes[0xFF].length == 0 ) {
        MakeCodes();
    }
    if ( head[3] != 2 ) {
        Port_Stop( "DecDCTvlc: a film of version %d; the game's have 2", head[3] );
    }
    *to++ = head[0];
    *to++ = CODES_ID;
    bits.window = (u_long)bits.next[0] << 16 | bits.next[1];
    bits.next += 2;
    bits.have = 32;
    while ( bits.window >> 22 != PICTURE_END ) {
        *to++ = scale | bits.window >> 22;                  // the block's average
        SkipBits( &bits, 10 );
        for ( ;; ) {
            u_long          next = bits.window >> 16;
            const meaning_t *code = next < 1 << 10 ? &longCodes[next] : &shortCodes[next >> 8];

            if ( code->length == 0 ) {
                Log_Always( "DecDCTvlc: bits that are no code; the rest of the picture is left out" );
                goto done;
            }
            if ( code->level ) {
                int negative = bits.window >> ( 31 - code->length ) & 1;

                *to++ = code->run << 10 | ( ( negative ? -code->level : code->level ) & 0x3FF );
                SkipBits( &bits, code->length + 1 );
            } else if ( code->length == ESCAPE_LENGTH ) {
                SkipBits( &bits, ESCAPE_LENGTH );
                *to++ = bits.window >> 16;
                SkipBits( &bits, 16 );
            } else {
                *to++ = BLOCK_END;
                SkipBits( &bits, END_LENGTH );
                break;
            }
        }
    }
done:
    for ( i = 0; i < END_CODES; i++ ) {
        *to++ = BLOCK_END;
    }
    Film_AddTime( Clock_Microseconds() - started );
    return 0;
}

/* ===== The chip: from codes to dots ===== */

#define SIDE                8
#define DOTS                ( SIDE * SIDE )

static const u_char zigzag[DOTS] = {        // where the values of a block go, one after another
     0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63
};

// How coarse each value is, in the order of the zigzag: the MPEG-1 standard's for whole pictures, but 2 for the
// average. The library gives the chip the same for brightness and for colour.
const u_char pressScales[DOTS] = {
     2, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83
};

// The cosines, 0x10000 times half their size, as the library gives them to the chip: row u, dot x:
// cos( ( 2x + 1 ) u pi / 16 ), and 1 / sqrt( 2 ) for u 0.
const short pressCosines[DOTS] = {
    23170,  23170,  23170,  23170,  23170,  23170,  23170,  23170,
    32138,  27245,  18204,   6392,  -6393, -18205, -27246, -32139,
    30273,  12539, -12540, -30274, -30274, -12540,  12539,  30273,
    27245,  -6393, -32139, -18205,  18204,  32138,   6392, -27246,
    23170, -23171, -23171,  23170,  23170, -23171, -23171,  23170,
    18204, -32139,   6392,  27245, -27246,  -6393,  32138, -18205,
    12539, -30274,  30273, -12540, -12540,  30273, -30274,  12539,
     6392, -18205,  27245, -32139,  32138, -27246,  18204,  -6393
};

static const u_short    *codesAt, *codesEnd;
static int              bytesPerDot, highBit;
static void             (*outCallback)( void );

// The next code; behind the last there are only ends.
static int NextCode( void )
{
    return codesAt < codesEnd ? *codesAt++ : BLOCK_END;
}

static int Signed10( int code )
{
    return ( code & 0x3FF ) - ( ( code & 0x200 ) << 1 );
}

// The values of the next block; whether there was one.
static int ReadBlock( int *values )
{
    int i, code, at = 0, scale, value;

    for ( i = 0; i < DOTS; i++ ) {
        values[i] = 0;
    }
    do {
        code = NextCode();
    } while ( code == BLOCK_END && codesAt < codesEnd );
    if ( code == BLOCK_END ) {
        return 0;
    }
    scale = code >> 10;
    value = Signed10( code ) * pressScales[0];
    while ( at < DOTS ) {
        values[scale ? zigzag[at] : at] = value > 0x3FF ? 0x3FF : value < -0x400 ? -0x400 : value;
        code = NextCode();
        at += ( code >> 10 ) + 1;                           // an end goes past the last
        if ( at < DOTS ) {
            value = scale ? ( Signed10( code ) * pressScales[at] * scale + 4 ) >> 3 : Signed10( code ) * 2;
        }
    }
    return 1;
}

// One direction of the transform: the columns of from become the rows of to.
static void Transform( const int *from, int *to )
{
    int x, column, u;

    for ( column = 0; column < SIDE; column++ ) {
        for ( x = 0; x < SIDE; x++ ) {
            int sum = 0;

            for ( u = 0; u < SIDE; u++ ) {
                sum += from[u * SIDE + column] * ( pressCosines[u * SIDE + x] / 8 );
            }
            to[column * SIDE + x] = ( sum + 0xFFF ) >> 13;
        }
    }
}

static int Limited( int value )
{
    return value > 127 ? 127 : value < -128 ? -128 : value;
}

static void DecodeBlock( int *dots )
{
    int values[DOTS], between[DOTS], i;

    if ( !ReadBlock( values ) ) {
        for ( i = 0; i < DOTS; i++ ) {
            dots[i] = 0;
        }
        return;
    }
    Transform( values, between );
    Transform( between, dots );
    for ( i = 0; i < DOTS; i++ ) {
        dots[i] = Limited( dots[i] );
    }
}

// 16 x 16 dots: a block for red and one for blue, a dot for every two by two, then four for the brightness.
static void DecodeSquare( u_char *to )
{
    int red[DOTS], blue[DOTS], bright[4][DOTS];
    int x, y, i;

    DecodeBlock( red );
    DecodeBlock( blue );
    for ( i = 0; i < 4; i++ ) {
        DecodeBlock( bright[i] );
    }
    for ( y = 0; y < 2 * SIDE; y++ ) {
        for ( x = 0; x < 2 * SIDE; x++, to += bytesPerDot ) {
            int at = y / 2 * SIDE + x / 2;
            int light = bright[y / SIDE * 2 + x / SIDE][y % SIDE * SIDE + x % SIDE];
            // 1.402, 0.3437, 0.7143 and 1.772 times 65536
            int r = Limited( light + ( ( 91881 * red[at] + 0x8000 ) >> 16 ) ) + 128;
            int g = Limited( light + ( ( -22525 * blue[at] - 46812 * red[at] + 0x8000 ) >> 16 ) ) + 128;
            int b = Limited( light + ( ( 116130 * blue[at] + 0x8000 ) >> 16 ) ) + 128;

            if ( bytesPerDot == 3 ) {
                to[0] = r;
                to[1] = g;
                to[2] = b;
            } else {
                *(u_short *)to = r >> 3 | g >> 3 << 5 | b >> 3 << 10 | highBit;
            }
        }
    }
}

/* ===== The library's functions ===== */

// mode 0 also takes the interrupts new, and its callbacks away.
void DecDCTReset( int mode )
{
    Log_Print( LOG_CD, "DecDCTReset( %d )", mode );
    if ( mode == 0 ) {
        ResetCallback();
    }
    outCallback = 0;
    codesAt = codesEnd = 0;
}

int DecDCToutCallback( void (*func)() )
{
    int before = (int)outCallback;

    outCallback = func;
    return before;
}

// mode: 1: 24 bits a dot, else 16; 2: with their highest bit set
void DecDCTin( u_long *buf, int mode )
{
    buf[0] = mode & 1 ? buf[0] & ~CODES_16_BIT : buf[0] | CODES_16_BIT;
    buf[0] = mode & 2 ? buf[0] | CODES_BIT_15 : buf[0] & ~CODES_BIT_15;
    bytesPerDot = mode & 1 ? 3 : 2;
    highBit = mode & 2 ? 0x8000 : 0;
    codesAt = (const u_short *)&buf[1];
    codesEnd = codesAt + ( buf[0] & 0xFFFF ) * 2;
    Film_DecodeFrame();
}

// The next size words of dots, in squares of 16 x 16. The callback asks for the next strip before it takes this one, so
// a call from within it only leaves its wish here.
void DecDCTout( u_long *buf, int size )
{
    static u_long   *wanted;
    static int      wantedSize, busy;

    wanted = buf;
    wantedSize = size;
    if ( busy ) {
        return;
    }
    busy = 1;
    while ( wanted ) {
        u_char      *to = (u_char *)wanted, *end = to + wantedSize * 4;
        const int   bytes = 4 * DOTS * bytesPerDot;
        unsigned    started = Clock_Microseconds();

        for ( ; to + bytes <= end; to += bytes ) {
            DecodeSquare( to );
        }
        Film_AddTime( Clock_Microseconds() - started );
        wanted = 0;
        if ( outCallback ) {
            outCallback();
        }
    }
    busy = 0;
}
