// state.c -- save states: the whole game as it is at one moment, kept and taken up again
//
// The moment is always the same one: the game's main loop has put a picture together and waits for the screen (VSync, port/psyq/libetc.c).
// There it has called nothing of its own, so there is nothing on its stack that has to be kept, and none of its values is in a
// register. When a state is taken up the loop goes on as if it had just waited, only with other memory. One thing of the loop's
// lives longer than that: it goes to and fro between two pictures. So a state waits until the running game has come to the same one.
//
// A state has: the console's memory, its scratch pad and its video memory; the variables of the libraries and of the port that belong to
// the game, by their names (../include/state.h says which); what has been seen of the maps; and the vertical blank it was at. All of that is one row of "chunks", each with a name, a version and a size.
//
// It does not have:
// - the memory cards. A state that is taken up must not bring back an old card, and a save made afterwards goes to the card as it is. The game
//   has no picture of a card in its memory that lasts: each of its screens for cards reads the directory anew. So no state is made while
//   one of those is open (Moment_Objection), and files on a card that such a screen had open are closed when a state is taken up.
// - settings, and what follows from them: a state looks and sounds as the player has set it now.
// - what the port draws for the player beside the console's picture: the finer and the wider one, the pictures between two of a battle's, the
//   maps. That begins anew with the game's next pictures, and the picture from before the state stays until it has (Rush_Cover).
// - addresses of ours, so that another build can take it up, on another system too. The game's functions stand in its memory by the console's
//   addresses (modtool.c), and no variable of the port's that is kept has one. The jumps to our functions, which the disc layer writes into the
//   game's code, are kept as what they lead to (Module_TakeJumps). What port/game/ has put into the game's list of primitives is taken out of
//   it. main's setjmp is the running program's. What can still be there are remains that the game has copied from its stack and never uses.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "seen.h"
#include "state.h"
#include "../include/moment.h"
#include "../include/state.h"
#include "../game/idle.h"

#define PATIENCE        600                     // pictures that a request waits for a good moment
#define OWN_LOOP        8                       // the same, for the end of a loop that is not the game's main one

typedef struct {
    int         blank;                          // Clock_VBlanks
    moment_t    moment;
} when_t;

extern const statePart_t    __start_state_parts[], __stop_state_parts[];        // from the linker

/* ===== Chunks ===== */

static void *AddChunk( stateBody_t *to, const char *name, int kind, int version, unsigned size )
{
    unsigned    whole = sizeof( stateChunk_t ) + ( ( size + 7 ) & ~7 );
    stateChunk_t    *chunk;

    if ( to->size + whole > to->room ) {
        unsigned char *more = realloc( to->data, to->size + whole + 0x100000 );

        if ( !more ) {
            Port_Stop( "no memory for a save state" );
        }
        to->data = more;
        to->room = to->size + whole + 0x100000;
    }
    chunk = (stateChunk_t *)( to->data + to->size );
    memset( chunk, 0, sizeof( *chunk ) );
    memset( to->data + to->size + whole - 8, 0, 8 );
    snprintf( chunk->name, sizeof( chunk->name ), "%s", name );
    chunk->size = size;
    chunk->kind = kind;
    chunk->version = version;
    to->size += whole;
    return chunk + 1;
}

const stateChunk_t *State_NextChunk( const stateBody_t *in, unsigned *at )
{
    const stateChunk_t  *chunk = (const stateChunk_t *)( in->data + *at );
    unsigned        left = *at < in->size ? in->size - *at : 0;          // the last one may lack what fills it up

    if ( left < sizeof( *chunk ) || chunk->size > left - sizeof( *chunk ) ) {
        return NULL;
    }
    *at += sizeof( *chunk ) + ( ( chunk->size + 7 ) & ~7 );
    return chunk;
}

