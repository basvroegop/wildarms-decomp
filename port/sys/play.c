// play.c -- the scripted player: --play=FILE[,NAME=VALUE...] presses buttons by a list that can look into memory
//
// One command a line; # starts a comment. A command runs at the frame the one before it ended.
//
//     wait N                       N frames
//     press BUTTONS [N]            holds them N frames (default 4), then lets go for 4
//     row TEXT                     in a page of the settings menu: down, until the cursor's row begins with these words
//     hold BUTTONS [N]             from now on (or N frames); hold none lets go
//     until COND [max N]           waits until it is true; after N frames (default 3600) the run fails
//     program NAME [max N]         waits until a program of the disc runs: boot, opening or main
//     mash BUTTONS N until COND [max N]     a press every N frames until it is true
//     walk X Z [max N]             steers the leader to a place in a straight line, 8 dots near
//     along ROUTE                  walks as somebody with a pad does: ROUTE is BUTTONS N BUTTONS N ... (or $NAME), each held for its N frames
//                                  without a gap, the next pressed just before the last is let go; none N stands. The log says where
//                                  each of them ended
//     monkey N [SEED]              N frames of any direction and button, the same for the same SEED
//     explore N [SEED]             N frames of walking everywhere, speaking to all in the way (explore.c)
//     go X Z [max N]               finds its way to a place on this map, or off the map; ends after a talk there as well
//     talk KIND [max N]            finds its way to the actor of a kind (the number in the map's scripts): a person, a door
//     go X Z inside, talk KIND inside [max N]  the same, but keeps away from the other doors
//     battle N [BACKDROP]          starts a battle with a group of monsters (0..419), as a step on the map does
//     menu [max N]                 until the battle menu is open (cross turns over the messages on the way)
//     order WHO KIND ACTION [GROUP SLOT [FORCE [SECOND]]]      with the battle menu open: what a unit does this turn. WHO
//                                  is a character, or 3 and up a monster; KIND and ACTION are a btlCmd_t's; GROUP -2 is
//                                  whom the action is meant for; FORCE 1..4 a Force command
//     heal [lasting]               everybody healthy, full of MP, all Forces; lasting: no blow kills a monster,
//                                  and none runs away
//     health WHO HP                state WHO BIT [TIMER [VALUE]]     a state is one of UST_* (include/main/btl_local.h)
//     weaknesses                   whether the marks of the enemies' weaknesses say what the game reckons, for every kind of monster
//     turn [alone] [max N] [FILE]  lets the turn run until the menu is open again or the battle is over; alone: only
//                                  who has an order acts. FILE becomes the picture of the middle of the action
//     fight [max N]                fights on with the buttons, or lets Auto Battle, until the battle is over
//     music ID                     what a map's script does with a tune (Snd_PlayMusic), 0x40000 + N: the map's own
//     sound ID [PAN]               and with a sound or a voice (Snd_Request)       mono 0|1
//     effect N                     starts an effect of the map's program, as its rooms and scripts do; -N ends it
//     script ADDRESS               starts a script of the map, at an address in memory, as soon as no other one runs
//     let NAME = VALUE             a value worked out now; or a name for a place: let NAME : PLACE
//     if COND / else / end         loop [VALUE] / end         try COMMAND     (no failure: goes on)
//     poke PLACE = VALUE           shot FILE    shot-vram FILE    dump FILE    say TEXT    show VALUE ...
//     shot-lower FILE              the picture of the second screen (--second=1240x1080), with all that is new on it
//     shot-lower-now FILE          the same as it goes to the screen in this frame, which may have the marks of a moment before
//     finger-lower WHAT [N] [FRAMES]   a tap below on "icon", "line", "card", "back", "yes", "speed", "load", ..., number N of them, or so long a press
//                                  ("speed", "states", "save" and "load" are in the bar at the top; a dark one is not there)
//     finger-lower at X Y [X2 Y2 [FRAMES]]   the same on a place, or from one to another. It fails when WHAT is not there
//     finger-lower rest WHAT [N]   puts it down there and leaves it, while the script goes on; finger-lower lift
//     battery N[,charging]         it has so many per cent from now on; battery off: that is not known
//     display W H                  the second screen is another one now, of that size; 0 0: it is gone
//     record FILE                  from now on a film of what the screen shows, FILE.wav its sound; record alone: its end (record.c)
//     random SEED                  sets the game's rand
//     state keep N, state take N   a save state in memory, N from 0 to 3: kept, or taken up, at the next moment that is good for it
//     settings EVERY [SEED]        from now on the port's settings menu opens by itself, about every EVERY frames, at a
//                                  moment without a button, and closes again, with another resolution, shape and
//                                  set of button symbols; the script stands still with the game, so a run has to end the
//                                  same with it and without; settings 0: no more, and all as they were
//     map SIZE NAME                writes a map of every room here, SIZE dots for a tile, and a text with what is marked; SIZE 0:
//                                  only the text (mapsheet.c)
//     services NAME                a tool: NAME gets who has something to offer, of all maps, as the flags of the game are (mapsheet.c)
//     slowmaps 0|1                 the page of the world reads one map of the disc in a frame, as on a slow machine
//     maplook LOOK ALL             the player's maps in another look (mapdraw.h: 0 or 1); ALL 1: also what has not been seen
//     include FILE                 stop         fail TEXT
//
// VALUE is a number, a name, a place in memory or sums of them (a + b - c, no brackets). PLACE is SYMBOL[+N...]:SIZE
// (N a number or a name) with the size 1, 2, 4 or, for numbers that can be negative, s1, s2; an @ goes through the pointer at the place so far
// (gameState+0x408@+4:4). A symbol is one of the program that runs (for WILDARMS.EXE also of ut0), from port/names.txt, or an address with 0x.
// COND is VALUE OP VALUE with == != < > <= >= & (a common bit) or !& (none), joined by "and".  $NAME in a file name or a text is
// the value of NAME; NAME=TEXT after --play=FILE gives one that is a text.
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "state.h"
#include "../include/controller.h"
#include "../game/fighter.h"
#include "../game/maps.h"
#include "../game/sounds.h"

