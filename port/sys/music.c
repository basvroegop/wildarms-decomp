// music.c -- sound files of a mod in place of pieces of the game's music
//
// The game's own piece plays on all the while, only that nobody hears it: the sequencer's voices are left out where the chip adds them up
// (spu.c), the disc's samples are put aside (stream.c), and the file's come in their place. So whatever the game does with its music it does
// as ever. It has the same voices for its sounds, asks the disc how far a piece is and gets the same answer, fades by the same steps, and a
// save state holds what it always held. The file only follows: it begins and stops with the piece, and is as loud as the piece is.
//
// A piece goes by its name, not by a number of the game's: "tune-" and a sum of its notes (port/psyq/tune.c), so that the versions of one
// tune in many maps are one piece, or "disc-", the file on the disc and the channel in it (stream.c).
//
// The player can choose other files while a piece plays, and some have to be made first (modmade.c). So a player here has a copy of its own of what it plays. When
// something is another one, the sequencer and the stream are asked to look anew: what is still the same goes on, and the rest begins.
//
// A third player is for the page of the mods: it lets a file be heard while the player chooses, and what the game plays is silent as long.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "modmade.h"
#include "mods.h"
#include "music.h"
#include "../include/state.h"

#define FADE            512                     // samples, 12 ms: so that nothing ends or begins in the middle of a wave
#define GAIN_FADE       735                     // from one loudness to the next: one tick of the game's fades
#define AT_ONCE         256
#define FAR             ( 1LL << 40 )           // samples. No piece plays that long
#define PREVIEW         MUSIC_PLAYERS           // the third one
#define PREVIEW_FADE    6000                    // samples from the game's sound to that of the page and back

typedef struct {
    int         isOn;
    musicPiece_t piece;                         // with a path of its own
    long long   played;                         // samples since its beginning
    float       gain[2], wanted[2];             // of the two sides
    int         isMono;
    int         swell;                          // samples of FADE that it has come up again
    int         isHeld;
    float       tail[FADE][2];                  // the end of what played before, dying away
    int         tailAt;
} player_t;

static musicPiece_t     *inForce;
static int              count;
static player_t         players[MUSIC_PLAYERS + 1] = { { .tailAt = FADE }, { .tailAt = FADE }, { .tailAt = FADE, .gain = { 1, 1 }, .wanted = { 1, 1 } } };
static musicPiece_t     preview;                // that the page wants, with a path of its own
static int              previewIsWanted, previewShare;          // of PREVIEW_FADE

STATE_OUT( "files of a mod; a state has a part of its own for how far they are (Music_Keep)", inForce, count, players, preview, previewIsWanted, previewShare );

/* ===== Names ===== */

// "tune-4958D3BD", "disc-M00-1", in whatever letters. to: MUSIC_NAME.
int Music_ReadName( const char *text, char *to )
{
    int i, digits;

    if ( strlen( text ) >= MUSIC_NAME ) {
        return 0;
    }
    for ( i = 0; text[i]; i++ ) {
        to[i] = text[i] >= 'a' && text[i] <= 'z' ? text[i] - 'a' + 'A' : text[i];
    }
    to[i] = 0;
    if ( !strncmp( to, "TUNE-", 5 ) ) {
        memcpy( to, "tune-", 5 );
        digits = strspn( to + 5, "0123456789ABCDEF" );
        return digits == 8 && !to[5 + digits];
    }
    if ( !strncmp( to, "DISC-", 5 ) ) {
        memcpy( to, "disc-", 5 );
        digits = strspn( to + 5, "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ_" );
        return digits && to[5 + digits] == '-' && to[6 + digits] >= '0' && to[6 + digits] <= '9' && strspn( to + 6 + digits, "0123456789" ) == strlen( to + 6 + digits );
    }
    return 0;
}

static int Find( const char *name )
{
    int i;

    for ( i = 0; i < count && strcmp( inForce[i].name, name ); i++ ) {
    }
    return i < count ? i : -1;
}

int Music_HasAny( void )
{
    return count > 0;
}

/* ===== What is in force ===== */

// Copies what it says, with a path of its own.
static void Take( musicPiece_t *to, const musicPiece_t *from )
{
    char *path = from->path ? strdup( from->path ) : NULL;

    free( to->path );
    *to = *from;
    to->path = path;
}

// Whether it can play now. Else it is ordered, unless it has failed; a run with --fast waits for it.
static int IsReady( musicPiece_t *of )
{
    if ( of->made && Made_Finish( of ) == MADE_NOT_YET ) {
        if ( clockFast ) {
            Made_Await( of->made );
            Made_Finish( of );
        } else {
            Made_Want( of->made, 1 );
        }
    }
    return !of->made;
}