const stateChunk_t *State_FindChunk( const stateBody_t *in, const char *name )
{
    const stateChunk_t  *chunk;
    unsigned        at = 0;

    while ( ( chunk = State_NextChunk( in, &at ) ) && strcmp( chunk->name, name ) ) {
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

#define JUMPS       "jumps"                         // jump_t
#define MUSIC       "music"                         // the files of a mod that play (music.c); only in states that were made while one did
#define PROGRESS    "achievements"                  // the library's own (achieve.c); only in states that were made with it on

// Parts that were laid out in another way before: what makes today's out of such a one, so that the states of then can still be taken up. When
// a part gets the next version its old one goes in here, or states with it are refused.
typedef struct {
    const char  *name;
    int         version;
    unsigned    size;
    void        (*turn)( const void *from, void *to );
} olderPart_t;

#ifdef OTHER_BUILD                                  // port/Makefile, "other": the tests have one that differs in this too
static void TurnTestPart( const void *from, void *to )
{
    memcpy( to, from, 2 * sizeof( int ) );
    ( (int *)to )[2] = 7;
}
#endif

// "Controller Config." while it is open (port/game/controller.c): the game's six rows, then the port's, of which that of the maps was the last.
// Those between are one row now, and it gets what is in force, as the two of quick save and quick load do, which are new.
static void TurnRows( const void *from, void *to, int last )
{
    memcpy( to, from, 6 * 2 * sizeof( int ) );
    memcpy( (int *)to + 6 * 2, speedButtons, sizeof( speedButtons ) );
    memcpy( (int *)to + 7 * 2, (const int *)from + last * 2, 2 * sizeof( int ) );
    memcpy( (int *)to + 8 * 2, quickSaveButtons, sizeof( quickSaveButtons ) );
    memcpy( (int *)to + 9 * 2, quickLoadButtons, sizeof( quickLoadButtons ) );
}

static void TurnEightRows( const void *from, void *to )
{
    TurnRows( from, to, 7 );
    memcpy( (int *)to + 6 * 2, (const int *)from + 6 * 2, 2 * sizeof( int ) );
}

static void TurnNineRows( const void *from, void *to )
{
    TurnRows( from, to, 8 );
}

static void TurnTenRows( const void *from, void *to )
{
    TurnRows( from, to, 9 );
}

static const olderPart_t    olderParts[] = {
    { "game/controller.c:buttons", 1, 9 * 2 * sizeof( int ), TurnNineRows },
    { "game/controller.c:buttons", 2, 10 * 2 * sizeof( int ), TurnTenRows },
    { "game/controller.c:buttons", 3, 8 * 2 * sizeof( int ), TurnEightRows },
#ifdef OTHER_BUILD
    { "sys/statetest.c:testPart", 1, 2 * sizeof( int ), TurnTestPart },
#endif
    { NULL }
};

static const olderPart_t *OlderPart( const stateChunk_t *chunk )
{
    const olderPart_t *older = olderParts;

    while ( older->name && ( strcmp( older->name, chunk->name ) || older->version != chunk->version || older->size != chunk->size ) ) {
        older++;
    }
    return older->name ? older : NULL;
}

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

/* ===== What must not get out of this program ===== */

static momentPlaces_t   places;

#define NEXT( tag )         ( ( tag ) & 0xFFFFFF )
#define LAST_TAG            0xFFFFFF
#define LONGEST_LIST        100000

// The list that the game has put together, in a copy of its memory, without the primitives that port/game/ has added to it: those lie in
// variables of ours. The game's own list is as it was.
static void TakeOutOurs( unsigned char *memory, unsigned tagAt )
{
    unsigned    *tag = (unsigned *)( memory + ( tagAt - RAM_BASE ) ), next = NEXT( *tag );
    int         i;

    for ( i = 0; i < LONGEST_LIST && next != LAST_TAG; i++ ) {
        if ( next < RAM_SIZE ) {
            tag = (unsigned *)( memory + ( next & ~3 ) );
            next = NEXT( *tag );
        } else {
            next = NEXT( *(const unsigned *)next );
            *tag = ( *tag & ~LAST_TAG ) | next;
        }
    }
}

static int Buffer( const unsigned char *memory )
{
    return *(const int *)( memory + ( places.buffer - RAM_BASE ) ) & 1;
}

/* ===== Keeping and taking up ===== */

void State_KeepIn( stateBody_t *to )
{
    const statePart_t   *part;
    unsigned            began = Clock_Microseconds(), count;
    unsigned char       *memory, *maps;
    int                 music;
    when_t              *when;
    int                 i;

    Laid_Settle();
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
    music = Music_Keep( NULL );
    if ( music ) {
        Music_Keep( AddChunk( to, MUSIC, STATE_IS_PART, 1, music ) );
    }
    Sound_Unlock();
    count = Seen_Keep( &maps );
    memcpy( AddChunk( to, "seen maps", STATE_IS_PART, 1, count ), maps, count );
    free( maps );
    count = Achievements_ProgressSize();
    if ( count ) {
        Achievements_KeepProgress( AddChunk( to, PROGRESS, STATE_IS_PART, 1, count ), count );
    }
    count = Module_TakeJumps( (unsigned char *)RAM_BASE, NULL );
    AddChunk( to, JUMPS, STATE_IS_PART, 1, count * sizeof( jump_t ) );
    memory = (unsigned char *)( State_FindChunk( to, areas[AREA_MEMORY].name ) + 1 );
    Module_TakeJumps( memory, (jump_t *)( State_FindChunk( to, JUMPS ) + 1 ) );
    memset( memory + ( places.jump - RAM_BASE ), 0, places.jumpSize );
    TakeOutOurs( memory, places.roots[Buffer( memory )] );
    Log_Print( LOG_SYS, "state: kept, %u bytes, %u us", to->size, Clock_Microseconds() - began );
}

const char *State_Objection( const stateBody_t *from )
{
    static const char   damaged[] = "This state is damaged.";
    const statePart_t   *part;
    const stateChunk_t  *chunk = State_FindChunk( from, "when" );
    int                 i;

    if ( !chunk || chunk->size != sizeof( when_t ) || chunk->version != 1 ) {
        return damaged;
    }
    for ( i = 0; i < AREAS; i++ ) {
        chunk = State_FindChunk( from, areas[i].name );
        if ( !chunk || chunk->size != areas[i].size ) {
            return damaged;
        }
    }
    chunk = State_FindChunk( from, JUMPS );
    if ( !chunk || chunk->size % sizeof( jump_t ) || !Module_GiveJumps( NULL, (const jump_t *)( chunk + 1 ), chunk->size / sizeof( jump_t ) ) ) {
        return damaged;
    }
    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        chunk = part->kind == STATE_IS_OUT ? NULL : State_FindChunk( from, PartName( part ) );
        if ( chunk && ( chunk->version != part->version || chunk->size != part->size ) && !OlderPart( chunk ) ) {
            Log_Always( "state: %s has version %d and %u bytes, not %d and %u", chunk->name, chunk->version, chunk->size, part->version,
                        part->size );
            return chunk->version > part->version ? "It is from a newer port than this." : "It is from an older port than this can read.";
        }
    }
    return NULL;
}

static void TakeParts( const stateBody_t *from )
{
    const statePart_t   *part;

    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        const stateChunk_t *chunk;

        if ( part->kind == STATE_IS_OUT ) {
            continue;
        }
        chunk = State_FindChunk( from, PartName( part ) );
        if ( !chunk ) {
            Log_Always( "state: it has no %s, which begins anew", PartName( part ) );
        } else if ( chunk->version != part->version || chunk->size != part->size ) {
            Log_Always( "state: %s has version %d, and is made into %d", chunk->name, chunk->version, part->version );
            OlderPart( chunk )->turn( chunk + 1, PartAt( part ) );
            continue;
        }
        memcpy( PartAt( part ), chunk ? (const void *)( chunk + 1 ) : StartValue( part ), part->size );
    }
}

