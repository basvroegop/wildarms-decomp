// soundfile.c -- reads files with sound, for a mod that brings its own music (music.h): Ogg Vorbis and WAV
//
// These files come from strangers, so nothing in them is believed: every number is looked at before it is used, and the reader of Ogg Vorbis
// (port/stb/, not ours) works in one block of memory of a fixed size, whatever a file wants of it. The tags of such a file are read here:
// a picture of an album in them may be larger than that block.
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STB_VORBIS_HEADER_ONLY
#include "../stb/stb_vorbis.c"
#include "modfiles.h"
#include "soundfile.h"

#define VORBIS_BYTES    ( 1 << 20 )             // an ordinary file takes a fifth of it
#define MOST_IN_MEMORY  ( 64 << 20 )            // of a file that is packed in a .zip. Three of them can be open at a time
#define MOST_FRAMES     0x40000000              // six hours of the usual kind
#define LOWEST_RATE     4000
#define HIGHEST_RATE    192000
#define FRAMES_AT_ONCE  1024

// Where the bytes come from: a file, a part of one (a .zip that has not packed it), or memory (what was packed in one).
typedef struct {
    modFile_t       of;
    long            at;                         // the next byte
} input_t;

struct soundFile_s {
    soundInfo_t     info;
    input_t         in;
    stb_vorbis      *vorbis;                    // NULL: a WAV file
    char            *block;
    int             next;                       // the frame that comes next without looking for it
    long            data;                       // WAV: where the samples begin
    int             bytes, isFloat;             // a sample's
};

static size_t Read( input_t *from, void *to, size_t size )
{
    size_t left = from->at < (long)from->of.size ? from->of.size - from->at : 0;

    size = size < left ? size : left;
    if ( from->of.bytes ) {
        memcpy( to, from->of.bytes + from->at, size );
    } else {
        size = fread( to, 1, size, from->of.file );
    }
    from->at += size;
    return size;
}

// 0: it is there.
static int GoTo( input_t *in, long at )
{
    if ( at < 0 || at > (long)in->of.size || ( in->of.file && fseek( in->of.file, in->of.from + at, SEEK_SET ) ) ) {
        return -1;
    }
    in->at = at;
    return 0;
}

static soundFile_t *Refuse( soundFile_t *of, char *wrong, unsigned size, const char *format, ... )
{
    va_list args;

    va_start( args, format );
    vsnprintf( wrong, size, format, args );
    va_end( args );
    SoundFile_Close( of );
    return NULL;
}

static unsigned Number( const unsigned char *at, int bytes )
{
    unsigned value = 0;

    while ( bytes-- ) {
        value = value << 8 | at[bytes];
    }
    return value;
}

// Where it repeats, if that makes sense in this file.
static void SetLoop( soundInfo_t *of, unsigned from, unsigned to )
{
    if ( to > (unsigned)of->frames ) {
        to = of->frames;
    }
    if ( from < to ) {
        of->from = from;
        of->to = to;
    }
}

/* ===== The tags of an Ogg file ===== */

#define PAGE_HEAD       27
#define MOST_TAGS       1000
#define TAG_LETTERS     64                      // of those that are looked for

// The bytes of a file's packets one after another, without the heads of the pages that they lie in.
typedef struct {
    input_t         *file;
    unsigned char   sizes[255];                 // of the page's segments
    int             count, at;
    int             left;                       // of the segment
    int             ends;                       // the packet ends with it
    int             isOver;
} packets_t;

static void NextSegment( packets_t *p )
{
    unsigned char head[PAGE_HEAD];

    while ( p->at == p->count ) {
        if ( Read( p->file, head, sizeof( head ) ) != sizeof( head ) || memcmp( head, "OggS", 4 )
             || Read( p->file, p->sizes, head[26] ) != head[26] ) {
            p->isOver = 1;
            return;
        }
        p->count = head[26];
        p->at = 0;
    }
    p->left = p->sizes[p->at++];
    p->ends = p->left < 255;
}

// So many bytes of the packet; only the first ones go to "to". 0: it ends before.
static int Take( packets_t *p, unsigned count, char *to, unsigned room )
{
    while ( count ) {
        unsigned n;

        while ( !p->left && !p->isOver ) {
            if ( p->ends ) {
                return 0;
            }
            NextSegment( p );
        }
        if ( p->isOver ) {
            return 0;
        }
        n = count < (unsigned)p->left ? count : (unsigned)p->left;
        if ( room ) {
            n = n < room ? n : room;
            if ( Read( p->file, to, n ) != n ) {
                return 0;
            }
            to += n;
            room -= n;
        } else if ( GoTo( p->file, p->file->at + n ) ) {
            return 0;
        }
        p->left -= n;
        count -= n;
    }
    return 1;
}

