// modmade.c -- makes the music that a mod does not bring ready: pieces of another disc (othermusic.c), and how loud its own files are
//
// Both take a second or two, so a thread of its own does it while the game plays the piece that it always had. What is to be heard now comes first, then all that the
// player has chosen, so that it is there when the game wants it. Then music.c lets it play.
//
// What was made is kept in a folder beside that of the mods, "mods-cache": a WAV of each piece, and a line that says how long it is, where it repeats and how loud it is.
// Its name is a sum of all that went into it: the disc image, the line in mod.txt and MADE_EDITION. So another image or line gives another file, and nobody has to
// clean up: what has not been in use for the longest time goes when there is more than MOST_KEPT. The folder can be deleted at any time. Can
// nothing be written there, then a piece is made and is not heard, and the page says why.
#include <dirent.h>
#include <errno.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "port.h"
#include "loudness.h"
#include "modfiles.h"
#include "modimage.h"
#include "modmade.h"
#include "mods.h"
#include "music.h"
#include "soundfile.h"
#include "../include/state.h"

#define MADE_EDITION    1                       // another number when pieces come out otherwise than before
#define MOST_KEPT       ( 1024LL << 20 )        // bytes in the cache: some sixty pieces
#define MOST_NEEDS      512
#define USUAL_LEVEL     -18.0                   // LUFS: of a piece of the game that is not in the table (a voice)
#define LOUDEST         400                     // percent
#define AT_ONCE         4096                    // frames
#define WAV_HEAD        44
#define WAV_LOOP        68                      // behind the samples: what repeats, as many programs know it

typedef struct image_s {
    struct image_s  *next;
    char            *path;
    unsigned        sum;
    imageNeed_t     needs[MOST_NEEDS];          // files that pieces lie in, for when it is packed
    int             needCount;
} image_t;

struct made_s {
    made_t          *next;
    unsigned        sum;
    char            *name;                      // for the log and the list
    char            *path;                      // of a sound file that is only measured; or:
    image_t         *image;
    otherPiece_t    piece;
    // under the lock:
    int             state;                      // MADE_
    unsigned        wanted;                     // 0: nobody waits for it; else the higher, the sooner
    // what came out, never changed once it is READY or FAILED:
    madeSound_t     sound;
    char            why[160];
};

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;       // Taken with the sound's lock held, never the other way round
static pthread_cond_t   hasWork = PTHREAD_COND_INITIALIZER, isDone = PTHREAD_COND_INITIALIZER;
static made_t           *all;                   // only the main thread adds to it
static image_t          *images;
static made_t           *inWork;
static volatile int     stopping;
static int              hasThread;              // 1: it runs, -1: there can be none
static int              hasNews;
static unsigned         order;                  // grows with each urgent wish
static volatile int     unpacked = -1;          // percent of an image

STATE_OUT( "music of mods, made while the game plays", lock, hasWork, isDone, all, images, inWork, stopping, hasThread, hasNews, order, unpacked );

#define FOR_LATER       1                       // "wanted" of those; urgent ones have more

static void *Room( void *memory )
{
    if ( !memory ) {
        Port_Stop( "no memory for the music of a mod" );
    }
    return memory;
}

/* ===== What is to be made ===== */

static made_t *FindSum( unsigned sum )
{
    made_t *of;

    for ( of = all; of && of->sum != sum; of = of->next ) {
    }
    return of;
}

static made_t *New( unsigned sum, const char *name )
{
    made_t *of = Room( calloc( 1, sizeof( *of ) ) );

    of->sum = sum;
    of->name = Room( strdup( name ) );
    pthread_mutex_lock( &lock );
    of->next = all;
    all = of;
    pthread_mutex_unlock( &lock );
    return of;
}

