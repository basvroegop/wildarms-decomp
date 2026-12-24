// film.c -- the streaming half of libcd: the pictures of a film, in step with its sound
//
// A film file has a sector of sound after every seven of pictures, and the disc plays all of it at double speed. The
// sound sectors go to the sound chip by themselves (port/sys/stream.c); the console's library collects the others in a
// ring of the game's, a sector at a time, and hands over every frame that is complete.
//
// Here the frames are put together when the game asks for the next one, from the sectors that have passed by then. What
// has passed is Place: it goes on evenly with the vertical blanks and is steered after the sound, so the pictures can
// neither shake nor run away from it (and fast forward leaves films alone: port/sys/forward.c). A game that comes late finds the ring
// overrun, as on the console, and goes on with the newest whole frame.
#include <sys/types.h>
#include <libcd.h>
#include "port.h"
#include "interrupt.h"
#include "film.h"

// in a raw sector
#define KIND                18              // of the subheader: what the sector holds
#define KIND_DATA           0x08
#define KIND_PICTURES       0x02
#define DATA                24

#define PICTURES_ID         0x0160          // of StHEADER
#define MOST_LOGS           8               // frames left out, said one by one

int             StCdIntrFlag;               // the game reads its own; ours is never set: nothing is put off

static u_long   *ring;                      // the game's memory: places for headers, then for data
static int      ringSectors;
static int      playing;
static int      nextSector;                 // where the next frame is looked for
static int      searched;                   // the disc's place when it was not there yet
static int      frameOut;                   // the game has a frame it has not given back
static u_long   firstFrame, lastFrame;      // the ones the game wants

// for the log and the tests
typedef struct {
    int     number, sector;                 // the first of its sectors
} frame_t;
static frame_t  readFrame, decodedFrame;
static int      lastShown;                  // its number
static int      shown, leftOut, leastLag, mostLag, mostLagAt;

/* ===== Reading ===== */

int Film_ReadFrame( int *at, int end, void *header, unsigned char *data, int *first )
{
    u_char      raw[RAW_SECTOR_BYTES];
    StHEADER    *head = (StHEADER *)&raw[DATA];
    int         sector, have = 0, i;

    for ( sector = *at; sector < end; sector++ ) {
        if ( !Disc_ReadRaw( sector, raw ) || !( raw[KIND] & ( KIND_DATA | KIND_PICTURES ) ) ||
             head->id != PICTURES_ID ) {
            continue;                       // sound, or nothing of a film
        }
        if ( head->secCount != have ) {     // not the one that follows: start again with a first one
            have = 0;
            if ( head->secCount != 0 ) {
                continue;
            }
        }
        if ( have == 0 ) {
            *first = sector;
            for ( i = 0; i < FILM_HEADER_BYTES; i++ ) {
                ( (u_char *)header )[i] = raw[DATA + i];
            }
        }
        if ( head->nSectors > FILM_FRAME_SECTORS ) {
            Port_Stop( "a film's frame of %d sectors", head->nSectors );
        }
        for ( i = 0; i < FILM_SECTOR_BYTES; i++ ) {
            data[have * FILM_SECTOR_BYTES + i] = raw[DATA + FILM_HEADER_BYTES + i];
        }
        if ( ++have == head->nSectors ) {
            *at = sector + 1;
            return have;
        }
    }
    return 0;
}

/* ===== How far the disc is ===== */

// The sound's place, Stream_Sector, is right in the long run but goes in jumps: a sound device takes its samples in
// lumps, of a hundredth of a second or of a fifth. Pictures that follow it stay three vertical blanks on the screen, or five,
// where four are right, and the film shakes. So the film counts for itself, the 2.5 sectors that pass in a vertical
// blank, and only looks whether it has drifted from the sound: by the average of a second, in which the jumps vanish. Then
// one picture stays a blank longer or shorter, or some in a row do. That is due every 17 seconds, for 60 blanks last a
// thousandth longer than 150 sectors.
#define PARTS               256             // of a sector
#define BLANK_PARTS         ( PARTS * 5 / 2 )
#define AVERAGE             64              // vertical blanks
#define APART               4               // vertical blanks between two corrections: one for a picture
#define FAR                 ( PARTS * 60 )  // 0.4 seconds: the sound has stood still, or the program

static int      place, placeBlank;          // in parts of a sector, at that vertical blank
static int      away, awayCount;            // how far the sound is ahead, summed up over some blanks
static int      owed, owedAt;               // blanks to go forward or back, and when the last one was

// The place, in parts of a sector, or -1.
static int Place( void )
{
    int sector = playing ? Stream_Sector() : -1, blank = Clock_VBlanks(), ahead;

    if ( sector < 0 ) {
        return -1;
    }
    if ( placeBlank < 0 ) {
        place = sector * PARTS;
        placeBlank = blank;
        away = awayCount = owed = 0;
    }
    if ( blank == placeBlank ) {
        return place;
    }
    place += ( blank - placeBlank ) * BLANK_PARTS;
    placeBlank = blank;
    ahead = sector * PARTS - place;
    if ( ahead > FAR || ahead < -FAR ) {
        place += ahead;
        away = awayCount = owed = 0;
    } else if ( owed ) {
        if ( blank - owedAt >= APART ) {
            place += owed > 0 ? BLANK_PARTS : -BLANK_PARTS;
            owed += owed > 0 ? -1 : 1;
            owedAt = blank;
        }
    } else {
        away += ahead;
        if ( ++awayCount == AVERAGE ) {
            owed = away / AVERAGE / BLANK_PARTS;
            away = awayCount = 0;
        }
    }
    return place;
}