static int TakeNumber( packets_t *p, unsigned *to )
{
    unsigned char bytes[4];

    if ( !Take( p, 4, (char *)bytes, 4 ) ) {
        return 0;
    }
    *to = Number( bytes, 4 );
    return 1;
}

static int IsTag( const char *text, const char *name, unsigned *to )
{
    int             i;
    unsigned long   value;
    char            *end;

    for ( i = 0; name[i]; i++ ) {
        if ( ( text[i] >= 'a' && text[i] <= 'z' ? text[i] - 'a' + 'A' : text[i] ) != name[i] ) {
            return 0;
        }
    }
    if ( text[i] != '=' || text[i + 1] < '0' || text[i + 1] > '9' ) {
        return 0;
    }
    value = strtoul( text + i + 1, &end, 10 );
    *to = value < MOST_FRAMES ? value : MOST_FRAMES;
    return 1;
}

// LOOPSTART and LOOPLENGTH (or LOOPEND), in frames: what the tools of many games write.
static void ReadTags( soundFile_t *of )
{
    packets_t   p = { .file = &of->in };
    char        text[TAG_LETTERS + 1];
    unsigned    length, count = 0, start = 0, size = 0, end = 0, i;

    GoTo( &of->in, 0 );
    // the first packet says what the file is, the second has the tags
    NextSegment( &p );
    while ( !p.isOver && !p.ends ) {
        GoTo( &of->in, of->in.at + p.left );
        NextSegment( &p );
    }
    if ( p.isOver || GoTo( &of->in, of->in.at + p.left ) ) {
        return;
    }
    p.left = p.ends = 0;
    if ( !Take( &p, 7, text, 7 ) || !TakeNumber( &p, &length ) || !Take( &p, length, NULL, 0 ) || !TakeNumber( &p, &count ) ) {
        return;
    }
    for ( i = 0; i < count && i < MOST_TAGS && TakeNumber( &p, &length ); i++ ) {
        memset( text, 0, sizeof( text ) );
        if ( !Take( &p, length, text, TAG_LETTERS ) ) {
            break;
        }
        if ( !IsTag( text, "LOOPSTART", &start ) && !IsTag( text, "LOOPLENGTH", &size ) ) {
            IsTag( text, "LOOPEND", &end );
        }
    }
    if ( size || end ) {
        SetLoop( &of->info, start, size ? start + size : end );
    }
}

/* ===== Ogg Vorbis ===== */

static const char *WrongWith( int error )
{
    switch ( error ) {
    case VORBIS_outofmem:
        return "it wants more memory than any ordinary file";
    case VORBIS_feature_not_supported:
        return "it is of a very old kind";
    case VORBIS_too_many_channels:
        return "it has more than two sides";
    case VORBIS_unexpected_eof:
    case VORBIS_cant_find_last_page:
        return "it ends too early";
    case VORBIS_invalid_first_page:
        return "it is an Ogg file, but not of Vorbis";
    }
    return "it is broken";
}

static soundFile_t *OpenVorbis( soundFile_t *of, char *wrong, unsigned size )
{
    unsigned char       head[64] = "";
    stb_vorbis_info     info;
    unsigned            frames;
    int                 error = 0;

    if ( Read( &of->in, head, sizeof( head ) ) >= 36 && !memcmp( head + 28, "OpusHead", 8 ) ) {
        return Refuse( of, wrong, size, "it is Opus, and only Vorbis can be played" );
    }
    GoTo( &of->in, 0 );
    of->block = malloc( VORBIS_BYTES );
    if ( !of->block ) {
        return Refuse( of, wrong, size, "there is no memory" );
    }
    if ( of->in.of.bytes ) {
        of->vorbis = stb_vorbis_open_memory( of->in.of.bytes, of->in.of.size, &error, &(stb_vorbis_alloc){ of->block, VORBIS_BYTES } );
    } else {
        of->vorbis = stb_vorbis_open_file_section( of->in.of.file, 0, &error, &(stb_vorbis_alloc){ of->block, VORBIS_BYTES }, of->in.of.size );
    }
    if ( !of->vorbis ) {
        return Refuse( of, wrong, size, "%s", WrongWith( error ) );
    }
    info = stb_vorbis_get_info( of->vorbis );
    of->info.rate = info.sample_rate;
    of->info.sides = info.channels;
    of->info.memory = info.setup_memory_required + info.temp_memory_required;
    frames = stb_vorbis_stream_length_in_samples( of->vorbis );
    if ( info.channels < 1 || info.channels > 2 ) {
        return Refuse( of, wrong, size, "it has %d sides, and only one or two can be played", info.channels );
    }
    if ( !frames || frames > MOST_FRAMES ) {
        return Refuse( of, wrong, size, "%s", frames && frames != 0xFFFFFFFF ? "it is too long" : "it ends too early" );
    }
    of->info.frames = frames;
    ReadTags( of );
    of->next = -1;                              // ReadTags has left the file's place somewhere else
    return of;
}