#define MAX_LINES       20000
#define MAX_NAMES       200
#define MAX_DEPTH       16
#define DEFAULT_MAX     3600
#define RELEASE_FRAMES  4
#define OVERLAP_FRAMES  3                       // two directions at once when a route turns
#define ROW_FRAMES      8                       // for one row of the settings menu

// where the game keeps the leader's place (include/main/game_state.h): gameState.leader->body.x and .z
#define LEADER_POINTER  0x408
#define LEADER_X        4
#define LEADER_Z        8

typedef struct {
    char    *text;
    char    file[40];
    int     number;
    int     match;                          // for if, else, loop and end: the line that belongs to it
    int     counter;                        // loop: the rounds left
} line_t;

static line_t       lines[MAX_LINES];
static int          lineCount, at;

static struct {
    char        name[32], place[200];       // a place, or
    long        value;
    int         isText;                     // place is a text for $NAME: --play=FILE,NAME=TEXT
} names[MAX_NAMES];
static int          nameCount;

static unsigned     playButtons;            // what the player holds now
static int          active;
static int          started;                // the command at `at` has begun, at this frame
static int          startFrame;
static int          trying;
static unsigned     monkeySeed;

static void Fail( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));

static void Fail( const char *format, ... )
{
    char    text[300];
    va_list args;

    va_start( args, format );
    vsnprintf( text, sizeof( text ), format, args );
    va_end( args );
    Log_Always( "play: %s:%d: %s: %s", lines[at].file, lines[at].number, lines[at].text, text );
    Port_Exit( 4 );
}

/* ===== The game's names ===== */

static char *LoadFile( const char *path )
{
    FILE    *file = fopen( path, "rb" );
    char    *data;
    long    size;

    if ( !file ) {
        return NULL;
    }
    fseek( file, 0, SEEK_END );
    size = ftell( file );
    rewind( file );
    data = malloc( size + 1 );
    if ( !data || fread( data, 1, size, file ) != size ) {
        fclose( file );
        free( data );
        return NULL;
    }
    data[size] = 0;
    fclose( file );
    return data;
}

// A line of the list is "f ADDRESS SIZE NAME", "v ..." (or a capital), or "a ADDRESS NAME", behind the line "module MODULE" (its own top explains it).
unsigned Play_SymbolIn( const char *module, const char *name )
{
    static char *list;
    const char  *line;
    char        head[64];
    size_t      length = strlen( name );

    if ( !list && !( list = LoadFile( getenv( "HOLMCROSS_NAMES" ) ? getenv( "HOLMCROSS_NAMES" ) : "port/names.txt" ) ) ) {
        return 0;
    }
    snprintf( head, sizeof( head ), "\nmodule %s\n", module );
    line = strstr( list, head );
    for ( line = line ? strchr( line + 1, '\n' ) : NULL; line && strncmp( line, "\nmodule ", 8 ); line = strchr( line + 1, '\n' ) ) {
        const char *end = line + 1 + strcspn( line + 1, "\r\n" );

        if ( strchr( "fvaFVA", line[1] ) && line[2] == ' ' && end[-1 - (int)length] == ' ' && !strncmp( end - length, name, length ) ) {
            return strtoul( line + 3, NULL, 16 );
        }
    }
    return 0;
}

unsigned Play_Symbol( const char *name )
{
    const char  *program = Program_Name();
    unsigned    addr;

    if ( *program && strcmp( program, "main" ) ) {
        return Play_SymbolIn( program, name );
    }
    addr = Play_SymbolIn( "main", name );
    return addr ? addr : Play_SymbolIn( "ut0", name );
}

/* ===== Values ===== */

static const char *SkipSpace( const char *p )
{
    while ( *p == ' ' || *p == '\t' ) {
        p++;
    }
    return p;
}

static const char *TakeWord( const char *p, char *word, int size )
{
    int n = 0;

    p = SkipSpace( p );
    while ( isalnum( (unsigned char)*p ) || *p == '_' ) {
        if ( n < size - 1 ) {
            word[n++] = *p;
        }
        p++;
    }
    word[n] = 0;
    return p;
}

static int FindName( const char *name )
{
    int i;

    for ( i = 0; i < nameCount; i++ ) {
        if ( !strcmp( names[i].name, name ) ) {
            return i;
        }
    }
    return -1;
}

static void SetName( const char *name, const char *place, long value )
{
    int i = FindName( name );

    if ( i < 0 ) {
        if ( nameCount == MAX_NAMES ) {
            Fail( "too many names" );
        }
        i = nameCount++;
        snprintf( names[i].name, sizeof( names[i].name ), "%s", name );
    }
    snprintf( names[i].place, sizeof( names[i].place ), "%s", place );
    names[i].value = value;
    names[i].isText = 0;
}

static long ReadAt( unsigned addr, int size, int isSigned )
{
    if ( !Mem_IsRam( (void *)addr, size ) ) {
        Fail( "0x%08X is not in the console's memory", addr );
    }
    return size == 1 ? ( isSigned ? *(signed char *)addr : *(unsigned char *)addr )
         : size == 2 ? ( isSigned ? *(short *)addr : *(unsigned short *)addr ) : *(int *)addr;
}

