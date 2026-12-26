// draw.c -- draw.h: shapes by how far a dot is from their edge, letters out of a font by stb_truetype
//
// The font has the letters of Latin, Greek and Cyrillic. Names of folders can have any others: those come from GNU Unifont, dots of 16 x 16, plain but for every
// language there is (letters.xz; port/setup/letters.py makes it).
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "draw.h"
#include "system.h"
#include "layer.h"

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "stb_truetype.h"
#pragma clang diagnostic pop

#define MOST_LETTERS    2048                    // kept; a power of 2
#define ALL_LETTERS     65536                   // that letters.xz has, or could have

typedef struct {
    int             code, high;                 // the letter, and the height of the font in dots; 0: free
    int             x, y, w, h;                 // from the pen
    float           wide;                       // so far goes the pen
    unsigned char   *dots;
} letter_t;

static unsigned         *canvas;
static int              canvasW, canvasH, clipL, clipT, clipR, clipB;
static float            scale;
static stbtt_fontinfo   font;
static letter_t         letters[MOST_LETTERS];
static unsigned char    *packedOthers;          // as it is in the file, until one is wanted
static unsigned         packedSize;
static unsigned char    *others;                // for each of ALL_LETTERS how wide it is, 0, 1 or 2 times 8 dots; then their dots, one after another
static unsigned         othersSize, *otherAt;

/* ===== Shapes ===== */

static void Mix( unsigned *dot, int colour, float much )
{
    unsigned a = *dot, b = colour, part = much >= 1 ? 256 : (unsigned)( much * 256 );

    if ( part ) {
        *dot = ( ( ( a & 0xFF00FF ) * ( 256 - part ) + ( b & 0xFF00FF ) * part ) >> 8 & 0xFF00FF )
               | ( ( ( a & 0xFF00 ) * ( 256 - part ) + ( b & 0xFF00 ) * part ) >> 8 & 0xFF00 );
    }
}

typedef struct {
    float   x, y, halfW, halfH, round;          // the middle; or for a line:
    float   x2, y2;
    float   thick;                              // of the edge that is drawn; 0: all of it
    int     isLine;
} shape_t;

// How far a dot is outside of the shape; less than 0: within
static float Distance( const shape_t *of, float x, float y )
{
    float d;

    if ( of->isLine ) {
        float   dx = of->x2 - of->x, dy = of->y2 - of->y, length = dx * dx + dy * dy, at = length ? ( ( x - of->x ) * dx + ( y - of->y ) * dy ) / length : 0;

        at = at < 0 ? 0 : at > 1 ? 1 : at;
        return hypotf( x - of->x - at * dx, y - of->y - at * dy ) - of->thick / 2;
    } else {
        float   dx = fabsf( x - of->x ) - of->halfW + of->round, dy = fabsf( y - of->y ) - of->halfH + of->round;

        d = hypotf( dx > 0 ? dx : 0, dy > 0 ? dy : 0 ) + fminf( fmaxf( dx, dy ), 0 ) - of->round;
    }
    return of->thick ? fmaxf( d, -d - of->thick ) : d;
}

static void Fill( const shape_t *of, float l, float t, float r, float b, int colour )
{
    int x, y, left = fmaxf( floorf( l ) - 1, clipL ), top = fmaxf( floorf( t ) - 1, clipT ), right = fminf( ceilf( r ) + 1, clipR ), bottom = fminf( ceilf( b ) + 1, clipB );

    for ( y = top; y < bottom; y++ ) {
        unsigned *line = canvas + (size_t)y * canvasW;

        for ( x = left; x < right; x++ ) {
            float d = 0.5f - Distance( of, x + 0.5f, y + 0.5f );

            if ( d > 0 ) {
                Mix( line + x, colour, d );
            }
        }
    }
}

void Draw_Begin( unsigned *pixels, int width, int height, float dots )
{
    canvas = pixels;
    canvasW = width;
    canvasH = height;
    scale = dots;
    Draw_Clip( 0, 0, 0, 0 );
}

void Draw_Clip( float x, float y, float w, float h )
{
    clipL = w ? fmaxf( x * scale, 0 ) : 0;
    clipT = w ? fmaxf( y * scale, 0 ) : 0;
    clipR = w ? fminf( ( x + w ) * scale, canvasW ) : canvasW;
    clipB = w ? fminf( ( y + h ) * scale, canvasH ) : canvasH;
}

static void Rounded( float x, float y, float w, float h, float round, float thick, int colour )
{
    // whole dots, so that straight edges are sharp
    float   l = roundf( x * scale ), t = roundf( y * scale ), r = roundf( ( x + w ) * scale ), b = roundf( ( y + h ) * scale );
    shape_t shape = { ( l + r ) / 2, ( t + b ) / 2, ( r - l ) / 2, ( b - t ) / 2, fminf( round * scale, fminf( r - l, b - t ) / 2 ), 0, 0, thick * scale, 0 };

    Fill( &shape, l, t, r, b, colour );
}

void Draw_Box( float x, float y, float w, float h, float round, int colour )
{
    Rounded( x, y, w, h, round, 0, colour );
}