made_t *Made_Measure( const char *path, unsigned sum )
{
    made_t *of;

    sum = Port_Sum( Port_Sum( sum, "measure", 7 ), path, strlen( path ) );
    of = FindSum( sum );
    if ( !of ) {
        of = New( sum, strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path );
        of->path = Room( strdup( path ) );
    }
    return of;
}

static image_t *Image( const char *path )
{
    unsigned    sum = ModImage_Sum( path );
    image_t     *of;

    for ( of = images; of && ( of->sum != sum || strcmp( of->path, path ) ); of = of->next ) {
    }
    if ( !of ) {
        of = Room( calloc( 1, sizeof( *of ) ) );
        of->path = Room( strdup( path ) );
        of->sum = sum;
        of->next = images;
        images = of;
    }
    return of;
}

static void Need( image_t *of, const char *file, int isRaw )
{
    int i;

    for ( i = 0; i < of->needCount && ( of->needs[i].isRaw != isRaw || strcasecmp( of->needs[i].file, file ) ); i++ ) {
    }
    if ( i == of->needCount && i < MOST_NEEDS ) {
        of->needs[i].file = Room( strdup( file ) );
        of->needs[i].isRaw = isRaw;
        of->needCount++;
    }
}

made_t *Made_Piece( const modText_t *text, const modPiece_t *piece )
{
    const char      *path = text->discs[piece->disc].image;
    image_t         *image;
    otherPiece_t    of = piece->of;
    char            says[200];
    unsigned        sum;
    made_t          *made;
    int             i;

    if ( !path ) {
        return NULL;
    }
    image = Image( path );
    snprintf( says, sizeof( says ), "%d %08X %d %u %u %u %d %d %d %d %d %d %d %.4f %.4f %d ", MADE_EDITION, image->sum, of.kind, of.bank, of.samples, of.tunes, of.tune,
              of.echoKind, of.echoDepth, of.firstSector, of.lastSector, of.xaFile, of.xaChannel, of.from, of.to, of.isOnce );
    sum = Port_Sum( Port_Sum( 0, says, strlen( says ) ), of.file, strlen( of.file ) );
    made = FindSum( sum );
    if ( !made ) {
        pthread_mutex_lock( &lock );            // the thread reads what an image needs
        for ( i = 0; i < text->pieceCount; i++ ) {      // those that are not chosen too: a packed image is gone through once
            if ( text->pieces[i].disc == piece->disc && !text->pieces[i].isWrong ) {
                Need( image, text->pieces[i].of.file, text->pieces[i].of.kind == OTHER_XA );
            }
        }
        pthread_mutex_unlock( &lock );
        of.file = Room( strdup( piece->of.file ) );
        made = New( sum, piece->name );
        made->piece = of;
        made->image = image;
    }
    return made;
}

unsigned Made_Sum( const made_t *of )
{
    return of->sum;
}

/* ===== The cache ===== */

static void CacheFolder( char *to )
{
    size_t length = snprintf( to, PATH_MAX - 40, "%s", Mods_Folder() );

    while ( length > 1 && ( to[length - 1] == '/' || to[length - 1] == '\\' ) ) {
        to[--length] = 0;
    }
    strcat( to, "-cache" );
}

static void NameIn( const made_t *of, const char *end, char *to )
{
    CacheFolder( to );
    sprintf( to + strlen( to ), "/piece-%08X%s", of->sum, end );
}

static int WriteFile( const char *path, const void *head, unsigned headBytes, const void *data, unsigned bytes, const void *tail, unsigned tailBytes )
{
    char    part[PATH_MAX + 8];
    FILE    *file;
    int     done;

    snprintf( part, sizeof( part ), "%s.part", path );
    file = fopen( part, "wb" );
    done = file && fwrite( head, 1, headBytes, file ) == headBytes && fwrite( data, 1, bytes, file ) == bytes && fwrite( tail, 1, tailBytes, file ) == tailBytes;
    done = file && !fclose( file ) && done;
    if ( !done || rename( part, path ) ) {
        unlink( part );
        return 0;
    }
    return 1;
}

