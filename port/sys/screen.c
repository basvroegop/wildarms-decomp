// screen.c -- what the display shows: pictures of video memory for the window, and PNG files for tests
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../psyq/middle.h"

unsigned short          vram[VRAM_ALL][VRAM_W];   // what is in it stays when another program starts
int                     noDither;

static displayArea_t    area;
#define REPEAT              15                  // vertical blanks after which an unchanged picture is sent again

static int              shownSinceVBlank;       // whether the window has this vertical blank's picture
static int              owed;                   // it was to have the game's picture, but that was taken back
static const unsigned   *instead;               // Screen_ShowInstead: a picture of the port's own
static displayArea_t    insteadArea;            // its size
static int              insteadBy, insteadMore;
static unsigned         *kept;                  // Screen_Keep
static int              keptWidth, keptHeight;  // in dots of the window's picture
static const displayArea_t  allMemory = { 0, 0, VRAM_W, VRAM_H, 0, 0, 0, 1 };

/* ===== Pictures ===== */

static unsigned Colour15( unsigned dot )
{
    unsigned r = dot & 31, g = dot >> 5 & 31, b = dot >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

// A loop of its own, so the compiler does several dots at once.
static void Colours( const unsigned short *restrict dots, unsigned *restrict to, int count )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        to[i] = Colour15( dots[i] );
    }
}

// How many dots the picture has for each of the console's, across and down. Films, and screens of 640 x 480, are shown as
// they are: nothing in them would gain, and it would be four times as much to show.
static int Detail( const displayArea_t *from )
{
    return from == &area && from->on && !from->rgb24 && from->w - from->more <= 320 && from->h <= 256
           && from->x + from->w <= VRAM_W && from->y + from->h <= ( from->staged ? VRAM_ROWS : VRAM_H ) ? fineBy : 1;
}

// One row of the picture as 0xRRGGBB; by is Detail's. With 24-bit colours three bytes in a row make a dot.
static void ReadRow( const displayArea_t *from, int by, int row, unsigned *to )
{
    const unsigned short    *line = vram[from->staged ? from->y + row : ( from->y + row ) & ( VRAM_H - 1 )];
    int                     i;

    if ( from == &allMemory && keptVram ) {
        line = keptVram[row];                       // a test looks at what the game has
    }
    if ( from == &insteadArea ) {
        memcpy( to, instead + row * from->w, from->w * sizeof( *to ) );
        return;
    }
    if ( by > 1 ) {
        static __thread unsigned short dots[STAGE_W * FINE_MOST];     // not on the game's stack: some of its functions read what is left there

        Fine_ReadRow( from->x, from->y, row, from->w, dots );
        Colours( dots, to, from->w * by );
        return;
    }
    if ( from->on && !from->rgb24 && from->x + from->w <= VRAM_W ) {
        Colours( &line[from->x], to, from->w );
        return;
    }
    for ( i = 0; i < from->w; i++ ) {
        if ( !from->on ) {
            to[i] = 0;
        } else if ( from->rgb24 ) {
            const unsigned char *bytes = (const unsigned char *)line;
            int                 at = from->x * 2 + i * 3;
            const int           wrap = VRAM_W * 2 - 1;

            to[i] = bytes[at & wrap] << 16 | bytes[( at + 1 ) & wrap] << 8 | bytes[( at + 2 ) & wrap];
        } else {
            to[i] = Colour15( line[( from->x + i ) & ( VRAM_W - 1 )] );
        }
    }
}

// Whether the console's dots in the shown area are others than at the last call.
static int HasChanged( void )
{
    static unsigned short   last[PICTURE_MAX_H][VRAM_W];
    int                     words = area.rgb24 ? area.w * 3 / 2 : area.w, row, changed = 0;

    if ( area.x + words > VRAM_W || area.y + area.h > ( area.staged ? VRAM_ROWS : VRAM_H ) ) {
        return 1;                                   // it wraps
    }
    for ( row = 0; row < area.h; row++ ) {
        if ( memcmp( last[row], &vram[area.y + row][area.x], words * sizeof( **last ) ) ) {
            memcpy( last[row], &vram[area.y + row][area.x], words * sizeof( **last ) );
            changed = 1;
        }
    }
    return changed;
}