void Music_SetForce( content_t *const *mods, int modCount )
{
    int i, k;

    while ( count ) {
        free( inForce[--count].path );
    }
    Made_WantNone();
    for ( i = 0; i < modCount; i++ ) {
        for ( k = 0; k < mods[i]->musicCount; k++ ) {
            const musicPiece_t  *from = &mods[i]->music[k];
            int                 at = Find( from->name );
            musicPiece_t        *more = at < 0 ? realloc( inForce, ( count + 1 ) * sizeof( *more ) ) : inForce;

            if ( !more ) {
                break;
            }
            inForce = more;
            if ( at < 0 ) {
                at = count++;
                memset( &inForce[at], 0, sizeof( inForce[at] ) );
            }
            Take( &inForce[at], from );
        }
    }
    for ( i = 0; i < count; i++ ) {
        if ( inForce[i].made && Made_Finish( &inForce[i] ) == MADE_NOT_YET ) {
            Made_Want( inForce[i].made, 0 );    // ahead of time: so it is there when the game begins it
        }
    }
    if ( count ) {
        Log_Always( "music: %d pieces of the game's music have a file of a mod", count );
    }
}

void Music_LookAnew( void )
{
    Sequence_FilesChanged();
    Stream_FilesChanged();
}

int Music_Plays( int player, const char *name )
{
    int which = Find( name );

    return which >= 0 && players[player].isOn && !strcmp( players[player].piece.name, name ) && players[player].piece.sum == inForce[which].sum;
}

/* ===== Playing ===== */

static void Begin( int player, const musicPiece_t *of, long long played )
{
    player_t *p = &players[player];

    Take( &p->piece, of );
    p->isOn = 1;
    p->played = played < 0 ? 0 : played > FAR ? FAR : played;
    p->swell = p->played ? 0 : FADE;            // a beginning is not to lose its first blow
    p->gain[0] = p->wanted[0];
    p->gain[1] = p->wanted[1];
    Feed_Begin( player, &p->piece, p->played );
    Log_Print( LOG_SND, "music: %s%s plays from %s, from %.2f s on", player == PREVIEW ? "on the page " : "", of->name, of->path, (double)p->played / SOUND_RATE );
}

int Music_Start( int player, const char *name, long long played )
{
    int which = Find( name );

    Music_Stop( player );
    if ( which < 0 || !IsReady( &inForce[which] ) ) {
        return 0;
    }
    Begin( player, &inForce[which], played );
    return 1;
}

static void Add( player_t *p, int *to, const short *from, int n )
{
    float   loudness = p->piece.loudness / 100.0f;
    int     side;

    for ( ; n > 0; n--, to += 2, from += 2 ) {
        float loud = p->swell < FADE ? loudness * p->swell++ / FADE : loudness;

        for ( side = 0; side < 2; side++ ) {
            float step = 1.0f / GAIN_FADE, away = p->wanted[side] - p->gain[side];

            p->gain[side] += away > step ? step : away < -step ? -step : away;
            to[side] += ( p->isMono ? ( from[0] + from[1] ) / 2 : from[side] ) * p->gain[side] * loud;
        }
    }
}

// What was to come next dies away.
static void KeepTail( int player )
{
    player_t    *p = &players[player];
    short       some[FADE][2];
    int         sum[FADE][2] = { 0 }, n, i;

    n = Feed_Take( player, some[0], FADE );
    Add( p, sum[0], some[0], n );
    for ( i = 0; i < FADE; i++ ) {
        float loud = 1 - (float)i / FADE;

        p->tail[i][0] = sum[i][0] * loud;
        p->tail[i][1] = sum[i][1] * loud;
    }
    p->tailAt = 0;
}

void Music_Stop( int player )
{
    player_t *p = &players[player];

    if ( p->isOn ) {
        if ( !p->isHeld ) {
            KeepTail( player );
        }
        p->isOn = 0;
        Feed_End( player );
    }
}

void Music_SetGain( int player, float left, float right, int isMono )
{
    player_t *p = &players[player];

    p->wanted[0] = left;
    p->wanted[1] = right;
    p->isMono = isMono;
}

void Music_Hold( int player, int on )
{
    player_t *p = &players[player];

    if ( p->isOn && on && !p->isHeld ) {
        KeepTail( player );
        p->swell = 0;
    }
    p->isHeld = on;
}

