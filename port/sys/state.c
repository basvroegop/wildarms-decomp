// state.c -- save states: the whole game as it is at one moment, kept and taken up again
//
// The moment is always the same one: the game's main loop has put a picture together and waits for the screen (VSync, port/psyq/libetc.c).
// There it has called nothing of its own, so there is nothing on its stack that has to be kept, and none of its values is in a
// register. When a state is taken up the loop goes on as if it had just waited, only with other memory. One thing of the loop's
// lives longer than that: it goes to and fro between two pictures. So a state waits until the running game has come to the same one.
//
// A state has: the console's memory, its scratch pad and its video memory; the variables of the libraries and of the port that belong to
// the game, by their names (../include/state.h says which); what has been seen of the maps; the wider picture; and the vertical
// blank it was at. All of that is one row of "chunks", each with a name, a version and a size.
//
// It does not have:
// - the memory cards. A state that is taken up must not bring back an old card, and a save made afterwards goes to the card as it is. The game
//   has no picture of a card in its memory that lasts: each of its screens for cards reads the directory anew. So no state is made while
//   one of those is open (Moment_Objection), and files on a card that such a screen had open are closed when a state is taken up.
// - settings, and what follows from them: a state looks and sounds as the player has set it now.
// - addresses of ours. The game's functions stand in its memory by the console's addresses (modtool.c), the port's own variables have
//   none that are kept. The jumps to our functions, which the disc layer writes into the game's code, and main's setjmp are the running program's.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "seen.h"
#include "state.h"
#include "../include/moment.h"
#include "../include/state.h"

#define NAME_SIZE       56
#define PATIENCE        600                     // pictures that a request waits for a good moment

typedef struct {
    char        name[NAME_SIZE];
    unsigned    size;
    short       kind, version;
} chunk_t;                                      // and then its bytes, up to a multiple of 8

typedef struct {
    int         blank;                          // Clock_VBlanks
    moment_t    moment;
} when_t;

extern const statePart_t    __start_state_parts[], __stop_state_parts[];        // from the linker

/* ===== Chunks ===== */

static void *AddChunk( stateBody_t *to, const char *name, int kind, int version, unsigned size )
{
    unsigned    whole = sizeof( chunk_t ) + ( ( size + 7 ) & ~7 );
    chunk_t     *chunk;

    if ( to->size + whole > to->room ) {
        unsigned char *more = realloc( to->data, to->size + whole + 0x100000 );

        if ( !more ) {
            Port_Stop( "no memory for a save state" );
        }
        to->data = more;
        to->room = to->size + whole + 0x100000;
    }
    chunk = (chunk_t *)( to->data + to->size );
    memset( chunk, 0, sizeof( *chunk ) );
    memset( to->data + to->size + whole - 8, 0, 8 );
    snprintf( chunk->name, sizeof( chunk->name ), "%s", name );
    chunk->size = size;
    chunk->kind = kind;
    chunk->version = version;
    to->size += whole;
    return chunk + 1;
}

// The next one, or NULL at the end; at begins with 0.
static const chunk_t *NextChunk( const stateBody_t *in, unsigned *at )
{
    const chunk_t   *chunk = (const chunk_t *)( in->data + *at );
    unsigned        left = in->size - *at;

    if ( left < sizeof( *chunk ) || chunk->size > left - sizeof( *chunk ) ) {
        return NULL;
    }
    *at += sizeof( *chunk ) + ( ( chunk->size + 7 ) & ~7 );
    return chunk;
}

static const chunk_t *FindChunk( const stateBody_t *in, const char *name )
{
    const chunk_t   *chunk;
    unsigned        at = 0;

    while ( ( chunk = NextChunk( in, &at ) ) && strcmp( chunk->name, name ) ) {
    }
    return chunk;
}

/* ===== The console's memories ===== */

enum { AREA_MEMORY, AREA_SCRATCH, AREA_VIDEO, AREAS };

static const struct { const char *name; unsigned size; } areas[AREAS] = {
    { "memory", RAM_SIZE }, { "scratch pad", SCRATCH_SIZE }, { "video memory", VRAM_H * VRAM_W * 2 }
};

static void *AreaAt( int area )
{
    return area == AREA_MEMORY ? (void *)RAM_BASE : area == AREA_SCRATCH ? (void *)SCRATCH_BASE : keptVram ? (void *)keptVram : (void *)vram;
}

/* ===== The parts ===== */

static const char *PartName( const statePart_t *part )
{
    return strncmp( part->name, "port/", 5 ) ? part->name : part->name + 5;
}

static void *PartAt( const statePart_t *part )
{
    return part->kind == STATE_IS_MEMORY ? *(void **)part->at : part->at;
}