typedef struct {
    const displayArea_t *from;
    int                 by;
    unsigned            *dots;
} reading_t;

static void ReadShare( const void *on, int who, int row, int end )
{
    const reading_t *r = on;

    (void)who;
    for ( ; row < end; row++ ) {
        ReadRow( r->from, r->by, row, &r->dots[row * r->from->w * r->by] );
    }
}

static void ReadRows( const displayArea_t *from, int by, unsigned *dots )
{
    static reading_t reading;

    reading.from = from;
    reading.by = by;
    reading.dots = dots;
    Rows_Do( ReadShare, &reading, from->h * by, 32 );
}

// All that was drawn, loaded or cleared is there to be read.
static void Ready( const displayArea_t *from )
{
    Stage_Settle();
    if ( from == &allMemory || ( !from->staged && from->y + from->h > VRAM_H ) ) {
        Laid_Settle();
    } else if ( from == &area ) {
        Laid_Read( 0, area.y, VRAM_W - 1, area.y + area.h - 1 );
    }
    Fine_Settle();
}

// What the port puts over a row for the player, only on the screen. In the order of the rows.
static void PutOver( const displayArea_t *from, int by, int row, unsigned *to )
{
    if ( from == &area ) {
        HpBars_Draw( to, row, from->w, from->h, from->more, by, from->y >= MIDDLE_TOP );
        MiniMap_DrawSmall( to, row, from->w, from->h, by );
        StartLine_Draw( to, row, from->w, from->h, from->more, by );
    }
    if ( from == &area ) {
        if ( Forward_IsOn() && ( Clock_Speed() > 1 || !Rush_IsLight() ) ) {
            Forward_DrawSign( to, row, from->w, from->h, from->more, by );
        } else {
            BattleSpeed_DrawSign( to, row, from->w, from->h, from->more, by );
        }
        AchieveMessage_Draw( to, row, from->w, from->h, from->more, by );
    }
    if ( from == &area && !Rush_IsLight() ) {
        Rush_Fade( to, from->w * by, kept ? &kept[row * keptHeight / ( from->h * by ) * keptWidth] : NULL, keptWidth );
    }
    if ( from == &area ) {
        QuickSave_Draw( to, row, from->w, from->h, from->more, by );    // over the picture that fades: it tells what that is
    }
}

// Keeps the picture that is on the screen now, for Rush_Fade.
void Screen_Keep( void )
{
    int by = Detail( &area ), row;

    Ready( &area );
    keptWidth = area.w * by;
    keptHeight = area.h * by;
    kept = realloc( kept, ( keptWidth * keptHeight + 1 ) * sizeof( *kept ) );
    if ( !kept ) {
        Port_Stop( "no memory for a picture" );
    }
    ReadRows( &area, by, kept );
    for ( row = 0; row < keptHeight; row++ ) {
        PutOver( &area, by, row, &kept[row * keptWidth] );
    }
}

// Hands the shown buffer to the window. A repetition, at a vertical blank for which the game has no new picture, is left out
// when nothing has changed in it: in the battles, which have 30 pictures a second, it would come together with the next
// picture and make that one wait. Now and then it is sent all the same, for a window that has been covered.
// During fast forward there are more pictures than the screen can show: the first of each real vertical blank is sent.
typedef enum {
    OWN,                                        // the game's next picture
    OWN_LATE,                                   // the same, but it is for the vertical blank after this one
    BETWEEN,                                    // one that comes before such a late one
    AGAIN                                       // a repetition; or a picture between in the time the game leaves for it
} kind_t;

static const char           *const kindNames[] = { "the game's", "the game's, late", "between, late", "again" };

#define LATEST              4000                // microseconds after its vertical blank that a picture ahead has its turn