static int WriteLine( const made_t *of )
{
    char    path[PATH_MAX], line[200];
    int     length = snprintf( line, sizeof( line ), "edition %d level %.4f frames %d from %d to %d\n", MADE_EDITION, of->sound.level, of->sound.frames, of->sound.from, of->sound.to );

    NameIn( of, ".txt", path );
    return WriteFile( path, "", 0, line, length, "", 0 );
}

// How often the line of a piece in use is written again: MakeRoom goes by the age of the files.
#define FRESH           ( 24 * 60 * 60 )        // seconds

static int ReadKept( made_t *of )
{
    char        path[PATH_MAX], wav[PATH_MAX];
    FILE        *file;
    struct stat st;
    int         edition = 0, got;

    NameIn( of, ".txt", path );
    NameIn( of, ".wav", wav );
    file = fopen( path, "r" );
    if ( !file ) {
        return 0;
    }
    got = fscanf( file, "edition %d level %lf frames %d from %d to %d", &edition, &of->sound.level, &of->sound.frames, &of->sound.from, &of->sound.to );
    fclose( file );
    if ( got != 5 || edition != MADE_EDITION || of->sound.from < 0 || of->sound.to > of->sound.frames || ( of->sound.to && of->sound.from >= of->sound.to )
         || ( of->image && ModFile_Size( wav ) != WAV_HEAD + of->sound.frames * 4u + ( of->sound.to ? WAV_LOOP : 0 ) ) ) {
        return 0;
    }
    if ( !stat( path, &st ) && time( NULL ) - st.st_mtim.tv_sec > FRESH ) {
        WriteLine( of );
    }
    of->sound.file = of->image ? strdup( wav ) : NULL;
    return 1;
}

int Made_WriteWav( const char *path, const short *samples, int frames, int rate, int from, int to )
{
    unsigned    bytes = frames * 4;
    unsigned    head[WAV_HEAD / 4] = {
        0x46464952, 36 + bytes + ( to ? WAV_LOOP : 0 ), 0x45564157,                 // "RIFF", "WAVE"
        0x20746D66, 16, 1 | 2 << 16, rate, rate * 4, 4 | 16 << 16,                  // "fmt ": whole numbers, two sides
        0x61746164, bytes                                       // "data"
    };
    unsigned    loop[WAV_LOOP / 4] = { 0x6C706D73, WAV_LOOP - 8, 0, 0, 1000000000 / rate, 60, 0, 0, 0, 1, 0, 0, 0, from, to - 1, 0, 0 };      // "smpl"

    return WriteFile( path, head, sizeof( head ), samples, bytes, loop, to ? WAV_LOOP : 0 );
}

static int Keep( const made_t *of, const short *samples )
{
    char path[PATH_MAX];

    NameIn( of, ".wav", path );
    Package_MakeFolders( path );
    if ( samples && !Made_WriteWav( path, samples, of->sound.frames, SOUND_RATE, of->sound.from, of->sound.to ) ) {
        return 0;
    }
    return WriteLine( of );
}

static unsigned openSum;                        // of the packed image that is open: its files stay
STATE_OUT( "of the maker's thread", openSum );

// The files of a packed image: how many bytes they are, or away with them.
static long long FolderBytes( const char *path, int isToGo )
{
    char            name[PATH_MAX + 520];
    long long       bytes = 0;
    struct dirent   *entry;
    struct stat     st;
    DIR             *dir = opendir( path );

    while ( dir && ( entry = readdir( dir ) ) ) {
        snprintf( name, sizeof( name ), "%s/%s", path, entry->d_name );
        if ( *entry->d_name == '.' || stat( name, &st ) || !S_ISREG( st.st_mode ) ) {
            continue;
        }
        bytes += st.st_size;
        if ( isToGo ) {
            unlink( name );
        }
    }
    if ( dir ) {
        closedir( dir );
    }
    if ( isToGo ) {
        rmdir( path );
    }
    return bytes;
}