// SYMBOL[+N|@...][:SIZE]; the address and the size are given back, a size of 0 when there is none
static const char *TakePlace( const char *p, unsigned *addr, int *size, int *isSigned )
{
    char word[64];

    p = TakeWord( p, word, sizeof( word ) );
    *addr = isdigit( (unsigned char)word[0] ) ? strtoul( word, NULL, 0 ) : Play_Symbol( word );
    if ( !*addr ) {
        Fail( "no such name: %s", word );
    }
    while ( *p == '+' || *p == '@' ) {          // +N: further on; @: through the pointer there
        if ( *p == '@' ) {
            *addr = ReadAt( *addr, 4, 0 );
            p++;
        } else if ( isdigit( (unsigned char)p[1] ) ) {
            *addr += strtoul( p + 1, (char **)&p, 0 );
        } else {
            int i;

            p = TakeWord( p + 1, word, sizeof( word ) );
            i = FindName( word );
            if ( i < 0 || names[i].place[0] ) {
                Fail( "no such number: %s", word );
            }
            *addr += names[i].value;
        }
    }
    *size = *isSigned = 0;
    if ( *p == ':' ) {
        *isSigned = p[1] == 's';
        *size = strtol( p + 1 + *isSigned, (char **)&p, 10 );
        if ( *size != 1 && *size != 2 && *size != 4 ) {
            Fail( "a size is 1, 2 or 4" );
        }
    }
    return p;
}

static const char *TakeTerm( const char *p, long *value )
{
    char        word[64];
    unsigned    addr;
    int         i, size, isSigned;

    p = SkipSpace( p );
    if ( *p == '-' ) {
        p = TakeTerm( p + 1, value );
        *value = -*value;
        return p;
    }
    TakeWord( p, word, sizeof( word ) );
    i = FindName( word );
    if ( i >= 0 ) {
        *value = names[i].value;
        if ( names[i].place[0] ) {
            TakePlace( names[i].place, &addr, &size, &isSigned );
            *value = ReadAt( addr, size, isSigned );
        }
        return TakeWord( p, word, sizeof( word ) );
    }
    if ( isdigit( (unsigned char)*p ) ) {
        char *end;

        *value = strtoul( p, &end, 0 );
        if ( *end != ':' && *end != '+' && *end != '@' ) {
            return end;
        }
    }
    p = TakePlace( p, &addr, &size, &isSigned );
    *value = size ? ReadAt( addr, size, isSigned ) : (long)addr;
    return p;
}

static const char *TakeValue( const char *p, long *value )
{
    p = SkipSpace( TakeTerm( p, value ) );
    while ( ( *p == '+' || *p == '-' || *p == '*' ) && p[1] == ' ' ) {
        long    more;
        char    sign = *p;

        p = SkipSpace( TakeTerm( p + 1, &more ) );
        *value = sign == '+' ? *value + more : sign == '-' ? *value - more : *value * more;
    }
    return p;
}

static const char *TakeCondition( const char *p, int *result )
{
    static const char *const signs[8] = { "==", "!=", "<=", ">=", "<", ">", "&", "!&" };

    *result = 1;
    for ( ;; ) {
        long    a, b;
        int     i;

        p = TakeValue( p, &a );
        for ( i = 0; i < 8 && strncmp( p, signs[i], strlen( signs[i] ) ); i++ ) {
        }
        if ( i == 8 ) {
            Fail( "a comparison is missing at \"%s\"", p );
        }
        p = TakeValue( p + strlen( signs[i] ), &b );
        *result &= i == 0 ? a == b : i == 1 ? a != b : i == 2 ? a <= b : i == 3 ? a >= b : i == 4 ? a < b
                 : i == 5 ? a > b : ( ( a & b ) != 0 ) == ( i == 6 );
        if ( strncmp( p, "and ", 4 ) ) {
            return p;
        }
        p += 4;
    }
}

// $NAME in a text becomes its value.
static void Expand( const char *from, char *to, int size )
{
    int n = 0, i;

    from = SkipSpace( from );
    while ( *from && n < size - 24 ) {
        if ( *from == '$' ) {
            char    word[64];
            long    value;

            from = TakeWord( from + 1, word, sizeof( word ) );
            i = FindName( word );
            if ( i >= 0 && names[i].isText ) {
                n += snprintf( to + n, size - n, "%s", names[i].place );
            } else {
                TakeTerm( word, &value );
                n += sprintf( to + n, "%ld", value );
            }
        } else {
            to[n++] = *from++;
        }
    }
    to[n] = 0;
}

/* ===== The file ===== */

static char *Word( const char *text, char *word, int size )
{
    return (char *)SkipSpace( TakeWord( text, word, size ) );
}

#define TAP_FRAMES      4

// A finger on the second screen: down, perhaps along, up, and as many frames to see what comes of it. First the screen gets all that is new.
static int PressLower( const char *p )
{
    static int  from[2], to[2], downAt;         // downAt: a frame, 0: not yet
    static long frames;
    static int  isLeft;                         // it stays there when the command is over
    int         at, i;
    char        what[16];
    long        value = 0;

    if ( startFrame == frameCount ) {
        Lower_WriteShot( "", 0 );
        downAt = 0;
        return 0;
    }
    if ( !downAt ) {
        if ( !Lower_HasShot() ) {
            return 0;
        }
        p = Word( p, what, sizeof( what ) );
        frames = TAP_FRAMES;
        isLeft = !strcmp( what, "rest" );
        p = isLeft ? Word( p, what, sizeof( what ) ) : p;
        if ( !strcmp( what, "lift" ) ) {
            frames = 0;
            downAt = frameCount;
            Lower_Finger( LOWER_UP, 1, from[0], from[1] );
            return 0;
        }
        if ( !strcmp( what, "at" ) ) {
            for ( i = 0; i < 2; i++ ) {
                p = TakeValue( p, &value );
                from[i] = to[i] = value;
            }
            for ( i = 0; i < 2 && *p; i++ ) {
                p = TakeValue( p, &value );
                to[i] = value;
            }
        } else {
            p = *p ? TakeValue( p, &value ) : p;
            if ( !Lower_FindSpot( what, value, &from[0], &from[1] ) ) {
                Fail( "there is no %s %ld on the second screen", what, value );
            }
            memcpy( to, from, sizeof( to ) );
        }
        if ( *p ) {
            TakeValue( p, &frames );
        }
        Lower_Finger( LOWER_DOWN, 1, from[0], from[1] );
        downAt = frameCount;
        return isLeft;
    }
    at = frameCount - downAt;
    if ( at <= frames && frames ) {
        Lower_Finger( at < frames ? LOWER_MOVE : LOWER_UP, 1, from[0] + ( to[0] - from[0] ) * at / frames, from[1] + ( to[1] - from[1] ) * at / frames );
    }
    return at >= frames + TAP_FRAMES;
}