static void ShowInWindow( kind_t kind )
{
    static unsigned         after;              // the vertical blank did the last late one come
    static displayArea_t    last;
    static int              lastBlank, lastSpeed, wasLight = 1;
    int                     changed, by = Detail( &area ), row, now = 0;
    unsigned                *dots, began, worked = Clock_Worked();

    if ( Clock_Speed() > 1 && Clock_HostVBlanks() == lastBlank ) {
        return;                                     // the next repetition sees that it has changed
    }
    if ( rushing ) {
        return;                                     // the window has the kept picture (rush.c), and time is what counts now
    }
    Ready( &area );
    Clock_Drag( worked );
    changed = HasChanged() | AchieveMessage_HasChanged() | QuickSave_HasChanged();
    if ( kind == AGAIN && !changed && !owed && Rush_IsLight() && wasLight && Clock_HostVBlanks() - lastBlank < REPEAT && Clock_Speed() == lastSpeed
         && !memcmp( &area, &last, sizeof( area ) ) ) {
        return;
    }
    dots = Window_Buffer();
    began = Clock_Microseconds();
    ReadRows( &area, by, dots );
    for ( row = 0; row < area.h * by; row++ ) {
        PutOver( &area, by, row, &dots[row * area.w * by] );
    }
    if ( kind == OWN || kind == OWN_LATE ) {
        Fine_Drawn( Clock_Microseconds() - began );     // a higher resolution costs time here as well. The others come while the game waits
    }
    if ( kind == BETWEEN || kind == OWN_LATE ) {
        now = Clock_HostVBlanks();
    }
    Log_Print( LOG_WIN, "blank %d: %s", now ? now : Clock_HostVBlanks(), kindNames[kind] );
    if ( kind == OWN_LATE ) {
        // as long after its vertical blank as the one between came after the one before: so the steps are even
        Window_ShowAhead( area.w, area.h, area.more, by, now + 1, Clock_BlankTime( now + 1 ) + after );
    } else {
        Window_Show( area.w, area.h, area.more, by );
    }
    if ( kind == BETWEEN ) {
        after = Clock_Microseconds() - Clock_BlankTime( now );
        after = after < LATEST ? after : LATEST;
        Middle_ShowTook( Clock_Microseconds() - began );
    }
    owed = 0;
    Rush_Shown();
    last = area;
    lastSpeed = Clock_Speed();
    wasLight = Rush_IsLight();
    lastBlank = Clock_HostVBlanks();
}

static int shownRow;                            // of the console's video memory

// The pictures between come late (port/psyq/middle.c): now it is the turn of that one, and the game's has the next vertical blank. Both are
// put together at once. Later the game would be busy with its next picture; and what the port lays over them belongs to this moment.
static void ShowBetweenLate( void )
{
    displayArea_t own = area;

    if ( Middle_ShowLate( shownRow ) ) {
        ShowInWindow( BETWEEN );
        area = own;
    }
}

// For tests: what is in a picture of the game's, and in the console's video memory. In fast forward only of some, for most pictures are never
// drawn there.
static void LogDots( void )
{
    static unsigned *dots;
    unsigned        sum = 2166136261u;
    int             w, h, more, by, i;

    if ( frameCount % Clock_Speed() == 0 && ( dots || ( dots = malloc( PICTURE_DOTS * sizeof( *dots ) ) ) )
         && Screen_Read( dots, &w, &h, &more, &by ) ) {
        for ( i = 0; i < w * by * h * by; i++ ) {
            sum = ( sum ^ dots[i] ) * 16777619u;
        }
        Log_Print( LOG_DOTS, "frame %d: picture %d x %d, %08x", frameCount, w * by, h * by, sum );
    }
    if ( frameCount % 61 == 0 ) {
        const unsigned *all = (const unsigned *)( keptVram ? keptVram : vram );

        Laid_Settle();
        sum = 2166136261u;
        for ( i = 0; i < VRAM_W * VRAM_H / 2; i++ ) {
            sum = ( sum ^ all[i] ) * 16777619u;
        }
        Log_Print( LOG_DOTS, "frame %d: and video memory, %08x", frameCount, sum );
    }
}