static short Whole( float sample )
{
    sample *= 32768;
    return sample >= 32767 ? 32767 : sample <= -32768 ? -32768 : sample == sample ? lrintf( sample ) : 0;
}

// The next frames. In a broken file stb_vorbis can lose its place, and then says that it has given more than it was asked for.
static int Decode( soundFile_t *of, float **sides, int count )
{
    int got = stb_vorbis_get_samples_float( of->vorbis, of->info.sides, sides, count );

    return got < 0 || got > count ? 0 : got;
}

#define LONGEST_BLOCK   8192

// Not by stb_vorbis_seek: in a broken file that may come out beside what has been read. This goes to the block with the frame, and reads on to it.
static int Find( soundFile_t *of, int at, float **sides )
{
    int from, n;

    if ( !at ) {
        return stb_vorbis_seek_start( of->vorbis );
    }
    if ( !stb_vorbis_seek_frame( of->vorbis, at ) ) {
        return 0;
    }
    from = stb_vorbis_get_sample_offset( of->vorbis );
    if ( from < 0 || from > at || at - from > LONGEST_BLOCK ) {
        return 0;
    }
    for ( ; from < at; from += n ) {
        n = at - from < FRAMES_AT_ONCE ? at - from : FRAMES_AT_ONCE;
        n = Decode( of, sides, n );
        if ( n <= 0 ) {
            return 0;
        }
    }
    return 1;
}

static int ReadVorbis( soundFile_t *of, int at, short *to, int count )
{
    float   side[2][FRAMES_AT_ONCE], *sides[2] = { side[0], side[1] };
    int     got, i;

    if ( at != of->next && !Find( of, at, sides ) ) {
        return 0;
    }
    got = Decode( of, sides, count );
    for ( i = 0; i < got; i++ ) {
        *to++ = Whole( side[0][i] );
        *to++ = Whole( side[of->info.sides - 1][i] );
    }
    return got;
}

/* ===== WAV ===== */

#define WAVE_NUMBERS    1
#define WAVE_FLOAT      3
#define WAVE_EXTENDED   0xFFFE
#define MOST_CHUNKS     1000

static soundFile_t *OpenWav( soundFile_t *of, char *wrong, unsigned size )
{
    unsigned char   chunk[8], format[26] = "", loop[60];
    unsigned        kind = 0, from = 0, to = 0, n, length, dataBytes = 0;
    long            fileBytes, at = 12;
    int             i;

    fileBytes = of->in.of.size;
    for ( i = 0; i < MOST_CHUNKS && at >= 12 && at < fileBytes; i++ ) {
        if ( GoTo( &of->in, at ) || Read( &of->in, chunk, 8 ) != 8 ) {
            break;
        }
        length = Number( chunk + 4, 4 );
        at += 8;
        if ( !memcmp( chunk, "fmt ", 4 ) ) {
            n = Read( &of->in, format, length < sizeof( format ) ? length : sizeof( format ) );
            kind = n >= 16 ? Number( format, 2 ) : 0;
            kind = kind == WAVE_EXTENDED && n >= 26 ? Number( format + 24, 2 ) : kind;
        } else if ( !memcmp( chunk, "smpl", 4 ) && length >= sizeof( loop ) && Read( &of->in, loop, sizeof( loop ) ) == sizeof( loop )
                    && Number( loop + 28, 4 ) ) {
            from = Number( loop + 44, 4 );
            to = Number( loop + 48, 4 );        // the last one itself
            to += to < MOST_FRAMES;
        } else if ( !memcmp( chunk, "data", 4 ) && !of->data ) {
            of->data = at;
            // a program that was stopped while it wrote leaves a wrong length: what is there counts
            dataBytes = length < (unsigned long)( fileBytes - at ) ? length : (unsigned long)( fileBytes - at );
            length = dataBytes;
        }
        if ( length > (unsigned long)( LONG_MAX - 1 - at ) ) {
            break;
        }
        at += length + ( length & 1 );
    }
    of->info.sides = Number( format + 2, 2 );
    of->info.rate = Number( format + 4, 4 ) <= HIGHEST_RATE ? Number( format + 4, 4 ) : 0;
    of->bytes = Number( format + 14, 2 ) / 8;
    of->isFloat = kind == WAVE_FLOAT;
    if ( !of->data || !kind ) {
        return Refuse( of, wrong, size, "it is broken" );
    }
    if ( !( kind == WAVE_NUMBERS && of->bytes >= 1 && of->bytes <= 4 ) && !( kind == WAVE_FLOAT && of->bytes == 4 ) ) {
        return Refuse( of, wrong, size, "it is packed in a way that cannot be read here" );
    }
    if ( of->info.sides < 1 || of->info.sides > 2 ) {
        return Refuse( of, wrong, size, "it has %d sides, and only one or two can be played", of->info.sides );
    }
    dataBytes /= of->bytes * of->info.sides;
    if ( !dataBytes || dataBytes > MOST_FRAMES ) {
        return Refuse( of, wrong, size, "%s", dataBytes ? "it is too long" : "there is nothing in it" );
    }
    of->info.frames = dataBytes;
    if ( to ) {
        SetLoop( &of->info, from, to );
    }
    of->next = -1;
    return of;
}