static void ReadLines( const char *path )
{
    char    *data = LoadFile( path ), *line, *next, word[64];
    int     number = 0;

    if ( !data ) {
        Port_Stop( "--play: there is no file %s", path );
    }
    for ( line = data; line; line = next ) {
        char *end;

        next = strchr( line, '\n' );
        if ( next ) {
            *next++ = 0;
        }
        number++;
        if ( ( end = strchr( line, '#' ) ) ) {
            *end = 0;
        }
        line = (char *)SkipSpace( line );
        for ( end = line + strlen( line ); end > line && isspace( (unsigned char)end[-1] ); ) {
            *--end = 0;
        }
        if ( !*line ) {
            continue;
        }
        end = Word( line, word, sizeof( word ) );
        if ( !strcmp( word, "include" ) ) {
            char other[256];

            if ( strchr( end, '/' ) || !strrchr( path, '/' ) ) {
                snprintf( other, sizeof( other ), "%s", end );
            } else {
                snprintf( other, sizeof( other ), "%.*s/%s", (int)( strrchr( path, '/' ) - path ), path, end );
            }
            ReadLines( other );
            continue;
        }
        if ( lineCount == MAX_LINES ) {
            Port_Stop( "--play: more than %d lines", MAX_LINES );
        }
        lines[lineCount].text = line;
        lines[lineCount].number = number;
        snprintf( lines[lineCount++].file, sizeof( lines[0].file ), "%s",
                  strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path );
    }
}

static void MatchLines( void )
{
    int     open[MAX_DEPTH], depth = 0, i;
    char    word[64];

    for ( i = 0; i < lineCount; i++ ) {
        Word( lines[i].text, word, sizeof( word ) );
        lines[i].match = lines[i].counter = -1;
        if ( !strcmp( word, "if" ) || !strcmp( word, "loop" ) ) {
            if ( depth == MAX_DEPTH ) {
                Port_Stop( "--play: too many ifs and loops in each other" );
            }
            open[depth++] = i;
        } else if ( !strcmp( word, "else" ) || !strcmp( word, "end" ) ) {
            if ( !depth ) {
                Port_Stop( "--play: %s:%d: %s without its beginning", lines[i].file, lines[i].number, word );
            }
            lines[open[depth - 1]].match = i;
            lines[i].match = open[depth - 1];
            open[depth - 1] = i;
            depth -= word[1] == 'n';
        }
    }
    if ( depth ) {
        Port_Stop( "--play: %s:%d: end is missing", lines[open[depth - 1]].file, lines[open[depth - 1]].number );
    }
}

int Play_Load( const char *argument )
{
    char    text[512], *p, *next;

    if ( !*argument || strlen( argument ) >= sizeof( text ) ) {
        return 0;
    }
    strcpy( text, argument );
    next = strchr( text, ',' );
    if ( next ) {
        *next++ = 0;
    }
    for ( p = next; p; p = next ) {
        char *value = strchr( p, '=' );

        next = strchr( p, ',' );
        if ( next ) {
            *next++ = 0;
        }
        if ( !value ) {
            return 0;
        }
        *value++ = 0;
        if ( isdigit( (unsigned char)*value ) || *value == '-' ) {
            SetName( p, "", strtol( value, NULL, 0 ) );
        } else {
            SetName( p, value, 0 );
            names[nameCount - 1].isText = 1;
        }
    }
    ReadLines( text );
    MatchLines();
    active = 1;
    return 1;
}

/* ===== The commands ===== */

static int          settingsEvery, settingsFrames;  // the settings command: frames it stays open
static unsigned     settingsSeed;
static int          settingsResolution, settingsAspect, settingsSymbols;     // what they were before

static int SettingsRandom( int n )
{
    settingsSeed = settingsSeed * 1664525 + 1013904223;
    return ( settingsSeed >> 16 ) % n;
}

// Whether the frame belongs to the menu that the settings command has opened. The cursor goes round in it.
static int InSettings( void )
{
    if ( !settingsEvery || !setMenuOpen ) {
        return 0;
    }
    startFrame++;
    if ( --settingsFrames == 0 ) {
        resolution = SettingsRandom( FINE_MOST );
        aspect = SettingsRandom( 3 );
        buttonSymbols = SettingsRandom( SYMBOLS_AUTOMATIC + 1 );
        SetMenu_Ask();                      // the same buttons close it
    }
    return 1;
}

static void OpenSettings( void )
{
    if ( settingsEvery && !playButtons && !SettingsRandom( settingsEvery ) ) {
        settingsFrames = 5 + SettingsRandom( 40 );
        SetMenu_AskNow();                   // the script goes on with the game, which must not get other buttons than without
    }
}