// Throws the oldest away until so many bytes more have room. What is chosen now stays.
static void MakeRoom( long long more )
{
    char            folder[PATH_MAX], path[PATH_MAX + 260], oldest[PATH_MAX + 260];
    struct dirent   *entry;
    struct stat     st;
    DIR             *dir;

    CacheFolder( folder );
    for ( ;; ) {
        long long   bytes = more;
        time_t      age = 0;

        *oldest = 0;
        dir = opendir( folder );
        while ( dir && ( entry = readdir( dir ) ) ) {
            unsigned    sum;
            made_t      *of;

            snprintf( path, sizeof( path ), "%s/%s", folder, entry->d_name );
            if ( stat( path, &st ) ) {
                continue;
            }
            if ( sscanf( entry->d_name, "disc-%8X", &sum ) == 1 && S_ISDIR( st.st_mode ) ) {
                bytes += FolderBytes( path, 0 );
                if ( sum != openSum && ( !age || st.st_mtim.tv_sec < age ) ) {
                    age = st.st_mtim.tv_sec;
                    strcpy( oldest, path );
                }
                continue;
            }
            if ( sscanf( entry->d_name, "piece-%8X", &sum ) != 1 || !strstr( entry->d_name, ".txt" ) ) {
                continue;
            }
            pthread_mutex_lock( &lock );
            of = FindSum( sum );
            pthread_mutex_unlock( &lock );
            if ( !( of && ( of->wanted || of->state == MADE_READY ) ) && ( !age || st.st_mtim.tv_sec < age ) ) {
                age = st.st_mtim.tv_sec;
                strcpy( oldest, path );
            }
            strcpy( strstr( path, ".txt" ), ".wav" );
            bytes += stat( path, &st ) ? 0 : st.st_size;
        }
        if ( dir ) {
            closedir( dir );
        }
        if ( bytes <= MOST_KEPT || !*oldest ) {
            return;
        }
        if ( strrchr( oldest, '/' )[1] == 'd' ) {
            FolderBytes( oldest, 1 );
            continue;
        }
        unlink( oldest );
        strcpy( strstr( oldest, ".txt" ), ".wav" );
        unlink( oldest );
    }
}

/* ===== Making it ===== */

static int MeasureFile( made_t *of )
{
    static short    some[AT_ONCE][2];
    loudFilter_t    lift[2], cut[2];
    double          sum = 0;
    soundFile_t     *file;
    int             rate, side, at = 0, got, i;
    STATE_OUT( "of the maker's thread", some );

    file = SoundFile_Open( of->path, of->why, sizeof( of->why ) );
    if ( !file ) {
        return 0;
    }
    rate = SoundFile_Info( file )->rate;
    for ( side = 0; side < 2; side++ ) {
        lift[side] = Loudness_Lift( 1681.974450955533, rate, 3.999843853973347, 0.7071752369554196 );
        cut[side] = Loudness_Cut( 38.13547087602444, rate, 0.5003270373238773 );
    }
    while ( !stopping && ( got = SoundFile_Read( file, at, some[0], AT_ONCE ) ) > 0 ) {
        for ( i = 0; i < got; i++ ) {
            for ( side = 0; side < 2; side++ ) {
                double y = Loudness_Step( &cut[side], Loudness_Step( &lift[side], some[i][side] / 32768.0 ) );

                sum += y * y;
            }
        }
        at += got;
    }
    SoundFile_Close( file );
    of->sound.frames = at;
    of->sound.level = at && sum > 0 ? -0.691 + 10 * log10( sum / at ) : LOUDNESS_NONE;
    if ( !stopping ) {
        Keep( of, NULL );                       // when that does not work it is measured anew next time
    }
    return !stopping;
}