void Draw_Frame( float x, float y, float w, float h, float round, float thick, int colour )
{
    Rounded( x, y, w, h, round, thick, colour );
}

void Draw_Line( float x1, float y1, float x2, float y2, float thick, int colour )
{
    shape_t shape = { x1 * scale, y1 * scale, 0, 0, 0, x2 * scale, y2 * scale, thick * scale, 1 };
    float   more = shape.thick / 2;

    Fill( &shape, fminf( shape.x, shape.x2 ) - more, fminf( shape.y, shape.y2 ) - more, fmaxf( shape.x, shape.x2 ) + more, fmaxf( shape.y, shape.y2 ) + more, colour );
}

void Draw_Ring( float x, float y, float radius, float thick, int colour )
{
    float   r = radius * scale;
    shape_t shape = { x * scale, y * scale, r, r, r, 0, 0, thick * scale, 0 };

    Fill( &shape, shape.x - r, shape.y - r, shape.x + r, shape.y + r, colour );
}

void Draw_Shade( int colour, int percent )
{
    int i;

    for ( i = 0; i < canvasW * canvasH; i++ ) {
        Mix( canvas + i, colour, percent / 100.0f );
    }
}

/* ===== Letters ===== */

static unsigned char *ReadFile( const char *folder, const char *name, unsigned *length )
{
    char            path[PATH_MOST];
    long long       size = 0;
    file_t          *file;
    unsigned char   *bytes;

    snprintf( path, sizeof( path ), "%s/%s", folder, name );
    if ( System_Look( path, &size ) != THERE_FILE || size < 1 || size > 0x2000000 || !( file = System_Open( path, 0, 0 ) ) ) {
        return NULL;
    }
    bytes = malloc( size );
    if ( System_Read( file, bytes, size ) != size ) {
        free( bytes );
        bytes = NULL;
    }
    System_Close( file );
    *length = size;
    return bytes;
}

int Draw_Load( const char *folder )
{
    unsigned        size;
    unsigned char   *bytes = ReadFile( folder, "font.ttf", &size );

    packedOthers = ReadFile( folder, "letters.xz", &packedSize );
    return bytes && packedOthers && stbtt_InitFont( &font, bytes, stbtt_GetFontOffsetForIndex( bytes, 0 ) );
}

static void UnpackOthers( void )
{
    const unsigned char *at = packedOthers;
    unxz_t              *of = Unxz_Open();
    unsigned            i, place = ALL_LETTERS;
    int                 n;

    while ( ( n = Unxz_Next( of, &at, packedOthers + packedSize ) ) > 0 ) {
    }
    others = Unxz_Bytes( of, &othersSize );
    Unxz_Close( of, 1 );
    free( packedOthers );
    packedOthers = NULL;
    otherAt = calloc( ALL_LETTERS, sizeof( *otherAt ) );
    for ( i = 0; !n && othersSize > ALL_LETTERS && i < ALL_LETTERS; i++ ) {
        otherAt[i] = place;
        place += others[i] * 16;
        if ( place > othersSize || others[i] > 2 ) {
            others[i] = 0;
            break;
        }
    }
}

// A letter of 8 or 16 x 16 dots, as large as those of the font. Each of our dots takes the middle of what lies under it.
static void MakeOther( letter_t *to )
{
    int wide, x, y, sx, sy, step = 4;

    if ( packedOthers ) {
        UnpackOthers();
    }
    wide = others && to->code < ALL_LETTERS && otherAt[to->code] ? others[to->code] : 0;
    to->w = to->high * wide / 2;
    to->h = to->high;
    to->y = -to->high * 7 / 8;
    to->x = 0;
    to->wide = wide ? to->w : to->high / 2;
    if ( !wide ) {                                          // nobody knows it: a frame
        to->w = to->high / 2 - 1;
        to->h = to->high * 3 / 4;
        to->y = -to->h;
    }
    to->dots = calloc( to->w * to->h + 1, 1 );
    for ( y = 0; y < to->h; y++ ) {
        for ( x = 0; x < to->w; x++ ) {
            int sum = 0;

            for ( sy = 0; wide && sy < step; sy++ ) {
                for ( sx = 0; sx < step; sx++ ) {
                    int                 column = ( x * step + sx ) * wide * 8 / ( to->w * step ), row = ( y * step + sy ) * 16 / ( to->h * step );
                    const unsigned char *line = others + otherAt[to->code] + row * wide;

                    sum += line[column >> 3] >> ( 7 - ( column & 7 ) ) & 1;
                }
            }
            to->dots[y * to->w + x] = wide ? sum * 255 / ( step * step ) : x == 0 || y == 0 || x == to->w - 1 || y == to->h - 1 ? 160 : 0;
        }
    }
}