// What they are at the start: for a part that a state does not have, because it is from an older build
static unsigned char    *startValues;

void State_Init( void )
{
    const statePart_t   *part;
    unsigned            size = 0;

    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        size += part->kind == STATE_IS_OUT ? 0 : part->size;
    }
    startValues = malloc( size );
    for ( part = __start_state_parts, size = 0; part < __stop_state_parts; part++ ) {
        if ( part->kind != STATE_IS_OUT ) {
            memcpy( startValues + size, PartAt( part ), part->size );
            size += part->size;
        }
    }
}

static const unsigned char *StartValue( const statePart_t *of )
{
    const statePart_t   *part;
    unsigned            at = 0;

    for ( part = __start_state_parts; part < of; part++ ) {
        at += part->kind == STATE_IS_OUT ? 0 : part->size;
    }
    return startValues + at;
}

/* ===== Keeping and taking up ===== */

static momentPlaces_t   places;

void State_KeepIn( stateBody_t *to )
{
    const statePart_t   *part;
    unsigned            began = Clock_Microseconds();
    when_t              *when;
    int                 i;

    to->size = 0;
    when = AddChunk( to, "when", STATE_IS_PART, 1, sizeof( *when ) );
    memset( when, 0, sizeof( *when ) );
    when->blank = Clock_VBlanks();
    Moment_Read( &when->moment );
    Sound_Lock();
    for ( i = 0; i < AREAS; i++ ) {
        memcpy( AddChunk( to, areas[i].name, STATE_IS_CONSOLE, 1, areas[i].size ), AreaAt( i ), areas[i].size );
    }
    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        if ( part->kind != STATE_IS_OUT ) {
            memcpy( AddChunk( to, PartName( part ), part->kind, part->version, part->size ), PartAt( part ), part->size );
        }
    }
    Sound_Unlock();
    if ( Stage_Keep( NULL ) ) {
        Stage_Keep( AddChunk( to, "wider picture", STATE_IS_PART, 1, Stage_Keep( NULL ) ) );
    }
    i = Seen_Keep( NULL );
    Seen_Keep( AddChunk( to, "seen maps", STATE_IS_PART, 1, i ) );
    Log_Print( LOG_SYS, "state: kept, %u bytes, %u us", to->size, Clock_Microseconds() - began );
}

// Why a state cannot be taken up, or NULL. Nothing has been touched yet.
static const char *Objection( const stateBody_t *from )
{
    static char         text[200];
    const statePart_t   *part;
    const chunk_t       *chunk = FindChunk( from, "when" );
    int                 i;

    if ( !chunk || chunk->size != sizeof( when_t ) || chunk->version != 1 ) {
        return "the state is damaged";
    }
    for ( i = 0; i < AREAS; i++ ) {
        chunk = FindChunk( from, areas[i].name );
        if ( !chunk || chunk->size != areas[i].size ) {
            return "the state is damaged";
        }
    }
    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        chunk = part->kind == STATE_IS_OUT ? NULL : FindChunk( from, PartName( part ) );
        if ( chunk && ( chunk->version != part->version || chunk->size != part->size ) ) {
            snprintf( text, sizeof( text ), "the state is from another version of the port: %s has version %d and %u bytes, not %d and %u",
                      chunk->name, chunk->version, chunk->size, part->version, part->size );
            return text;
        }
    }
    return NULL;
}

static void TakeParts( const stateBody_t *from )
{
    const statePart_t   *part;

    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        const chunk_t *chunk;

        if ( part->kind == STATE_IS_OUT ) {
            continue;
        }
        chunk = FindChunk( from, PartName( part ) );
        if ( !chunk ) {
            Log_Always( "state: it has no %s, which begins anew", PartName( part ) );
        }
        memcpy( PartAt( part ), chunk ? (const void *)( chunk + 1 ) : StartValue( part ), part->size );
    }
}

// The game goes on with this. NULL, or why not: then nothing has happened.
const char *State_TakeFrom( const stateBody_t *from )
{
    const char      *wrong = Objection( from );
    unsigned        began = Clock_Microseconds();
    unsigned char   jump[64];
    const when_t    *when;
    const chunk_t   *chunk;
    int             i;

    if ( wrong ) {
        return wrong;
    }
    when = (const when_t *)( FindChunk( from, "when" ) + 1 );
    Rush_Cover();                                       // the first pictures lack what only the port draws: they are not seen yet
    Buttons_TakenUp();
    Sound_Lock();
    memcpy( jump, (void *)places.jump, places.jumpSize );
    for ( i = 0; i < AREAS; i++ ) {
        memcpy( AreaAt( i ), FindChunk( from, areas[i].name ) + 1, areas[i].size );
    }
    memcpy( (void *)places.jump, jump, places.jumpSize );
    TakeParts( from );
    Clock_GoOnFrom( when->blank );
    Music_TakenUp();
    Sound_TakenUp();
    Sound_Unlock();
    chunk = FindChunk( from, "wider picture" );
    Stage_TakeUp( chunk ? chunk + 1 : NULL, chunk ? chunk->size : 0 );
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_ROWS - 1 );
    chunk = FindChunk( from, "seen maps" );
    Seen_TakeUp( chunk ? (const void *)( chunk + 1 ) : NULL, chunk ? chunk->size : 0 );
    MiniMap_TakenUp();
    Wide_TakenUp();
    Corner_Forget();
    CardFiles_Forget();
    Display_TakenUp();
    Input_IgnoreHeld();
    Log_Print( LOG_SYS, "state: taken up, %u us", Clock_Microseconds() - began );
    return NULL;
}