static short WavSample( const soundFile_t *of, const unsigned char *at )
{
    float value;

    if ( of->isFloat ) {
        memcpy( &value, at, sizeof( value ) );
        return Whole( value );
    }
    return of->bytes == 1 ? ( at[0] - 128 ) * 256 : (short)Number( at + of->bytes - 2, 2 );
}

static int ReadWav( soundFile_t *of, int at, short *to, int count )
{
    unsigned char   data[FRAMES_AT_ONCE * 8];
    int             frame = of->bytes * of->info.sides, got, i;

    if ( at != of->next && GoTo( &of->in, of->data + (long)at * frame ) ) {
        return 0;
    }
    got = Read( &of->in, data, count * frame ) / frame;
    for ( i = 0; i < got; i++ ) {
        *to++ = WavSample( of, data + i * frame );
        *to++ = WavSample( of, data + ( i + 1 ) * frame - of->bytes );
    }
    return got;
}

/* ===== Either ===== */

soundFile_t *SoundFile_Open( const char *path, char *wrong, unsigned size )
{
    soundFile_t     *of = calloc( 1, sizeof( *of ) );
    unsigned char   head[12] = "";

    if ( !of ) {
        return Refuse( of, wrong, size, "there is no memory" );
    }
    if ( !ModFile_Open( path, MOST_IN_MEMORY, &of->in.of ) ) {
        return Refuse( of, wrong, size, "%s", of->in.of.why );
    }
    GoTo( &of->in, 0 );
    if ( Read( &of->in, head, sizeof( head ) ) != sizeof( head ) ) {
        return Refuse( of, wrong, size, "there is nothing in it" );
    }
    GoTo( &of->in, 0 );
    if ( !memcmp( head, "OggS", 4 ) ) {
        of = OpenVorbis( of, wrong, size );
    } else if ( !memcmp( head, "RIFF", 4 ) && !memcmp( head + 8, "WAVE", 4 ) ) {
        of = OpenWav( of, wrong, size );
    } else {
        return Refuse( of, wrong, size, "it is neither Ogg Vorbis nor WAV" );
    }
    if ( of && ( of->info.rate < LOWEST_RATE || of->info.rate > HIGHEST_RATE ) ) {
        return Refuse( of, wrong, size, "it says it has %d samples a second", of->info.rate );
    }
    return of;
}

const soundInfo_t *SoundFile_Info( const soundFile_t *of )
{
    return &of->info;
}

int SoundFile_Read( soundFile_t *of, int at, short *to, int count )
{
    int got = 0;

    while ( count > 0 && at >= 0 && at < of->info.frames ) {
        int n = count < FRAMES_AT_ONCE ? count : FRAMES_AT_ONCE;

        n = n < of->info.frames - at ? n : of->info.frames - at;
        n = of->vorbis ? ReadVorbis( of, at, to, n ) : ReadWav( of, at, to, n );
        if ( n <= 0 ) {
            of->next = -1;
            break;
        }
        at += n;
        of->next = at;
        got += n;
        to += n * 2;
        count -= n;
    }
    return got;
}

void SoundFile_Close( soundFile_t *of )
{
    if ( !of ) {
        return;
    }
    if ( of->vorbis ) {
        stb_vorbis_close( of->vorbis );
    }
    ModFile_Close( &of->in.of );
    free( of->block );
    free( of );
}