static otherDisc_t  *disc;                      // stays open for the next piece...
static image_t      *discOf;                    // ...of this one
static image_t      *wrongImage;                // one that could not be opened, so that nobody waits for each of its pieces
static char         wrongWhy[160];
STATE_OUT( "of the maker's thread", disc, discOf, wrongImage, wrongWhy );

static int MakePiece( made_t *of )
{
    char            cache[PATH_MAX];
    otherSound_t    sound = { 0 };
    int             done;

    if ( of->image == wrongImage ) {
        snprintf( of->why, sizeof( of->why ), "%s", wrongWhy );
        return 0;
    }
    if ( discOf != of->image ) {
        ModImage_Close( disc );
        CacheFolder( cache );
        disc = ModImage_Open( of->image->path, cache, of->image->needs, of->image->needCount, &unpacked, &stopping, of->why, sizeof( of->why ) );
        discOf = disc ? of->image : NULL;
        openSum = disc ? ModImage_Sum( of->image->path ) : 0;
        if ( !disc ) {
            wrongImage = of->image;
            strcpy( wrongWhy, of->why );
            return 0;
        }
    }
    if ( !OtherMusic_Make( disc, &of->piece, USUAL_LEVEL, &stopping, &sound, of->why, sizeof( of->why ) ) ) {
        return 0;
    }
    of->sound.frames = sound.frames;
    of->sound.from = sound.to ? sound.from : 0;
    of->sound.to = sound.to;
    of->sound.level = sound.level;
    MakeRoom( sound.frames * 4LL );
    done = Keep( of, sound.samples );
    if ( !done ) {
        snprintf( of->why, sizeof( of->why ), "it cannot be kept in the folder beside that of the mods: %s", strerror( errno ) );
    }
    free( sound.samples );
    return done && ReadKept( of );
}

static made_t *Next( void )
{
    made_t *of, *best = NULL;

    for ( of = all; of; of = of->next ) {
        best = of->state == MADE_NOT_YET && of->wanted && ( !best || of->wanted > best->wanted ) ? of : best;
    }
    return best;
}

// With the lock, which it gives away for as long as it works.
static void DoOne( made_t *of )
{
    unsigned    began = Clock_Microseconds();
    int         done, isKept;

    inWork = of;
    pthread_mutex_unlock( &lock );
    isKept = done = ReadKept( of );
    if ( !done ) {
        done = of->image ? MakePiece( of ) : MeasureFile( of );
    }
    if ( !done ) {
        Log_Always( "mods: %s cannot be made: %s", of->name, of->why );
    } else if ( !isKept ) {
        Log_Always( "mods: %s: %.1f s, %.1f LUFS, %s in %u ms", of->name, (double)of->sound.frames / SOUND_RATE, of->sound.level, of->image ? "made" : "measured",
                    ( Clock_Microseconds() - began ) / 1000 );
    }
    pthread_mutex_lock( &lock );
    of->state = done ? MADE_READY : MADE_FAILED;
    inWork = NULL;
    hasNews = 1;
    pthread_cond_broadcast( &isDone );
}

static void *Work( void *unused )
{
    made_t *of;

    pthread_mutex_lock( &lock );
    while ( !stopping ) {
        of = Next();
        if ( of ) {
            DoOne( of );
        } else {
            pthread_cond_wait( &hasWork, &lock );
        }
    }
    pthread_cond_broadcast( &isDone );
    pthread_mutex_unlock( &lock );
    return NULL;
}

/* ===== For the others ===== */

static int BeginWork( void )                    // with the lock
{
    pthread_t thread;

    if ( !hasThread ) {
        hasThread = pthread_create( &thread, NULL, Work, NULL ) ? -1 : 1;
    }
    return hasThread > 0;
}

void Made_Want( made_t *of, int isUrgent )
{
    pthread_mutex_lock( &lock );
    of->wanted = isUrgent ? FOR_LATER + ++order : of->wanted ? of->wanted : FOR_LATER;
    if ( of->state == MADE_NOT_YET && BeginWork() ) {
        pthread_cond_signal( &hasWork );
    }
    pthread_mutex_unlock( &lock );
}