// When a picture is due: ten sectors after the one before it. On the disc some end a sector or two sooner or later than
// that, turn by turn in parts of the opening film; only when they are further off the time follows them.
#define PICTURE_PARTS       ( PARTS * 10 )
#define EARLY               3               // sectors

static int      due;                        // of the last picture
static int      ready;                      // it is read, but not yet due

static void SetDue( int end )
{
    due += PICTURE_PARTS;
    if ( due < ( end - EARLY ) * PARTS || due > ( end + EARLY ) * PARTS ) {
        due = end * PARTS;
    }
}

/* ===== The film that plays ===== */

void Film_Start( int sector )
{
    playing = 1;
    placeBlank = -1;
    due = ready = 0;
    nextSector = sector;
    searched = -1;
    lastShown = shown = leftOut = mostLag = 0;
    leastLag = 1 << 30;
}

void Film_Stop( void )
{
    if ( playing && shown ) {
        Log_Print( LOG_CD, "film: %d pictures shown, %d left out; %d to %d sectors behind the sound (most at %d)",
                   shown, leftOut, leastLag, mostLag, mostLagAt );
    }
    playing = 0;
    frameOut = 0;
}

int Film_IsPlaying( void )
{
    return playing;
}

void Film_DecodeFrame( void )
{
    decodedFrame = readFrame;
}

void Film_ShowFrame( void )
{
    int lag = Stream_Sector() - decodedFrame.sector;

    if ( !playing || decodedFrame.number == lastShown || Stream_Sector() < 0 ) {
        return;
    }
    lastShown = decodedFrame.number;
    shown++;
    if ( lag > mostLag ) {
        mostLag = lag;
        mostLagAt = lastShown;
    }
    leastLag = lag < leastLag ? lag : leastLag;
    Log_Print( LOG_CD, "film: picture %d of sector %d shown, the disc at %d", lastShown, decodedFrame.sector,
               decodedFrame.sector + lag );
}

static unsigned decodeTime;

void Film_AddTime( unsigned microseconds )
{
    decodeTime += microseconds;
}

unsigned Film_TakeTime( void )
{
    unsigned time = decodeTime;

    decodeTime = 0;
    return time;
}

/* ===== The library's functions ===== */

void StSetRing( u_long *ring_addr, u_long ring_size )
{
    Log_Print( LOG_CD, "StSetRing( %p, %lu )", ring_addr, ring_size );
    ring = ring_addr;
    ringSectors = ring_size;
    frameOut = 0;
}

void StSetStream( u_long mode, u_long start_frame, u_long end_frame, void (*func1)(), void (*func2)() )
{
    Log_Print( LOG_CD, "StSetStream( %lu, %lu, 0x%lX )", mode, start_frame, end_frame );
    firstFrame = start_frame;
    lastFrame = end_frame;
}

// The next frame and its header; 1 while there is none.
u_long StGetNext( u_long **addr, u_long **header )
{
    StHEADER    *head = (StHEADER *)ring;
    u_char      *data = (u_char *)ring + ringSectors * FILM_HEADER_BYTES;
    int         at = Place(), now = at / PARTS, found, skipped = -1;

    Interrupt_Deliver();
    if ( at < 0 || frameOut || ( !ready && now == searched ) || ( ready && at < due ) ) {
        Interrupt_Wait();
        return 1;
    }
    if ( !ready ) {
        do {                                // more than once only when the ring has been overrun
            found = Film_ReadFrame( &nextSector, now + EARLY, head, data, &readFrame.sector );
            skipped++;
        } while ( found && ( now - nextSector > ringSectors ||
                             head->frameCount < firstFrame || head->frameCount > lastFrame ) );
        if ( !found ) {
            searched = now;
            Interrupt_Wait();
            return 1;
        }
        if ( skipped ) {
            leftOut += skipped;
            if ( leftOut <= MOST_LOGS ) {
                Log_Print( LOG_CD, "film: %d frames left out before %lu", skipped, head->frameCount );
            }
        }
        ready = 1;
        SetDue( nextSector );
        if ( at < due ) {
            Interrupt_Wait();
            return 1;
        }
    }
    ready = 0;
    readFrame.number = head->frameCount;
    frameOut = 1;
    *header = (u_long *)head;
    *addr = (u_long *)data;
    return 0;
}

u_long StFreeRing( u_long *base )
{
    int wrong = !frameOut;

    frameOut = 0;
    return wrong;
}

// The console's interrupt for a sector, which the player calls when the library had to put it off.
void StCdInterrupt( void )
{
}