unsigned Play_Buttons( void )
{
    if ( settingsEvery && setMenuOpen ) {
        return settingsFrames > 4 && settingsFrames % 8 < 4 ? BUTTON_DOWN : 0;
    }
    return playButtons;
}

static const char *TakeButtons( const char *p, unsigned *buttons )
{
    char word[64];

    *buttons = 0;
    do {
        p = TakeWord( p + ( *p == '+' ), word, sizeof( word ) );
        if ( strcmp( word, "none" ) ) {
            unsigned button = Input_ButtonByName( word, strlen( word ) );

            if ( !button ) {
                Fail( "no such button: %s", word );
            }
            *buttons |= button;
        }
    } while ( *p == '+' );
    return SkipSpace( p );
}

// "max N" at the end of a command
static int TakeMax( const char *p )
{
    long value = DEFAULT_MAX;

    p = SkipSpace( p );
    if ( !strncmp( p, "max ", 4 ) ) {
        p = SkipSpace( TakeValue( p + 4, &value ) );
    }
    if ( *p ) {
        Fail( "what is \"%s\"?", p );
    }
    return value;
}

static int GiveUp( int frames, int max )
{
    if ( frames < max ) {
        return 0;
    }
    if ( !trying ) {
        Fail( "not after %d frames", frames );
    }
    Log_Always( "play: %s:%d: %s: not after %d frames, going on", lines[at].file, lines[at].number, lines[at].text, frames );
    return 1;
}

static int MonkeyRandom( int n )
{
    monkeySeed = monkeySeed * 1664525 + 1013904223;
    return ( monkeySeed >> 16 ) % n;
}

// Mostly walks and talks: a direction for a while, cross now and then, seldom another button.
static void Monkey( void )
{
    static const unsigned   ways[4] = { BUTTON_UP, BUTTON_RIGHT, BUTTON_DOWN, BUTTON_LEFT };
    static const unsigned   others[8] = {
        BUTTON_CIRCLE, BUTTON_CIRCLE, BUTTON_TRIANGLE, BUTTON_SQUARE, BUTTON_L1, BUTTON_R1, BUTTON_L2, BUTTON_R2
    };
    static int              wayLeft, buttonLeft;
    static unsigned         way, button;

    if ( --wayLeft <= 0 ) {
        wayLeft = 10 + MonkeyRandom( 90 );
        way = MonkeyRandom( 8 ) ? ways[MonkeyRandom( 4 )] : 0;
        if ( !MonkeyRandom( 4 ) ) {
            way |= ways[MonkeyRandom( 4 )];
        }
    }
    if ( --buttonLeft <= -12 ) {
        buttonLeft = 4;
        button = MonkeyRandom( 3 ) ? BUTTON_CROSS : MonkeyRandom( 3 ) ? 0 : others[MonkeyRandom( 8 )];
    }
    playButtons = way | ( buttonLeft > 0 ? button : 0 );
}

// Where the leader is, one of LEADER_*. The leader is where gameState.leader points.
static long LeaderAt( int offset )
{
    static unsigned state;

    if ( !state ) {
        state = Play_Symbol( "gameState" );
    }
    return ReadAt( ReadAt( state + LEADER_POINTER, 4, 0 ) + offset, 4, 1 );
}

// Holds the direction to a place on the map; 1 when the leader is there.
static int WalkTo( long x, long z )
{
    int dx = x - LeaderAt( LEADER_X ), dz = z - LeaderAt( LEADER_Z );

    playButtons = ( dx > 8 ? BUTTON_RIGHT : dx < -8 ? BUTTON_LEFT : 0 ) | ( dz > 8 ? BUTTON_DOWN : dz < -8 ? BUTTON_UP : 0 );
    return !playButtons;
}

// Holds the buttons of a route, frame by frame; 1 at its end.
static int Along( const char *route, int frame )
{
    const char  *p = route;
    unsigned    buttons, next;
    long        length;
    int         begin = 0;

    while ( *p ) {
        const char *from = p;

        p = SkipSpace( TakeValue( TakeButtons( p, &buttons ), &length ) );
        if ( frame < begin + length ) {
            if ( *p && buttons && frame >= begin + length - OVERLAP_FRAMES ) {
                TakeButtons( p, &next );
                buttons |= next;
            }
            playButtons = buttons;
            if ( frame == begin + length - 1 ) {
                Log_Always( "play: along %.*s: at %ld %ld", (int)( p - from ), from, LeaderAt( LEADER_X ), LeaderAt( LEADER_Z ) );
            }
            return 0;
        }
        begin += length;
    }
    playButtons = 0;
    return 1;
}

// Pictures of an action whose length is not known before: one every so many frames, thinned out when there are too many.
// At the end the middle one gets the name asked for.
#define PICTURES    16

static struct {
    int     count, every, last;
} pictures;

static void PictureName( const char *path, int i, char *name, int size )
{
    snprintf( name, size, "%s.%d.png", path, i );
}

static void TakePicture( const char *path )
{
    char    from[320], to[320];
    int     i;

    if ( Fight_Shown() < pictures.last + pictures.every ) {
        return;
    }
    if ( pictures.count == PICTURES ) {
        for ( i = 0; i < PICTURES; i++ ) {
            PictureName( path, i, from, sizeof( from ) );
            PictureName( path, i / 2, to, sizeof( to ) );
            if ( i % 2 ) {
                rename( from, to );
            } else {
                remove( from );
            }
        }
        pictures.count /= 2;
        pictures.every *= 2;
    }
    pictures.last = Fight_Shown();
    PictureName( path, pictures.count++, to, sizeof( to ) );
    Screen_WriteShot( to, SHOT_SCREEN );
}