// The same of a picture between two of a battle's, which lies here (port/psyq/middle.c).
void Screen_LogMiddle( int x, int y )
{
    static unsigned short   row[STAGE_W * FINE_MOST];
    unsigned                sum = 2166136261u;
    int                     w = PICTURES_W + 2 * wideBy, line, i;

    Fine_Settle();
    for ( line = 0; line < MIDDLE_ROWS * fineBy; line++ ) {
        Fine_ReadRow( x - wideBy, y, line, w, row );
        for ( i = 0; i < w * fineBy; i++ ) {
            sum = ( sum ^ row[i] ) * 16777619u;
        }
    }
    Log_Print( LOG_DOTS, "frame %d: the one between, %08x", frameCount, sum );
}

void Screen_SetDisplay( const displayArea_t *shown )
{
    shownRow = shown->y;
    area = *shown;
    area.w = area.w < 0 ? 0 : area.w > PICTURE_MAX_W ? PICTURE_MAX_W : area.w;
    area.h = area.h < 0 ? 0 : area.h > PICTURE_MAX_H ? PICTURE_MAX_H : area.h;
    Stage_Display( &area );
    if ( Log_On( LOG_DOTS ) ) {
        Port_Apart( LogDots );
    }
    MiniMap_NextPicture();
    HpBars_NextPicture();
    BattleSpeed_NextPicture();
    // The buffer is complete now. The picture of the vertical blank would come a frame later.
    if ( windowOpen ) {
        if ( middleLate ) {
            Port_Apart( ShowBetweenLate );      // what the game finds on its stack is as without it
        }
        ShowInWindow( middleLate ? OWN_LATE : OWN );
        shownSinceVBlank = 1;
    }
}

// The game's last picture was a late one, and the next one is not: they would be there for the same vertical blank. The older one gives
// way; if the game shows nothing new after all, it still gets its turn.
void Screen_NextComes( void )
{
    owed |= windowOpen && Window_TakeBack( Clock_HostVBlanks() + ( Clock_Speed() == 1 ) );
}

// a vertical blank passes: what was drawn or loaded into the shown buffer appears. While the screen becomes light each one has a
// step of its own; the game's next picture brings it along when that one comes now.
void Screen_VBlank( int nextComes )
{
    static int  wasLight = 1;
    int         isStep = !Rush_IsLight() || !wasLight;

    wasLight = Rush_IsLight();
    if ( windowOpen && ( isStep ? !nextComes : !shownSinceVBlank && !( nextComes && middleLate ) ) ) {
        ShowInWindow( AGAIN );
    }
    shownSinceVBlank = 0;
}

// There is a picture between the one that is shown and the game's next (port/psyq/middle.c). The window gets it at the vertical blank
// that comes now, and it stays until the game's. Or the shown one is that next one, and it comes before it (ShowBetweenLate).
void Screen_ShowBetween( int x, int down )
{
    if ( windowOpen || Record_IsOn() ) {
        area.x += area.staged ? 0 : x;
        area.y += down;
        area.staged = 1;
        shownSinceVBlank = 0;
    }
}

int Screen_ShowsFilm( void )
{
    return area.on && area.rgb24;
}

int Screen_Read( unsigned *dots, int *w, int *h, int *more, int *by )
{
    Ready( &area );
    *by = Detail( &area );
    ReadRows( &area, *by, dots );
    *w = area.w;
    *h = area.h;
    *more = area.more;
    return area.w > 0 && area.h > 0;
}

// What the window would have now, with all that the port lays over the game's picture. For record.c, without a window.
int Screen_ReadShown( unsigned *dots, int *w, int *h, int *more, int *by )
{
    int row;

    if ( instead ) {
        *by = insteadBy;
        *w = insteadArea.w / insteadBy;
        *h = insteadArea.h / insteadBy;
        *more = insteadMore;
        memcpy( dots, instead, insteadArea.w * insteadArea.h * sizeof( *dots ) );
        return 1;
    }
    AchieveMessage_HasChanged();                // the window asks these, and time goes by for them when they are asked
    QuickSave_HasChanged();
    if ( !Screen_Read( dots, w, h, more, by ) ) {
        return 0;
    }
    for ( row = 0; row < *h * *by; row++ ) {
        PutOver( &area, *by, row, &dots[row * *w * *by] );
    }
    return 1;
}