static const letter_t *Letter( int code, float size )
{
    int         high = roundf( size * scale ), i, tries;
    letter_t    *to;

    if ( high < 1 ) {
        high = 1;
    }
    i = ( code * 31 + high * 1009 ) & ( MOST_LETTERS - 1 );
    for ( tries = 0; tries < 16 && letters[i].high && ( letters[i].code != code || letters[i].high != high ); tries++ ) {
        i = ( i + 1 ) & ( MOST_LETTERS - 1 );
    }
    to = letters + i;
    if ( to->high && ( to->code != code || to->high != high ) ) {
        free( to->dots );                                   // there are too many: the last one looked at goes
        to->high = 0;
    }
    if ( !to->high ) {
        int     index = stbtt_FindGlyphIndex( &font, code ), advance, bearing;
        float   big = stbtt_ScaleForMappingEmToPixels( &font, high );

        to->code = code;
        to->high = high;
        if ( index ) {
            stbtt_GetGlyphHMetrics( &font, index, &advance, &bearing );
            to->dots = stbtt_GetGlyphBitmap( &font, big, big, index, &to->w, &to->h, &to->x, &to->y );
            to->wide = advance * big;
        } else {
            MakeOther( to );
        }
    }
    return to;
}

// The next letter of a text in UTF-8. What is none counts as a letter of its own that nobody knows.
static int Next( const char **text )
{
    const unsigned char *p = (const unsigned char *)*text;
    int                 more = *p >= 0xF0 ? 3 : *p >= 0xE0 ? 2 : *p >= 0xC0 ? 1 : 0, code = more ? *p & ( 0x3F >> more ) : *p, i;

    for ( i = 1; i <= more; i++ ) {
        if ( ( p[i] & 0xC0 ) != 0x80 ) {
            *text += i;
            return 0xFFFD;
        }
        code = code << 6 | ( p[i] & 0x3F );
    }
    *text += more + 1;
    return *p >= 0x80 && *p < 0xC0 ? 0xFFFD : code < 0x20 ? 0xFFFD : code;
}

static float WidthTo( float size, const char *text, const char *end )
{
    float wide = 0;

    while ( *text && text < end ) {
        wide += Letter( Next( &text ), size )->wide;
    }
    return wide / scale;
}

float Draw_Width( float size, const char *text )
{
    return WidthTo( size, text, text + strlen( text ) );
}

static float TextTo( float x, float y, float size, int colour, const char *text, const char *end )
{
    float   pen = x * scale;
    int     base = roundf( ( y + size * 1.05f ) * scale );

    while ( *text && text < end ) {
        const letter_t  *letter = Letter( Next( &text ), size );
        int             left = roundf( pen ) + letter->x, top = base + letter->y, i, j;

        for ( j = top < clipT ? clipT - top : 0; j < letter->h && top + j < clipB; j++ ) {
            for ( i = left < clipL ? clipL - left : 0; i < letter->w && left + i < clipR; i++ ) {
                int much = letter->dots[j * letter->w + i];

                if ( much ) {
                    Mix( canvas + (size_t)( top + j ) * canvasW + left + i, colour, much / 255.0f );
                }
            }
        }
        pen += letter->wide;
    }
    return pen / scale;
}

float Draw_Text( float x, float y, float size, int colour, const char *text )
{
    return TextTo( x, y, size, colour, text, text + strlen( text ) );
}

void Draw_Path( float x, float y, float w, float size, int colour, const char *path )
{
    static const char   dots[] = "\xE2\x80\xA6";
    const char          *end = path + strlen( path ), *head = path, *tail = end;
    float               room = w - Draw_Width( size, dots ), used = 0;

    if ( Draw_Width( size, path ) <= w ) {
        Draw_Text( x, y, size, colour, path );
        return;
    }
    // a third for how it begins, the rest for how it ends, which says more
    while ( head < end ) {
        const char  *next = head;
        float       wide;

        Next( &next );
        wide = WidthTo( size, head, next );
        if ( used + wide > room / 3 ) {
            break;
        }
        used += wide;
        head = next;
    }
    while ( tail > head ) {
        const char  *before = tail - 1;
        float       wide;

        while ( before > head && ( *before & 0xC0 ) == 0x80 ) {
            before--;
        }
        wide = WidthTo( size, before, tail );
        if ( used + wide > room ) {
            break;
        }
        used += wide;
        tail = before;
    }
    x = TextTo( x, y, size, colour, path, head );
    x = Draw_Text( x, y, size, colour, dots );
    Draw_Text( x, y, size, colour, tail );
}

float Draw_Lines( float x, float y, float w, float size, int colour, const char *text )
{
    float top = y;

    while ( *text ) {
        const char  *end = text, *good = NULL, *p = text;
        float       wide = 0;

        // up to the last blank that fits; a word that is longer than a line, a path for one, is cut
        while ( *p && *p != '\n' ) {
            const char *next = p;

            wide += Letter( Next( &next ), size )->wide / scale;
            if ( wide > w && p > text ) {
                break;
            }
            if ( *p == ' ' ) {
                good = p;
            }
            p = next;
        }
        end = !*p || *p == '\n' ? p : good ? good : p;
        if ( colour >= 0 ) {
            TextTo( x, y, size, colour, text, end );
        }
        y += size * LINE_HIGH;
        text = end;
        while ( *text == ' ' && end != p ) {
            text++;
        }
        text += *text == '\n' && ( !*p || end == p );
    }
    return y - top;
}