/* ===== The moment for it ===== */

static struct {
    stateBody_t *body;                          // NULL: nothing is asked
    int         isTake;
    int         waited;
    void        (*then)( const char *wrong );
} asked;

static void Ask( stateBody_t *body, int isTake, void (*then)( const char *wrong ) )
{
    asked.body = body;
    asked.isTake = isTake;
    asked.waited = 0;
    asked.then = then;
}

void State_AskKeep( stateBody_t *to, void (*then)( const char *wrong ) )
{
    Ask( to, 0, then );
}

void State_AskTake( stateBody_t *from, void (*then)( const char *wrong ) )
{
    Ask( from, 1, then );
}

int State_IsAsked( void )
{
    return asked.body != NULL;
}

// What stands in the way now, or NULL.
static const char *NotNow( void )
{
    const char *objection;

    if ( rushing || sidesRunning || Screen_ShowsFilm() ) {
        return "the game is in the middle of something";
    }
    if ( Card_IsBusy() ) {
        return "a memory card is being written";
    }
    if ( asked.isTake ) {
        const chunk_t *memory = FindChunk( asked.body, "memory" );

        return !memory || *(int *)( (char *)( memory + 1 ) + ( places.buffer - RAM_BASE ) ) == *(int *)places.buffer ? NULL : "the other picture";
    }
    objection = Moment_Objection();
    return objection ? objection : !Program_IsPlayed() ? "no game has begun" : NULL;
}

// At each picture of the game's main loop.
static void Look( void )
{
    const char *wrong;

    Moment_Places( &places );
    StateTest_Frame();
    if ( !asked.body ) {
        return;
    }
    wrong = NotNow();
    if ( wrong && ++asked.waited < PATIENCE ) {
        return;
    }
    if ( !wrong && asked.isTake ) {
        wrong = State_TakeFrom( asked.body );
    } else if ( !wrong ) {
        State_KeepIn( asked.body );
    }
    asked.body = NULL;
    asked.then( wrong );
}

int State_Frame( const void *frame, int mode )
{
    if ( !Program_IsInLoop( frame ) ) {
        return mode;
    }
    Port_Apart( Look );
    return *(const int *)places.vsyncMode;
}

/* ===== For the scripted player (play.c) ===== */

static stateBody_t  kept[STATE_SLOTS];

static void Said( const char *wrong )
{
    if ( wrong ) {
        Log_Always( "state: not done: %s", wrong );
    }
}

void State_KeepSlot( int slot )
{
    State_AskKeep( &kept[slot], Said );
}

int State_TakeSlot( int slot )
{
    if ( !kept[slot].size ) {
        return 0;
    }
    State_AskTake( &kept[slot], Said );
    return 1;
}

/* ===== For the tests ===== */

// Whether a word is an address of our program. A part that has one is not what it says it is (../include/state.h), or a number happens to
// look like it.
extern char     __start_program_data[], _end[];

int State_CountAddresses( const stateBody_t *in )
{
    const chunk_t   *chunk;
    unsigned        at = 0, i;
    int             found = 0;

    while ( ( chunk = NextChunk( in, &at ) ) ) {
        const unsigned *word = (const unsigned *)( chunk + 1 );

        if ( chunk->kind != STATE_IS_PART && chunk->kind != STATE_IS_CONSOLE ) {
            continue;
        }
        if ( !strcmp( chunk->name, areas[AREA_MEMORY].name ) || !strcmp( chunk->name, areas[AREA_VIDEO].name ) ) {
            continue;                                   // too much else in there looks like one
        }
        for ( i = 0; i < chunk->size / 4; i++ ) {
            if ( word[i] >= 0x401000 && word[i] < (unsigned)_end ) {
                Log_Always( "state: %s +0x%X: 0x%08X may be an address of ours", chunk->name, i * 4, word[i] );
                found++;
            }
        }
    }
    return found;
}