void Made_WantNone( void )
{
    made_t *of;

    pthread_mutex_lock( &lock );
    for ( of = all; of; of = of->next ) {
        of->wanted = 0;
    }
    pthread_mutex_unlock( &lock );
}

void Made_Await( made_t *of )
{
    Made_Want( of, 1 );
    pthread_mutex_lock( &lock );
    while ( of->state == MADE_NOT_YET && !stopping && hasThread > 0 ) {
        pthread_cond_wait( &isDone, &lock );
    }
    pthread_mutex_unlock( &lock );
}

int Made_HasNews( void )
{
    int has;

    pthread_mutex_lock( &lock );
    has = hasNews;
    hasNews = 0;
    pthread_mutex_unlock( &lock );
    return has;
}

int Made_Say( char *to, int size )
{
    const made_t    *of;
    int             left = 0;

    pthread_mutex_lock( &lock );
    for ( of = all; of; of = of->next ) {
        left += of->state == MADE_NOT_YET && of->wanted;
    }
    if ( left && unpacked >= 0 ) {
        snprintf( to, size, "Unpacking the image: %d%%", unpacked );
    } else if ( left ) {
        snprintf( to, size, "Making music: %d to go", left );
    }
    pthread_mutex_unlock( &lock );
    return left;
}

static int StateOf( const made_t *of )
{
    int state;

    pthread_mutex_lock( &lock );
    state = of->state;
    pthread_mutex_unlock( &lock );
    return state;
}

const madeSound_t *Made_Sound( const made_t *of )
{
    return of->image && StateOf( of ) == MADE_READY ? &of->sound : NULL;
}

int Made_Why( const made_t *of, char *to, int size )
{
    if ( StateOf( of ) != MADE_FAILED ) {
        return 0;
    }
    snprintf( to, size, "%.40s cannot be played: %s", of->name, of->why );
    return 1;
}

int Made_Finish( musicPiece_t *to )
{
    const made_t    *of = to->made;
    double          level = MusicLevel_Of( to->name ), loud;
    int             state = of ? StateOf( of ) : MADE_READY;

    if ( !of || state != MADE_READY ) {
        return state;
    }
    if ( of->sound.level > LOUDNESS_NONE ) {
        loud = to->loudness * pow( 10, ( ( level > LOUDNESS_NONE ? level : USUAL_LEVEL ) - of->sound.level ) / 20 );
        to->loudness = loud > LOUDEST ? LOUDEST : loud < 1 ? to->loudness > 0 : lrint( loud );
    }
    if ( of->image ) {
        free( to->path );
        to->path = strdup( of->sound.file );
        to->rate = SOUND_RATE;
        to->frames = of->sound.frames;
        // a tune says itself whether it repeats; recorded sound goes round as a sound file does
        to->repeats = to->repeats && ( of->sound.to || ( of->piece.kind == OTHER_XA && !strncmp( to->name, "tune-", 5 ) ) );
        to->from = to->repeats ? of->sound.from : 0;
        to->to = to->repeats && of->sound.to ? of->sound.to : of->sound.frames;
    }
    to->made = NULL;
    return MADE_READY;
}

void Made_Stop( void )
{
    int i;

    stopping = 1;
    pthread_mutex_lock( &lock );
    pthread_cond_broadcast( &hasWork );
    pthread_mutex_unlock( &lock );
    for ( i = 0; i < 2000 && hasThread > 0; i++ ) {     // it ends within a blink; a disk that is gone may not hold the program
        int busy;

        pthread_mutex_lock( &lock );
        busy = inWork != NULL;
        pthread_mutex_unlock( &lock );
        if ( !busy ) {
            return;
        }
        Clock_Pause();
    }
}