// The same in the console's dots, whatever the resolution, and so in a fraction of the time: into ROUGH_W x ROUGH_H, without what a wider
// one has at its sides, but with the black above and below it: a television's 240 rows, or 480.
void Screen_ReadRough( unsigned to[ROUGH_H][ROUGH_W], int *w, int *h )
{
    static unsigned line[STAGE_W * FINE_MOST];
    int             by, row, i, from;

    Ready( &area );
    by = Detail( &area );
    *w = area.w - area.more;
    *h = area.h > 256 ? ROUGH_H : ROUGH_H / 2;
    for ( row = 0; row < *h; row++ ) {
        from = row - ( *h - area.h ) / 2;
        if ( from < 0 || from >= area.h ) {
            memset( to[row], 0, *w * sizeof( **to ) );
            continue;
        }
        ReadRow( &area, by, from * by, line );
        for ( i = 0; i < *w; i++ ) {
            to[row][i] = line[( area.more / 2 + i ) * by];
        }
    }
}

void Screen_ShowInstead( const unsigned *dots, int w, int h, int more, int by )
{
    instead = dots;
    insteadArea.w = w * by;
    insteadArea.h = h * by;
    insteadBy = by;
    insteadMore = more;
    if ( windowOpen && dots ) {
        memcpy( Window_Buffer(), dots, w * by * h * by * sizeof( *dots ) );
        Window_Show( w, h, more, by );
    } else if ( windowOpen ) {
        ShowInWindow( OWN );
    }
}

/* ===== PNG files ===== */

static unsigned Crc( unsigned crc, const unsigned char *data, unsigned size )
{
    return ~Port_Sum( ~crc, data, size );
}

static unsigned char *Put32( unsigned char *to, unsigned value )
{
    to[0] = value >> 24;
    to[1] = value >> 16;
    to[2] = value >> 8;
    to[3] = value;
    return to + 4;
}

static void WriteChunk( FILE *file, const char *type, const unsigned char *data, unsigned size )
{
    unsigned char   head[8], tail[4];

    Put32( head, size );
    memcpy( head + 4, type, 4 );
    Put32( tail, ~Crc( Crc( ~0u, head + 4, 4 ), data, size ) );
    fwrite( head, 1, 8, file );
    fwrite( data, 1, size, file );
    fwrite( tail, 1, 4, file );
}