void Music_Render( int player, int *to, int n )
{
    player_t    *p = &players[player];
    short       some[AT_ONCE][2];
    int         i, got;

    for ( i = 0; i < n && p->tailAt < FADE; i++, p->tailAt++ ) {
        to[i * 2] += p->tail[p->tailAt][0];
        to[i * 2 + 1] += p->tail[p->tailAt][1];
    }
    while ( n > 0 && p->isOn && !p->isHeld ) {
        int want = n < AT_ONCE ? n : AT_ONCE;

        got = Feed_Take( player, some[0], want );
        Add( p, to, some[0], got );
        p->played += got;
        if ( got < want ) {                     // it is over, or the disk is slow
            p->swell = p->played ? 0 : p->swell;
            break;
        }
        to += got * 2;
        n -= got;
    }
}

int Music_IsHeard( int player )
{
    return players[player].isOn || players[player].tailAt < FADE;
}

int Music_HasFailed( int player )
{
    return players[player].isOn && Feed_HasFailed( player );
}

/* ===== The page of the mods ===== */

void Music_Preview( const musicPiece_t *of )
{
    Music_Stop( PREVIEW );
    previewIsWanted = of != NULL;
    if ( of ) {
        Take( &preview, of );
        if ( IsReady( &preview ) ) {
            Begin( PREVIEW, &preview, 0 );
        }
    }
}

int Music_PreviewState( void )
{
    if ( !previewIsWanted ) {
        return PREVIEW_OFF;
    }
    if ( players[PREVIEW].isOn ) {
        return Feed_HasFailed( PREVIEW ) ? PREVIEW_FAILED : Feed_IsOver( PREVIEW ) ? PREVIEW_OVER : PREVIEW_PLAYS;
    }
    return preview.made && Made_Finish( &preview ) != MADE_FAILED ? PREVIEW_WAITS : PREVIEW_FAILED;
}

int Music_PreviewIsHeard( void )
{
    return previewShare > 0 || players[PREVIEW].isOn || players[PREVIEW].tailAt < FADE;
}

void Music_RenderPreview( short *samples, int n )
{
    int sum[2 * AT_ONCE], isOn = Music_PreviewState() == PREVIEW_PLAYS, all, i;

    for ( ; n > 0; n -= all ) {
        all = n < AT_ONCE ? n : AT_ONCE;
        memset( sum, 0, all * 2 * sizeof( sum[0] ) );
        Music_Render( PREVIEW, sum, all );
        for ( i = 0; i < all * 2; i++ ) {
            int sample = samples[i] * ( PREVIEW_FADE - previewShare ) / PREVIEW_FADE + sum[i];

            samples[i] = sample > 32767 ? 32767 : sample < -32768 ? -32768 : sample;
            if ( i % 2 ) {
                previewShare += isOn ? previewShare < PREVIEW_FADE : -( previewShare > 0 );
            }
        }
        samples += all * 2;
    }
}

// Called with every vertical blank: something may have been made.
void Music_Frame( void )
{
    if ( !Made_HasNews() ) {
        return;
    }
    if ( previewIsWanted && !players[PREVIEW].isOn && IsReady( &preview ) ) {
        Begin( PREVIEW, &preview, 0 );
    }
    Music_LookAnew();
}

/* ===== Save states ===== */

typedef struct {
    char        name[MUSIC_NAME];               // "": nothing
    long long   played;
} kept_t;

static kept_t   kept[MUSIC_PLAYERS];            // what a state says, for when its pieces begin
STATE_OUT( "while a state is taken up", kept );

int Music_Keep( void *to )
{
    kept_t  now[MUSIC_PLAYERS] = { 0 };
    int     i, any = 0;

    for ( i = 0; i < MUSIC_PLAYERS; i++ ) {
        if ( players[i].isOn && !Feed_HasFailed( i ) ) {
            strcpy( now[i].name, players[i].piece.name );
            now[i].played = players[i].played;
            any = 1;
        }
    }
    if ( any && to ) {
        memcpy( to, now, sizeof( now ) );
    }
    return any ? sizeof( now ) : 0;
}

void Music_GiveKept( const void *from, unsigned size )
{
    int i;

    memset( kept, 0, sizeof( kept ) );
    if ( from && size == sizeof( kept ) ) {
        memcpy( kept, from, size );
    }
    for ( i = 0; i < MUSIC_PLAYERS; i++ ) {
        kept[i].name[MUSIC_NAME - 1] = 0;
        Music_Stop( i );
    }
}

// As Music_Start, for a piece in the middle: guess is where the game's own is, for a state that says nothing.
int Music_GoOn( int player, const char *name, long long guess )
{
    if ( !strcmp( kept[player].name, name ) ) {
        guess = kept[player].played;
    }
    *kept[player].name = 0;
    return Music_Start( player, name, guess );
}