static void KeepMiddlePicture( const char *path )
{
    char    name[320];
    int     i;

    for ( i = 0; i < pictures.count; i++ ) {
        PictureName( path, i, name, sizeof( name ) );
        if ( i == pictures.count / 2 ) {
            rename( name, path );
        } else {
            remove( name );
        }
    }
}

// Does the command at `at`; 1 when it is over, so that the next one can begin in the same frame.
static int Step( const char *text )
{
    char        word[64], other[300];
    const char  *p = Word( text, word, sizeof( word ) );
    int         frames = frameCount - startFrame;
    unsigned    buttons, addr;
    int         yes, size, isSigned;
    long        value;

    if ( !strcmp( word, "wait" ) ) {
        TakeValue( p, &value );
        return frames >= value;
    }
    if ( !strcmp( word, "press" ) ) {
        p = TakeButtons( p, &buttons );
        value = 4;
        if ( *p ) {
            TakeValue( p, &value );
        }
        playButtons = frames < value ? buttons : 0;
        return frames >= value + RELEASE_FRAMES;
    }
    if ( !strcmp( word, "row" ) ) {
        Expand( p, other, sizeof( other ) );
        if ( frames % ROW_FRAMES == 0 && !strncmp( SetMenu_UnderCursor(), other, strlen( other ) ) ) {
            return 1;
        }
        playButtons = frames % ROW_FRAMES < 4 ? BUTTON_DOWN : 0;
        return frames < 100 * ROW_FRAMES ? 0 : GiveUp( frames, 0 );
    }
    if ( !strcmp( word, "hold" ) ) {
        p = TakeButtons( p, &playButtons );
        if ( !*p ) {
            return 1;
        }
        TakeValue( p, &value );
        playButtons = frames < value ? playButtons : 0;
        return frames >= value;
    }
    if ( !strcmp( word, "until" ) ) {
        value = TakeMax( TakeCondition( p, &yes ) );
        return yes || GiveUp( frames, value );
    }
    if ( !strcmp( word, "program" ) ) {
        p = Word( p, other, sizeof( other ) );
        return !strcmp( Program_Name(), other ) || GiveUp( frames, TakeMax( p ) );
    }
    if ( !strcmp( word, "mash" ) ) {
        p = TakeValue( TakeButtons( p, &buttons ), &value );
        if ( strncmp( p, "until ", 6 ) || value < 2 ) {
            Fail( "mash BUTTONS N until COND" );
        }
        p = TakeCondition( p + 6, &yes );
        playButtons = !yes && frames % value < ( value < 8 ? value / 2 : 4 ) ? buttons : 0;
        value = TakeMax( p );
        if ( yes || GiveUp( frames, value ) ) {
            playButtons = 0;
            return 1;
        }
        return 0;
    }
    if ( !strcmp( word, "walk" ) ) {
        long z;

        p = TakeValue( TakeValue( p, &value ), &z );
        if ( WalkTo( value, z ) || GiveUp( frames, TakeMax( p ) ) ) {
            playButtons = 0;
            return 1;
        }
        return 0;
    }
    if ( !strcmp( word, "along" ) ) {
        Expand( p, other, sizeof( other ) );
        return Along( other, frames );
    }
    if ( !strcmp( word, "monkey" ) ) {
        long seed = 1;

        p = TakeValue( p, &value );
        if ( *p ) {
            TakeValue( p, &seed );
        }
        if ( frames == 0 ) {
            monkeySeed = seed * 7919;
        }
        if ( frames >= value ) {
            playButtons = 0;
            return 1;
        }
        Monkey();
        return 0;
    }
    if ( !strcmp( word, "go" ) || !strcmp( word, "talk" ) ) {
        long    z = 0;
        int     inside;

        p = TakeValue( p, &value );
        if ( *word == 'g' ) {
            p = TakeValue( p, &z );
        }
        inside = !strncmp( p, "inside", 6 );
        if ( inside ) {
            p = Word( p, other, sizeof( other ) );
        }
        if ( frames == 0 ) {
            Explore_StartGoal( value, z, *word == 't' ? value : -1, inside );
        }
        if ( Explore_Arrived() || GiveUp( frames, TakeMax( p ) ) ) {
            playButtons = 0;
            return 1;
        }
        playButtons = Explore_Buttons();
        return 0;
    }
    if ( !strcmp( word, "explore" ) ) {
        long seed = 1;

        p = TakeValue( p, &value );
        if ( *p ) {
            TakeValue( p, &seed );
        }
        if ( frames == 0 ) {
            Explore_Start( seed );
        }
        if ( frames >= value ) {
            Explore_Report();
            playButtons = 0;
            return 1;
        }
        playButtons = Explore_Buttons();
        return 0;
    }
    if ( !strcmp( word, "battle" ) ) {
        long backdrop = 1;

        p = TakeValue( p, &value );
        if ( *p ) {
            TakeValue( p, &backdrop );
        }
        Fight_Start( value, backdrop );
        return 1;
    }
    if ( !strcmp( word, "music" ) ) {
        TakeValue( p, &value );
        Sounds_Music( value );
        return 1;
    }
    if ( !strcmp( word, "sound" ) ) {
        long pan = 0;

        p = TakeValue( p, &value );
        if ( *p ) {
            TakeValue( p, &pan );
        }
        Sounds_Request( value, pan );
        return 1;
    }
    if ( !strcmp( word, "mono" ) ) {
        TakeValue( p, &value );
        Sounds_SetMono( value );
        return 1;
    }
    if ( !strcmp( word, "effect" ) ) {
        TakeValue( p, &value );
        Maps_Effect( value );
        return 1;
    }
    if ( !strcmp( word, "script" ) ) {
        TakeValue( p, &value );
        return Maps_Script( value ) || GiveUp( frames, DEFAULT_MAX );
    }
    if ( !strcmp( word, "menu" ) ) {
        if ( Fight_IsMenuOpen() || GiveUp( frames, TakeMax( p ) ) ) {
            playButtons = 0;
            return 1;
        }
        playButtons = Fight_IsMessageUp() && frames % 16 < 4 ? Actions_Buttons( BUTTON_CROSS ) : 0;
        return 0;
    }
    if ( !strcmp( word, "order" ) ) {
        long    v[7] = { 0, 0, 0, -2, -2, 0, 0 };
        int     i;

        for ( i = 0; *p && i < 7; i++ ) {
            p = TakeValue( p, &v[i] );
        }
        if ( i < 3 || !Fight_IsMenuOpen() || !Fight_Order( v[0], v[1], v[2], v[3], v[4], v[5], v[6] ) ) {
            Fail( "this cannot be ordered" );
        }
        return 1;
    }
    if ( !strcmp( word, "heal" ) ) {
        if ( Fight_IsOn() ) {
            Fight_Refresh( *p != 0 );
        } else if ( !trying ) {
            Fail( "there is no battle" );
        }
        return 1;
    }
    if ( !strcmp( word, "state" ) && sscanf( p, "keep %ld", &value ) == 1 ) {
        if ( value < 0 || value >= STATE_SLOTS ) {
            Fail( "there are places 0 to %d", STATE_SLOTS - 1 );
        }
        if ( frames == 0 ) {
            State_KeepSlot( value );
        }
        return !State_IsAsked();
    }
    if ( !strcmp( word, "state" ) && sscanf( p, "take %ld", &value ) == 1 ) {
        if ( value < 0 || value >= STATE_SLOTS || ( frames == 0 && !State_TakeSlot( value ) ) ) {
            Fail( "there is no such state" );
        }
        return !State_IsAsked();
    }
    if ( !strcmp( word, "health" ) || !strcmp( word, "state" ) ) {
        long    v[4] = { 0, 0, 3, 0 };
        int     i;

        for ( i = 0; *p && i < 4; i++ ) {
            p = TakeValue( p, &v[i] );
        }
        if ( !Fight_IsOn() || !( *word == 'h' ? Fight_SetHp( v[0], v[1] ) : Fight_SetState( v[0], v[1], v[2], v[3] ) ) ) {
            if ( !trying ) {
                Fail( "there is no such unit" );
            }
        }
        return 1;
    }
    if ( !strcmp( word, "fight" ) ) {
        static int rounds;

        if ( frames == 0 ) {
            rounds = 0;
        }
        if ( Fight_Outcome() || GiveUp( frames, TakeMax( p ) ) ) {
            static const char *const outcomes[3] = { "goes on", "is over", "is lost" };

            playButtons = 0;
            Log_Always( "battle: %s after %d rounds, %d frames", outcomes[Fight_Outcome()], rounds, frames );
            return 1;
        }
        rounds = Fight_Rounds();
        playButtons = Fight_WantsCross() && frames % 12 < 4 ? Actions_Buttons( BUTTON_CROSS ) : 0;
        return 0;
    }
    if ( !strcmp( word, "turn" ) ) {
        int alone = !strncmp( p, "alone", 5 );

        if ( alone ) {
            p = Word( p, other, sizeof( other ) );
        }
        value = DEFAULT_MAX;
        if ( !strncmp( p, "max ", 4 ) ) {
            p = SkipSpace( TakeValue( p + 4, &value ) );
        }
        Expand( p, other, sizeof( other ) );
        if ( frames == 0 ) {
            if ( !Fight_IsMenuOpen() ) {
                Fail( "the battle menu is not open" );
            }
            Fight_Begin( alone );
            pictures.count = pictures.last = 0;
            pictures.every = 1;
            return 0;
        }
        Fight_Frame( Log_On( LOG_SYS ) );
        if ( Fight_IsTurnOver() || GiveUp( frames, value ) ) {
            playButtons = 0;
            Fight_Report( *other ? other : alone ? "alone" : "turn" );
            KeepMiddlePicture( other );
            return 1;
        }
        if ( *other ) {
            TakePicture( other );
        }
        playButtons = Fight_IsMessageUp() && frames % 16 < 4 ? Actions_Buttons( BUTTON_CROSS ) : 0;
        return 0;
    }
    if ( !strcmp( word, "let" ) ) {
        p = Word( p, word, sizeof( word ) );
        if ( *p == ':' ) {
            SetName( word, SkipSpace( p + 1 ), 0 );
        } else if ( *p == '=' ) {
            TakeValue( p + 1, &value );
            SetName( word, "", value );
        } else {
            Fail( "let NAME = VALUE or let NAME : PLACE" );
        }
        return 1;
    }
    if ( !strcmp( word, "poke" ) ) {
        p = SkipSpace( TakePlace( p, &addr, &size, &isSigned ) );
        if ( *p != '=' || !size ) {
            Fail( "poke PLACE:SIZE = VALUE" );
        }
        TakeValue( p + 1, &value );
        if ( !Mem_IsRam( (void *)addr, size ) ) {
            Fail( "0x%08X is not in the console's memory", addr );
        }
        memcpy( (void *)addr, &value, size );
        return 1;
    }
    if ( !strcmp( word, "weaknesses" ) ) {
        if ( !Fight_CheckWeaknesses() ) {
            Fail( "a mark and the game's arithmetic differ" );
        }
        return 1;
    }
    if ( !strcmp( word, "display" ) ) {
        long w, h;

        p = TakeValue( p, &w );
        TakeValue( p, &h );
        Lower_SetSize( w, h );
        return 1;
    }
    if ( !strcmp( word, "battery" ) ) {
        if ( !strcmp( p, "off" ) ) {
            Lower_SetBattery( -1, 0 );
        } else if ( !Lower_ParseBattery( p ) ) {
            Fail( "a battery with \"%s\"?", p );
        }
        return 1;
    }
    if ( !strcmp( word, "finger" ) && !strncmp( p, "-lower ", 7 ) ) {
        return PressLower( SkipSpace( p + 7 ) );
    }
    if ( !strcmp( word, "random" ) ) {
        TakeValue( p, &value );
        randomSeed = value;
        return 1;
    }
    if ( !strcmp( word, "shot" ) && ( !strncmp( p, "-lower ", 7 ) || !strncmp( p, "-lower-now ", 11 ) ) ) {       // it takes the port a moment to make one
        static char lower[512];

        if ( startFrame == frameCount ) {
            Expand( strchr( p, ' ' ), lower, sizeof( lower ) );
            Lower_WriteShot( lower, p[6] == '-' );
            return 0;
        }
        return Lower_HasShot();
    }
    if ( !strcmp( word, "shot" ) || !strcmp( word, "dump" ) ) {
        Expand( p[0] == '-' ? strchr( p, ' ' ) : p, other, sizeof( other ) );
        Screen_WriteShot( other, word[0] == 'd' ? SHOT_RAM : p[0] == '-' ? SHOT_VRAM : SHOT_SCREEN );
        return 1;
    }
    if ( !strcmp( word, "record" ) ) {
        Expand( p, other, sizeof( other ) );
        if ( !*other ) {
            Record_Stop();
        } else if ( !Record_Start( other ) ) {
            Fail( "cannot record to %s, or not without --fast", other );
        }
        return 1;
    }
    if ( !strcmp( word, "map" ) ) {
        TakeValue( p, &value );
        Expand( strchr( p, ' ' ), other, sizeof( other ) );
        MapSheet_Write( other, value );
        return 1;
    }
    if ( !strcmp( word, "services" ) ) {
        Expand( p, other, sizeof( other ) );
        MapSheet_WriteServices( other );
        return 1;
    }
    if ( !strcmp( word, "maplook" ) ) {
        long all;

        TakeValue( TakeValue( p, &value ), &all );
        mapLook = value;
        mapAll = all;
        return 1;
    }
    if ( !strcmp( word, "slowmaps" ) ) {
        TakeValue( p, &value );
        mapSlow = value;
        return 1;
    }
    if ( !strcmp( word, "say" ) ) {
        Expand( p, other, sizeof( other ) );
        Log_Always( "play: %s", other );
        return 1;
    }
    if ( !strcmp( word, "show" ) ) {
        int n = 0;

        while ( *p && n < 260 ) {
            const char *from = p;

            p = TakeValue( p, &value );
            n += snprintf( other + n, sizeof( other ) - n, " %.*s= %ld (0x%lX)", (int)( p - from ), from, value, value );
        }
        Log_Always( "play:%s", other );
        return 1;
    }
    if ( !strcmp( word, "settings" ) ) {
        long seed = 1;

        p = TakeValue( p, &value );
        if ( *p ) {
            TakeValue( p, &seed );
        }
        if ( value && !settingsEvery ) {
            settingsResolution = resolution;
            settingsAspect = aspect;
            settingsSymbols = buttonSymbols;
        } else if ( !value && settingsEvery ) {
            resolution = settingsResolution;
            aspect = settingsAspect;
            buttonSymbols = settingsSymbols;
        }
        settingsEvery = value;
        settingsSeed = seed * 7919;
        return 1;
    }
    if ( !strcmp( word, "fail" ) ) {
        Expand( p, other, sizeof( other ) );
        Fail( "%s", other );
    }
    if ( !strcmp( word, "stop" ) ) {
        Port_Exit( 0 );
    }
    if ( !strcmp( word, "if" ) ) {
        TakeCondition( p, &yes );
        if ( !yes ) {
            at = lines[at].match;           // the line after the else or the end
        }
        return 1;
    }
    if ( !strcmp( word, "else" ) ) {        // the end of the part that was done
        for ( ; !strncmp( lines[at].text, "else", 4 ); at++ ) {
            int depth = 1;

            while ( depth ) {
                Word( lines[++at].text, word, sizeof( word ) );
                depth += !strcmp( word, "if" ) || !strcmp( word, "loop" );
                depth -= !strcmp( word, "end" );
            }
        }
        at--;
        return 1;
    }
    if ( !strcmp( word, "loop" ) ) {
        value = 0x7FFFFFFF;
        if ( *p ) {
            TakeValue( p, &value );
        }
        lines[at].counter = value;
        if ( value <= 0 ) {
            at = lines[at].match;
        }
        return 1;
    }
    if ( !strcmp( word, "end" ) ) {
        int from = lines[at].match;

        if ( !strncmp( lines[from].text, "loop", 4 ) && --lines[from].counter > 0 ) {
            at = from;                      // the line after the loop
        }
        return 1;
    }
    Fail( "no such command" );
}

void Play_Frame( void )
{
    int steps;

    if ( !active || InSettings() ) {
        return;
    }
    for ( steps = 0; at < lineCount; steps++ ) {
        const char *text = lines[at].text;

        if ( steps > 100000 ) {
            Fail( "a loop in which no time passes" );
        }
        if ( !started ) {
            started = 1;
            startFrame = frameCount;
        }
        trying = !strncmp( text, "try ", 4 );
        if ( !Step( trying ? text + 4 : text ) ) {
            OpenSettings();
            return;
        }
        at++;
        started = 0;
    }
    Log_Always( "play: the end of the file" );
    Port_Exit( 0 );
}