// Colours of 24 bits, not compressed: each row is a stored block of the zlib stream.
static void WritePng( const char *path, const displayArea_t *from )
{
    int             by = Detail( from ), w = from->w * by, h = from->h * by;
    unsigned        rowBytes = 1 + w * 3, a = 1, b = 0;
    unsigned char   *data = malloc( 2 + h * ( 5 + rowBytes ) + 4 ), *at = data;
    unsigned        *dots = malloc( w * sizeof( *dots ) );
    unsigned char   header[13];
    FILE            *file = fopen( path, "wb" );
    int             row, i;

    if ( !file || !data || !dots ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    Ready( from );
    *at++ = 0x78;
    *at++ = 0x01;
    for ( row = 0; row < h; row++ ) {
        const unsigned char *start;

        *at++ = row == h - 1;             // the last block
        *at++ = rowBytes;
        *at++ = rowBytes >> 8;
        *at++ = ~rowBytes;
        *at++ = ~rowBytes >> 8;
        start = at;
        *at++ = 0;                              // the row is not filtered
        ReadRow( from, by, row, dots );
        PutOver( from, by, row, dots );
        for ( i = 0; i < w; i++ ) {
            *at++ = dots[i] >> 16;
            *at++ = dots[i] >> 8;
            *at++ = dots[i];
        }
        for ( ; start < at; start++ ) {
            a = ( a + *start ) % 65521;
            b = ( b + a ) % 65521;
        }
    }
    at = Put32( at, b << 16 | a );
    memcpy( &header[8], "\x08\x02\x00\x00\x00", 5 );        // 8 bits a colour, no alpha
    Put32( &header[0], w );
    Put32( &header[4], h );
    fwrite( "\x89PNG\r\n\x1A\n", 1, 8, file );
    WriteChunk( file, "IHDR", header, sizeof( header ) );
    WriteChunk( file, "IDAT", data, at - data );
    WriteChunk( file, "IEND", data, 0 );
    if ( fclose( file ) ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    free( data );
    free( dots );
    if ( from->staged ) {
        const stageRange_t *range = Stage_Range( from->y >= VRAM_H + STAGE_STEP );

        char zoom[80] = "";

        if ( range->zoom ) {
            snprintf( zoom, sizeof( zoom ), ", zoom %.3f from %.3f, %.3f", range->zoom, range->zoomLeft, range->zoomTop );
        }
        Log_Always( "picture %s: %d x %d, columns %d to %d, the game's from %d, %d rows up%s", path, w, h, range->left + from->more / 2,
                    range->right + from->more / 2 - 1, from->more / 2 - range->shift, range->rise, zoom );
    } else {
        Log_Always( "picture %s: %d x %d", path, w, h );
    }
}

// The zlib stream of data, packed with the fixed code: every few bytes that were there before become their distance.
typedef struct {
    unsigned char   *to;
    unsigned        size, bits;
    int             count;                      // of the bits that wait
} packer_t;

static void PutBits( packer_t *p, unsigned value, int count )
{
    p->bits |= value << p->count;
    for ( p->count += count; p->count >= 8; p->count -= 8, p->bits >>= 8 ) {
        p->to[p->size++] = p->bits;
    }
}

static void PutCode( packer_t *p, unsigned code, int count )    // these go the other way round
{
    while ( count-- ) {
        PutBits( p, code >> count & 1, 1 );
    }
}

static void PutSymbol( packer_t *p, int symbol )
{
    if ( symbol < 144 ) {
        PutCode( p, 0x30 + symbol, 8 );
    } else if ( symbol < 256 ) {
        PutCode( p, 0x190 + symbol - 144, 9 );
    } else if ( symbol < 280 ) {
        PutCode( p, symbol - 256, 7 );
    } else {
        PutCode( p, 0xC0 + symbol - 280, 8 );
    }
}

static void PutCopy( packer_t *p, int length, int distance )
{
    int extra = 0, base = 3, symbol = 257, code = 0, from = 1;

    for ( ; length >= base + ( 1 << extra ); symbol++ ) {
        base += 1 << extra;
        extra = symbol + 1 < 265 ? 0 : ( symbol + 1 - 261 ) / 4;
    }
    PutSymbol( p, symbol );
    PutBits( p, length - base, extra );
    for ( extra = 0; distance >= from + ( 1 << extra ); code++ ) {
        from += 1 << extra;
        extra = code + 1 < 2 ? 0 : ( code + 1 ) / 2 - 1;
    }
    PutCode( p, code, 5 );
    PutBits( p, distance - from, extra );
}

static unsigned Pack( const unsigned char *data, unsigned size, unsigned char *to )
{
    static unsigned lastAt[1 << 15];            // where these four bytes were, plus 1
    packer_t        p = { to, 0, 0, 0 };
    unsigned        at = 0, a = 1, b = 0, i;

    memset( lastAt, 0, sizeof( lastAt ) );
    PutBits( &p, 0x0178, 16 );
    PutBits( &p, 1 | 1 << 1, 3 );
    while ( at < size ) {
        unsigned length = 0, before = 0;

        if ( at + 4 <= size ) {
            unsigned    four = data[at] | data[at + 1] << 8 | data[at + 2] << 16 | (unsigned)data[at + 3] << 24;
            unsigned    *last = &lastAt[four * 2654435761u >> 17];

            before = *last;
            *last = at + 1;
            if ( before && at + 1 - before <= 32768 ) {
                while ( length < 257 && at + length < size && data[before - 1 + length] == data[at + length] ) {
                    length++;
                }
            }
        }
        if ( length >= 4 ) {
            PutCopy( &p, length, at + 1 - before );
        } else {
            length = 1;
            PutSymbol( &p, data[at] );
        }
        at += length;
    }
    PutSymbol( &p, 256 );
    PutBits( &p, 0, 7 );
    for ( i = 0; i < size; i++ ) {
        a = ( a + data[i] ) % 65521;
        b = ( b + a ) % 65521;
    }
    return Put32( to + p.size, b << 16 | a ) - to;
}

unsigned Screen_WritePicture( const char *path, const unsigned *dots, int w, int h )
{
    unsigned        size = h * ( 1 + w * 3 ), packed;
    unsigned char   *data = malloc( size ), *to = malloc( size / 8 * 9 + 64 ), *at = data, header[13];
    FILE            *file = fopen( path, "wb" );
    int             x, y;

    if ( !file || !data || !to ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    for ( y = 0; y < h; y++ ) {
        *at++ = 0;
        for ( x = 0; x < w; x++, dots++ ) {
            *at++ = *dots >> 16;
            *at++ = *dots >> 8;
            *at++ = *dots;
        }
    }
    packed = Pack( data, size, to );
    memcpy( &header[8], "\x08\x02\x00\x00\x00", 5 );
    Put32( &header[0], w );
    Put32( &header[4], h );
    fwrite( "\x89PNG\r\n\x1A\n", 1, 8, file );
    WriteChunk( file, "IHDR", header, sizeof( header ) );
    WriteChunk( file, "IDAT", to, packed );
    WriteChunk( file, "IEND", to, 0 );
    if ( fclose( file ) ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    free( data );
    free( to );
    return packed + 57;
}

/* ===== Pictures and memory at a frame, for tests ===== */

#define MAX_SHOTS           64

static struct {
    int     frame;
    shot_t  what;
    char    path[256];
} shots[MAX_SHOTS];
static int  shotCount;

int Screen_ParseShots( const char *list, shot_t what )
{
    while ( *list ) {
        char    *end;
        int     frame = strtol( list, &end, 10 );
        size_t  length;

        if ( end == list || *end != ':' || shotCount == MAX_SHOTS ) {
            return 0;
        }
        list = end + 1;
        length = strcspn( list, "," );
        if ( length == 0 || length >= sizeof( shots[0].path ) ) {
            return 0;
        }
        shots[shotCount].frame = frame;
        shots[shotCount].what = what;
        memcpy( shots[shotCount++].path, list, length );
        list += length;
        list += *list == ',';
    }
    return 1;
}

// the console's 2 MB as they are
static void WriteMemory( const char *path )
{
    FILE *file = fopen( path, "wb" );

    if ( !file || fwrite( (void *)RAM_BASE, 1, RAM_SIZE, file ) != RAM_SIZE || fclose( file ) ) {
        Port_Stop( "cannot write the memory to %s", path );
    }
    Log_Always( "memory %s", path );
}

static struct {
    const char  *path;
    shot_t      what;
} wanted;

static void WriteWanted( void )
{
    if ( wanted.what == SHOT_RAM ) {
        WriteMemory( wanted.path );
    } else {
        WritePng( wanted.path, wanted.what == SHOT_VRAM ? &allMemory : instead ? &insteadArea : &area );
    }
}

void Screen_WriteShot( const char *path, shot_t what )
{
    wanted.path = path;
    wanted.what = what;
    Port_Apart( WriteWanted );
}

void Screen_TakeShots( void )
{
    int i;

    for ( i = 0; i < shotCount; i++ ) {
        if ( shots[i].frame == frameCount ) {
            Screen_WriteShot( shots[i].path, shots[i].what );
        }
    }
}