void State_ReadMoment( const stateBody_t *from, moment_t *to )
{
    *to = ( (const when_t *)( State_FindChunk( from, "when" ) + 1 ) )->moment;
}

const unsigned char *State_Memory( const stateBody_t *in )
{
    const stateChunk_t *chunk = State_FindChunk( in, areas[AREA_MEMORY].name );

    return chunk && chunk->size == areas[AREA_MEMORY].size ? (const unsigned char *)( chunk + 1 ) : NULL;
}

// The game goes on with this. NULL, or why not: then nothing has happened.
const char *State_TakeFrom( const stateBody_t *from )
{
    const char      *wrong = State_Objection( from );
    unsigned        began = Clock_Microseconds();
    unsigned char   jump[64];
    const when_t    *when;
    const stateChunk_t  *chunk;
    int             i;

    if ( wrong ) {
        return wrong;
    }
    when = (const when_t *)( State_FindChunk( from, "when" ) + 1 );
    Laid_Forget();
    Rush_Cover();                                       // the first pictures lack what only the port draws: they are not seen yet
    Buttons_TakenUp();
    Sound_Lock();
    memcpy( jump, (void *)places.jump, places.jumpSize );
    for ( i = 0; i < AREAS; i++ ) {
        memcpy( AreaAt( i ), State_FindChunk( from, areas[i].name ) + 1, areas[i].size );
    }
    memcpy( (void *)places.jump, jump, places.jumpSize );
    chunk = State_FindChunk( from, JUMPS );
    Module_GiveJumps( (unsigned char *)RAM_BASE, (const jump_t *)( chunk + 1 ), chunk->size / sizeof( jump_t ) );
    TakeParts( from );
    Clock_GoOnFrom( when->blank );
    chunk = State_FindChunk( from, MUSIC );
    Music_GiveKept( chunk && chunk->version == 1 ? chunk + 1 : NULL, chunk ? chunk->size : 0 );
    Music_TakenUp();
    Stream_TakenUp();
    Sound_TakenUp();
    Sound_Unlock();
    chunk = State_FindChunk( from, "seen maps" );
    if ( chunk ) {
        Seen_TakeUp( (const unsigned char *)( chunk + 1 ), chunk->size );
    } else {
        Seen_Forget();
    }
    chunk = State_FindChunk( from, PROGRESS );
    Achievements_TakeUp( chunk && chunk->version == 1 ? chunk + 1 : NULL, chunk ? chunk->size : 0 );
    Fine_Coarse( 0, 0, VRAM_W - 1, VRAM_ROWS - 1 );
    Stage_TakenUp();
    Middle_Forget();
    Corner_Forget();
    Wide_TakenUp();
    MiniMap_TakenUp();
    HpBars_TakenUp();
    Lower_TakenUp();
    Idle_Forget();
    CardFiles_Forget();
    Display_TakenUp();
    State_ForgetLeftovers();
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

const char *State_NotNow( const stateBody_t *take )
{
    const char *objection;

    if ( rushing || sidesRunning || Screen_ShowsFilm() || SetMenu_IsAsked() ) {
        return "the game is in the middle of something";
    }
    if ( Card_IsBusy() ) {
        return "a memory card is being written";
    }
    if ( take ) {
        const stateChunk_t *memory = State_FindChunk( take, "memory" );

        return !memory || Buffer( (const unsigned char *)( memory + 1 ) ) == Buffer( (const unsigned char *)RAM_BASE ) ? NULL : "the other picture";
    }
    objection = Moment_Objection();
    return objection ? objection : !Program_IsPlayed() ? "no game has begun" : NULL;
}

static const void   *frameNow;                  // of VSync, on the game's stack
static int          isInLoop;                   // the game's main loop has called it

static void Look( void )
{
    isInLoop = Program_IsInLoop( frameNow );
    if ( isInLoop ) {
        Moment_Places( &places );
    }
}

void State_Look( const void *frame )
{
    frameNow = frame;
    Port_Apart( Look );
}

const char *State_CannotKeep( void )
{
    return isInLoop ? State_NotNow( NULL ) : Program_IsPlayed() ? "the game is in the middle of something" : "no game has begun";
}

static void DoWhatIsAsked( void )
{
    const char *wrong;

    StateTest_Frame();
    if ( !asked.body ) {
        return;
    }
    wrong = State_NotNow( asked.isTake ? asked.body : NULL );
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

static int  leftoversGo;

void State_ForgetLeftovers( void )
{
    leftoversGo = 1;
}

int State_Frame( int mode )
{
    if ( isInLoop ) {
        Port_Apart( DoWhatIsAsked );
        if ( leftoversGo ) {
            // Some of the game's effects read variables that it never sets (port/README.md, "A higher resolution"): they get what earlier calls
            // have left on the stack. A state does not have that, so all below this function is made empty, and it plays the same every time.
            // (In the 64-bit program there are no such variables, port/wasm.mk.)
#ifndef __wasm__
            void        *from = gameStack;
            unsigned    words;

            __asm__ volatile( "movl %%esp, %%ecx; subl %%edi, %%ecx; shrl $2, %%ecx; rep stosl"
                              : "+D"( from ), "=&c"( words ) : "a"( 0 ) : "memory", "cc" );
#endif
            leftoversGo = 0;
        }
        return *(const int *)places.vsyncMode;
    }
    // the title, or a screen with a loop of its own: such a one may be over in a moment
    if ( asked.body && asked.isTake && !Card_IsBusy() && ( strcmp( Program_Name(), "main" ) || ++asked.waited > OWN_LOOP ) ) {
        Log_Print( LOG_SYS, "state: the game's program is started for it" );
        asked.waited = 0;
        Program_StartGame();
    }
    return mode;
}

/* ===== For the build: what the parts are (port/tools/stateparts.py) ===== */

void State_PrintParts( void )
{
    const statePart_t *part;

    for ( part = __start_state_parts; part < __stop_state_parts; part++ ) {
        if ( part->kind != STATE_IS_OUT ) {
            printf( "%s %d %u\n", PartName( part ), part->version, part->size );
        }
    }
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
