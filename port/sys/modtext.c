// modtext.c -- reads mod.txt: what a mod is called, what the player can choose of it, and what belongs to which choice
//
// The format is in port/MODDING.md, for those who write one. It is a list of lines, each a word and what it is about. What is wrong in one is said with the
// number of its line, for whoever makes the mod (--check-mods, and the first one on the page of the mods). Most mistakes cost one line. One in the options
// makes the mod unusable: the player would choose something else than what is written there.
//
// This only reads. Whether the files are there, and what is in them, is for modcontent.c and modmusic.c.
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "achieve.h"
#include "modfiles.h"
#include "modtext.h"
#include "modwords.h"
#include "music.h"
#include "places.h"

#define MOST_TEXT           262144              // bytes of the file
#define MOST_DISCS          8
#define MOST_PIECES_NAMED   512
#define MOST_LINES          4096                // with something in it
#define MOST_FAULTS         100
#define MOST_LOUDNESS       400

void ModText_Free( modText_t *of )
{
    int i;

    if ( of ) {
        for ( i = 0; i < of->discCount; i++ ) {
            free( of->discs[i].image );
        }
        free( of->bytes );
        free( of->discs );
        free( of->pieces );
        free( of->options );
        free( of->lines );
        free( of->faults );
        free( of );
    }
}

void ModText_Fault( modText_t *of, int line, int isFatal, const char *format, ... )
{
    va_list     args;
    modFault_t  *more, *to;
    int         i;

    for ( i = 0; i < of->faultCount; i++ ) {
        if ( line && of->faults[i].line == line && of->faults[i].isFatal >= isFatal ) {
            return;
        }
    }
    if ( of->faultCount == MOST_FAULTS || !( more = realloc( of->faults, ( of->faultCount + 1 ) * sizeof( *more ) ) ) ) {
        return;
    }
    of->faults = more;
    for ( i = of->faultCount++; i > 0 && more[i - 1].line > line; i-- ) {
        more[i] = more[i - 1];
    }
    to = &more[i];
    to->line = line;
    to->isFatal = isFatal;
    va_start( args, format );
    vsnprintf( to->text, sizeof( to->text ), format, args );
    va_end( args );
}

const modFault_t *ModText_FirstFault( const modText_t *of, int isFatal )
{
    int i;

    for ( i = 0; i < of->faultCount; i++ ) {
        if ( !of->faults[i].isFatal == !isFatal ) {
            return &of->faults[i];
        }
    }
    return NULL;
}

/* ===== Parts of a line ===== */

char *Text_Trim( char *text )
{
    char *end;

    while ( *text == ' ' || *text == '\t' ) {
        text++;
    }
    for ( end = text + strlen( text ); end > text && ( end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' ); end-- ) {
    }
    *end = 0;
    return text;
}

char *Text_CutOff( char *text )
{
    int quoted = 0;

    for ( ; *text && ( quoted || *text != ';' ); text++ ) {
        quoted ^= *text == '"';
    }
    if ( !*text ) {
        return NULL;
    }
    *text = 0;
    return text + 1;
}

char *Text_Unquote( char *text )
{
    text = Text_Trim( text );
    if ( *text == '"' && strlen( text ) > 1 && text[strlen( text ) - 1] == '"' ) {
        text[strlen( text ) - 1] = 0;
        text++;
    }
    return text;
}

// The first word is taken off, and what follows it is given: "loudness 80" gives "80".
static char *AfterWord( char *text )
{
    char *end = text + strcspn( text, " \t" );

    if ( *end ) {
        *end++ = 0;
    }
    return Text_Trim( end );
}

static int ReadNumber( const char *text, double most, double *to )
{
    char *end;

    *to = strtod( text, &end );
    return end > text && !end[strspn( end, " \t" )] && *to >= 0 && *to <= most;     // not for one that is no number either
}

// A place on a disc: decimal, or 0x and hexadecimal. from: is moved behind it and the one letter "end", which may be 0.
static int ReadPlace( char **from, char end, unsigned most, unsigned *to )
{
    char                *stop;
    unsigned long long  value;

    if ( **from < '0' || **from > '9' ) {
        return 0;
    }
    value = strtoull( *from, &stop, ( *from )[0] == '0' && ( ( *from )[1] | 32 ) == 'x' ? 16 : 10 );
    stop += end != ' ' ? strspn( stop, " \t" ) : 0;
    if ( *stop != end || value > most ) {
        return 0;
    }
    stop += *stop != 0;
    *from = stop + strspn( stop, " \t" );
    *to = value;
    return 1;
}

int ModText_ReadWish( char *text, soundWish_t *to )
{
    double  number;
    char    word[20];

    text = Text_Trim( text );
    if ( !*text ) {
        return 1;
    }
    snprintf( word, sizeof( word ), "%.*s", (int)strcspn( text, " \t" ), text );
    text = Text_Trim( text + strcspn( text, " \t" ) );
    if ( !strcasecmp( word, "once" ) && !*text ) {
        to->isOnce = 1;
        return 1;
    }
    if ( !strcasecmp( word, "from" ) ) {
        return ReadNumber( text, 1e6, &to->from );
    }
    if ( !strcasecmp( word, "to" ) ) {
        return ReadNumber( text, 1e6, &to->to );
    }
    if ( strcasecmp( word, "loudness" ) ) {
        return 0;
    }
    if ( !strncasecmp( text, "auto", 4 ) && ( !text[4] || text[4] == ' ' || text[4] == '\t' ) ) {
        to->isAuto = 1;
        text = Text_Trim( text + 4 );
        if ( !*text ) {
            to->loudness = 100;
            return 1;
        }
    } else {
        to->isAuto = 0;
    }
    if ( !ReadNumber( text, MOST_LOUDNESS, &number ) ) {
        return 0;
    }
    to->loudness = lrint( number );
    return 1;
}

static const soundWish_t nothingSaid = { .from = -1, .to = -1, .loudness = -1 };

/* ===== The words ===== */

typedef struct {
    modText_t       *of;
    int             line;
    modOption_t     *option;                    // the one whose lines come now, or NULL
    int             value;                      // of it; -1: none has been named yet
    const char      *heading;                   // that no option has taken yet
    const char      *standard;                  // of "default"
    int             standardLine;
    int             afterOptions;               // a heading ended the options so far
} reading_t;

#define FAULT( fatal, ... )     ModText_Fault( r->of, r->line, fatal, __VA_ARGS__ )

// One more in a list of the text's, all 0; NULL: that is too many.
static void *Another( void **list, int *count, int most, size_t size )
{
    char *more = *count % 16 ? *list : realloc( *list, ( *count + 16 ) * size );

    if ( !more || *count == most ) {
        *list = more ? more : *list;
        return NULL;
    }
    *list = more;
    memset( more + *count * size, 0, size );
    return more + ( *count )++ * size;
}

// As the page writes it: a letter that takes several bytes is one there.
static int Letters( const char *text )
{
    char plain[400];

    Achieve_Letters( plain, sizeof( plain ), text );
    return strlen( plain );
}

static void EndOption( reading_t *r )
{
    int found;

    if ( !r->option ) {
        return;
    }
    if ( !r->option->count ) {
        ModText_Fault( r->of, r->option->line, 1, "the option \"%.40s\" has no value: lines with \"value\" belong under it", r->option->name );
    } else if ( r->standard ) {
        found = ModText_FindValue( r->option, r->standard );
        if ( found < 0 ) {
            ModText_Fault( r->of, r->standardLine, 1, "the option \"%.40s\" has no value \"%.40s\"", r->option->name, r->standard );
        } else {
            r->option->standard = found;
        }
    }
    r->option = NULL;
    r->standard = NULL;
}

int ModText_FindValue( const modOption_t *of, const char *name )
{
    int i;

    for ( i = 0; i < of->count && strcasecmp( of->values[i], name ); i++ ) {
    }
    return i < of->count ? i : -1;
}

static void ReadOption( reading_t *r, char *text, int isSwitch )
{
    modOption_t *to;
    int         i;

    EndOption( r );
    if ( !*text || strchr( text, '=' ) || strchr( text, ';' ) ) {
        FAULT( 1, *text ? "the name of an option cannot have \"=\" or \";\" in it" : "the option has no name" );
        text = *text ? text : "?";
    }
    for ( i = 0; i < r->of->optionCount; i++ ) {
        if ( !strcasecmp( r->of->options[i].name, text ) ) {
            FAULT( 1, "there is an option \"%.40s\" already, in line %d", text, r->of->options[i].line );
        }
    }
    to = Another( (void **)&r->of->options, &r->of->optionCount, MOST_OPTIONS, sizeof( *to ) );
    if ( !to ) {
        FAULT( 1, "there are more than %d options", MOST_OPTIONS );
        return;
    }
    to->name = text;
    to->help = "";
    to->heading = r->heading;
    to->line = r->line;
    to->isSwitch = isSwitch;
    r->heading = NULL;
    r->option = to;
    r->value = -1;
    r->afterOptions = 0;
    if ( isSwitch ) {
        to->values[0] = "Off";
        to->values[1] = "On";
        to->count = 2;
        to->standard = r->value = 1;
    }
    if ( Letters( text ) > ROW_LETTERS - ( isSwitch ? 3 : 1 ) ) {
        FAULT( 0, "the name of this option is too long for the page: with its value it has room for %d letters", ROW_LETTERS );
    }
}

// What stands behind the "=": the sound, and more of it behind each ";".
static int ReadSound( reading_t *r, char *text, const char **what, soundWish_t *wish )
{
    char *rest = Text_CutOff( text ), *one;

    *what = Text_Unquote( text );
    *wish = nothingSaid;
    if ( !**what ) {
        FAULT( 0, "behind the \"=\" a sound file is missing" );
        return 0;
    }
    while ( rest ) {
        one = rest;
        rest = Text_CutOff( one );
        if ( !ModText_ReadWish( one, wish ) ) {
            FAULT( 0, "\"%.40s\" is not understood", Text_Trim( one ) );
            return 0;
        }
    }
    return 1;
}

static modLine_t *AddLine( reading_t *r, modLineKind_t kind )
{
    modLine_t *to;

    if ( r->option && r->value < 0 ) {
        FAULT( 1, "this stands between an option and its first value: put it under the value that it belongs to" );
        return NULL;
    }
    if ( !r->option && ( r->afterOptions || r->of->optionCount ) ) {
        FAULT( 1, "this stands under no value: what always counts belongs above the first option" );
        return NULL;
    }
    to = Another( (void **)&r->of->lines, &r->of->lineCount, MOST_LINES, sizeof( *to ) );
    if ( !to ) {
        FAULT( 1, "there are too many lines" );
        return NULL;
    }
    to->kind = kind;
    to->option = r->option ? r->option - r->of->options : -1;
    to->value = r->option ? r->value : 0;
    to->line = r->line;
    to->wish = nothingSaid;
    return to;
}

static void ReadValue( reading_t *r, char *text )
{
    char        *sound = strchr( text, '=' );
    modLine_t   *line;

    if ( !r->option || r->option->isSwitch ) {
        FAULT( 1, r->option ? "a switch has the values Off and On, and no others" : "this value stands under no option" );
        return;
    }
    if ( sound ) {
        *sound++ = 0;
    }
    text = Text_Trim( text );
    if ( !*text || strchr( text, ';' ) ) {
        FAULT( 1, *text ? "the name of a value cannot have \";\" in it" : "the value has no name" );
        return;
    }
    if ( ModText_FindValue( r->option, text ) >= 0 ) {
        FAULT( 1, "the option \"%.40s\" has two values \"%.40s\"", r->option->name, text );
        return;
    }
    if ( r->option->count == MOST_VALUES ) {
        FAULT( 1, "an option can have %d values, and this is one more", MOST_VALUES );
        return;
    }
    r->value = r->option->count++;
    r->option->values[r->value] = text;
    if ( Letters( r->option->name ) + Letters( text ) > ROW_LETTERS ) {
        FAULT( 0, "\"%.40s\" and \"%.40s\" together are too long for the page: there is room for %d letters", r->option->name, text, ROW_LETTERS );
    }
    if ( sound ) {
        soundWish_t wish;
        const char  *what;

        if ( ReadSound( r, sound, &what, &wish ) && ( line = AddLine( r, MOD_MUSIC ) ) ) {
            line->what = what;
            line->wish = wish;
        }
    }
}

static void ReadUse( reading_t *r, char *text )
{
    modLine_t *line;

    text = Text_Unquote( text );
    if ( !*text ) {
        FAULT( 1, "a file or a folder of the mod is missing here" );
        return;
    }
    line = AddLine( r, MOD_USE );
    if ( line ) {
        line->what = text;
    }
}

static void ReadMusic( reading_t *r, char *text )
{
    char        *sound = strchr( text, '=' );
    modLine_t   *line;
    soundWish_t wish;
    const char  *what;

    if ( !sound ) {
        FAULT( 0, "this wants a piece of the game's music, \"=\", and what is to play for it" );
        return;
    }
    *sound++ = 0;
    text = Text_Trim( text );
    if ( ReadSound( r, sound, &what, &wish ) && ( line = AddLine( r, MOD_MUSIC ) ) ) {
        line->tunes = text;
        line->what = what;
        line->wish = wish;
    }
}

// text "Zepet" = "Gepetto"
static void ReadWord( reading_t *r, char *text )
{
    char        *equals = text, *from, *to;
    modLine_t   *line;
    int         quoted = 0;

    for ( ; *equals && ( quoted || *equals != '=' ); equals++ ) {
        quoted ^= *equals == '"';
    }
    if ( !*equals ) {
        FAULT( 0, "this wants a word of the game's texts, \"=\", and what the game is to say in its place" );
        return;
    }
    *equals = 0;
    from = Text_Unquote( text );
    to = Text_Unquote( equals + 1 );
    if ( !*from || !*to ) {
        FAULT( 0, *from ? "behind the \"=\" the new word is missing" : "the word of the game is missing" );
    } else if ( strlen( from ) > MOST_WORD || strlen( to ) > MOST_WORD ) {
        FAULT( 0, "this is longer than %d letters", MOST_WORD );
    } else if ( !Words_IsLetters( from ) || !Words_IsLetters( to ) ) {
        FAULT( 0, "the game's letters are those of English: it has no picture of one in \"%.40s\"", Words_IsLetters( from ) ? to : from );
    } else if ( ( line = AddLine( r, MOD_WORD ) ) ) {
        line->what = from;
        line->with = to;
    }
}

/* ===== The discs of other games ===== */

static int ReadEcho( char *text, int *kind, int *depth )
{
    unsigned a, b;

    if ( !ReadPlace( &text, ' ', OTHER_ECHO_KINDS - 1, &a ) || !ReadPlace( &text, 0, 0x7FFF, &b ) ) {
        return 0;
    }
    *kind = a;
    *depth = b;
    return 1;
}

static void ReadDisc( reading_t *r, char *text )
{
    char        *rest = Text_CutOff( text ), *boot = strchr( text, '=' );
    modDisc_t   *to;
    int         i;

    if ( !boot ) {
        FAULT( 0, "this wants a name of your own, \"=\", and the file that the disc starts, such as SCUS_944.84" );
        return;
    }
    *boot++ = 0;
    text = Text_Trim( text );
    for ( i = 0; i < r->of->discCount && strcasecmp( r->of->discs[i].name, text ); i++ ) {
    }
    to = i == r->of->discCount ? Another( (void **)&r->of->discs, &r->of->discCount, MOST_DISCS, sizeof( *to ) ) : NULL;
    if ( !to ) {
        FAULT( 0, i < r->of->discCount ? "there is a disc of this name already" : "there are more than 8 discs" );
        return;
    }
    to->name = text;
    to->boot = to->title = Text_Unquote( boot );
    to->echoKind = OTHER_ECHO_KIND;
    to->echoDepth = OTHER_ECHO_DEPTH;
    to->line = r->line;
    while ( rest ) {
        char *one = rest, *what;

        rest = Text_CutOff( one );
        one = Text_Trim( one );
        if ( !*one ) {
            continue;
        }
        what = AfterWord( one );
        if ( !strcasecmp( one, "title" ) && *what ) {
            to->title = what;
        } else if ( strcasecmp( one, "echo" ) || !ReadEcho( what, &to->echoKind, &to->echoDepth ) ) {
            FAULT( 0, strcasecmp( one, "echo" ) ? "\"%.40s\" is not understood" : "\"%.40s\" wants a kind from 0 to 9 and a depth from 0 to 0x7FFF", one );
        }
    }
}

enum { HAS_SET = 1, HAS_BANK = 2, HAS_SAMPLES = 4, HAS_TUNES = 8, HAS_SEQUENCE = 16, HAS_SECTORS = 32, HAS_XA = 64, HAS_TUNE = 128 };

// One of those behind the ";" of a piece on a disc: which it is, or 0.
static int ReadPiecePart( modPiece_t *to, char *text )
{
    static const struct { const char *word; int is; } places[] = {
        { "set", HAS_SET }, { "bank", HAS_BANK }, { "samples", HAS_SAMPLES }, { "tunes", HAS_TUNES }, { "sequence", HAS_SEQUENCE }
    };
    char        *what = AfterWord( text );
    unsigned    at, end, i;

    for ( i = 0; i < sizeof( places ) / sizeof( places[0] ); i++ ) {
        if ( !strcasecmp( text, places[i].word ) ) {
            unsigned *place = places[i].is == HAS_SAMPLES ? &to->of.samples : places[i].is & ( HAS_TUNES | HAS_SEQUENCE ) ? &to->of.tunes : &to->of.bank;

            return ReadPlace( &what, 0, 0x7FFFFFFF, place ) ? places[i].is : 0;
        }
    }
    if ( !strcasecmp( text, "tune" ) && ReadPlace( &what, 0, 3, &at ) ) {
        to->of.tune = at;
        return HAS_TUNE;
    }
    if ( !strcasecmp( text, "sectors" ) && ReadPlace( &what, '-', 0xFFFFF, &at ) && ReadPlace( &what, 0, 0xFFFFF, &end ) && at <= end ) {
        to->of.firstSector = at;
        to->of.lastSector = end;
        return HAS_SECTORS;
    }
    if ( !strcasecmp( text, "xa" ) && ReadPlace( &what, ' ', 255, &at ) && ReadPlace( &what, 0, 31, &end ) ) {
        to->of.xaFile = at;
        to->of.xaChannel = end;
        return HAS_XA;
    }
    return 0;
}

static void ReadPiece( reading_t *r, char *text )
{
    char        *rest = Text_CutOff( text ), *file = strchr( text, '=' ), *colon;
    modPiece_t  *to;
    int         has = 0, i;

    if ( !file ) {
        FAULT( 0, "this wants a name of your own, \"=\", and where the piece is" );
        return;
    }
    *file++ = 0;
    text = Text_Trim( text );
    file = Text_Unquote( file );
    if ( !*text || !*file ) {
        FAULT( 0, *text ? "behind the \"=\" the file is missing" : "the piece has no name" );
        return;
    }
    if ( ModText_Piece( r->of, text ) >= 0 ) {
        FAULT( 0, "there is a piece \"%.40s\" already, in line %d", text, r->of->pieces[ModText_Piece( r->of, text )].line );
        return;
    }
    to = Another( (void **)&r->of->pieces, &r->of->pieceCount, MOST_PIECES_NAMED, sizeof( *to ) );
    if ( !to ) {
        FAULT( 0, "there are more than %d pieces", MOST_PIECES_NAMED );
        return;
    }
    to->name = text;
    to->disc = -1;
    to->wish = nothingSaid;
    to->line = r->line;
    to->isWrong = 1;                            // until all of it has been read
    colon = strchr( file, ':' );
    if ( colon ) {
        *colon = 0;
        for ( i = 0; i < r->of->discCount && strcasecmp( r->of->discs[i].name, Text_Trim( file ) ); i++ ) {
        }
        if ( i == r->of->discCount ) {
            FAULT( 0, "there is no disc \"%.40s\" above this line", Text_Trim( file ) );
            return;
        }
        to->disc = i;
        to->of.echoKind = r->of->discs[i].echoKind;
        to->of.echoDepth = r->of->discs[i].echoDepth;
        file = Text_Trim( colon + 1 );
    }
    to->file = to->of.file = file;
    while ( rest ) {
        char    *one = rest, word[20], kept[60];
        int     is;

        rest = Text_CutOff( one );
        one = Text_Trim( one );
        if ( !*one || ModText_ReadWish( one, &to->wish ) ) {
            continue;
        }
        snprintf( kept, sizeof( kept ), "%s", one );
        snprintf( word, sizeof( word ), "%.*s", (int)strcspn( one, " \t" ), one );
        if ( to->disc >= 0 && !strcasecmp( word, "echo" ) ) {
            if ( ReadEcho( AfterWord( one ), &to->of.echoKind, &to->of.echoDepth ) ) {
                continue;
            }
            is = 0;
        } else {
            is = to->disc >= 0 ? ReadPiecePart( to, one ) : 0;
        }
        if ( !is ) {
            FAULT( 0, "\"%.40s\" is not understood", kept );
            return;
        }
        has |= is;
    }
    if ( to->disc >= 0 ) {
        int without = has & ~HAS_TUNE;

        if ( without == HAS_SET ) {
            to->of.kind = OTHER_SET;
        } else if ( without == ( HAS_BANK | HAS_SAMPLES | HAS_TUNES ) ) {
            to->of.kind = OTHER_PARTS;
        } else if ( without == ( HAS_BANK | HAS_SAMPLES | HAS_SEQUENCE ) && !( has & HAS_TUNE ) ) {
            to->of.kind = OTHER_SEQUENCE;
        } else if ( without == ( HAS_SECTORS | HAS_XA ) && !( has & HAS_TUNE ) ) {
            to->of.kind = OTHER_XA;
        } else {
            FAULT( 0, "a piece on a disc has \"set\", or \"bank\", \"samples\" and \"tunes\" or \"sequence\", or \"sectors\" and \"xa\", and nothing of the others" );
            return;
        }
        if ( to->of.kind != OTHER_XA && ( to->wish.from >= 0 || to->wish.to >= 0 ) ) {
            FAULT( 0, "\"from\" and \"to\" are for recorded sound: this tune says itself where it repeats" );
            return;
        }
        to->of.from = to->wish.from > 0 ? to->wish.from : 0;
        to->of.to = to->wish.to > 0 ? to->wish.to : 0;
        to->of.isOnce = to->wish.isOnce;
    }
    to->isWrong = 0;
}

const char *ModText_MissingDisc( const modText_t *of )
{
    int i;

    for ( i = 0; of && i < of->discCount; i++ ) {
        if ( !of->discs[i].image ) {
            return of->discs[i].title;
        }
    }
    return NULL;
}

int ModText_Piece( const modText_t *of, const char *name )
{
    int i;

    for ( i = 0; i < of->pieceCount && strcasecmp( of->pieces[i].name, name ); i++ ) {
    }
    return i < of->pieceCount ? i : -1;
}

/* ===== The file ===== */

static int IsNewer( const char *wanted )        // than this port
{
    int a[3] = { 0 }, b[3] = { 0 }, i;

    if ( sscanf( wanted, "%d.%d.%d", &a[0], &a[1], &a[2] ) < 1 ) {
        return -1;
    }
    sscanf( GAME_VERSION, "%d.%d.%d", &b[0], &b[1], &b[2] );
    for ( i = 0; i < 2 && a[i] == b[i]; i++ ) {
    }
    return a[i] > b[i];
}

static void ReadAbout( reading_t *r, const char *text )
{
    size_t at = strlen( r->of->about );

    if ( at + strlen( text ) + 1 >= sizeof( r->of->about ) ) {
        FAULT( 0, "the text about the mod is longer than %d letters: the rest is not shown", ABOUT_LETTERS );
    }
    snprintf( r->of->about + at, sizeof( r->of->about ) - at, "%s%s", at ? " " : "", text );
}

static void ReadFor( reading_t *r, char *text )
{
    char    copy[1000], *name, *next;
    char    piece[MUSIC_NAME];

    if ( !r->option ) {
        FAULT( 1, "this stands under no option" );
        return;
    }
    r->option->tunes = text;
    snprintf( copy, sizeof( copy ), "%s", text );
    for ( name = strtok_r( copy, " \t,", &next ); name; name = strtok_r( NULL, " \t,", &next ) ) {
        if ( !Music_ReadName( name, piece ) ) {
            FAULT( 0, "\"%.40s\" is no name of a piece: --list-music has them all", name );
        }
    }
}

static void ReadLine( reading_t *r, char *line )
{
    modText_t   *of = r->of;
    char        *text;
    int         newer;

    line = Text_Trim( line );
    if ( !*line || *line == '#' ) {
        return;
    }
    text = AfterWord( line );
    if ( line[strlen( line ) - 1] == ':' ) {    // "name: ..." is what many are used to
        line[strlen( line ) - 1] = 0;
    }
    if ( !strcasecmp( line, "name" ) ) {
        of->name = text;
        if ( Letters( text ) > TITLE_LETTERS ) {
            FAULT( 0, "the name is too long for the page, which has room for %d letters", TITLE_LETTERS );
        }
    } else if ( !strcasecmp( line, "author" ) ) {
        of->author = text;
    } else if ( !strcasecmp( line, "version" ) ) {
        of->version = text;
    } else if ( !strcasecmp( line, "about" ) ) {
        ReadAbout( r, text );
    } else if ( !strcasecmp( line, "needs" ) ) {
        newer = IsNewer( text );
        if ( newer > 0 ) {
            FAULT( 1, "it needs " GAME_TITLE " %.20s or newer, and this is " GAME_VERSION, text );
        } else if ( newer < 0 ) {
            FAULT( 0, "\"%.20s\" is no version, such as " GAME_VERSION, text );
        }
    } else if ( !strcasecmp( line, "use" ) ) {
        ReadUse( r, text );
    } else if ( !strcasecmp( line, "music" ) ) {
        ReadMusic( r, text );
    } else if ( !strcasecmp( line, "text" ) ) {
        ReadWord( r, text );
    } else if ( !strcasecmp( line, "heading" ) ) {
        EndOption( r );
        r->heading = text;
        r->afterOptions = of->optionCount > 0;
    } else if ( !strcasecmp( line, "option" ) || !strcasecmp( line, "switch" ) ) {
        ReadOption( r, text, ( *line | 32 ) == 's' );
    } else if ( !strcasecmp( line, "value" ) ) {
        ReadValue( r, text );
    } else if ( !strcasecmp( line, "for" ) ) {
        ReadFor( r, text );
    } else if ( !strcasecmp( line, "help" ) || !strcasecmp( line, "default" ) ) {
        if ( !r->option ) {
            FAULT( 1, "this stands under no option" );
        } else if ( ( *line | 32 ) == 'd' ) {
            r->standard = text;
            r->standardLine = r->line;
        } else {
            r->option->help = text;
            if ( Letters( text ) > HELP_LETTERS ) {
                FAULT( 0, "this help is too long for the page, which has room for %d letters", HELP_LETTERS );
            }
        }
    } else if ( !strcasecmp( line, "disc" ) ) {
        ReadDisc( r, text );
    } else if ( !strcasecmp( line, "piece" ) ) {
        ReadPiece( r, text );
    } else {
        FAULT( 0, "the word \"%.30s\" is not known, so this line is passed over", line );
    }
}

modText_t *ModText_Read( const char *path )
{
    modText_t   *of = calloc( 1, sizeof( *of ) );
    reading_t   r = { .of = of, .value = -1 };
    char        *line, *next, *at;
    int         i, k;

    if ( !of || !( of->bytes = ModFile_Text( path, MOST_TEXT ) ) ) {
        free( of );
        return NULL;
    }
    of->name = of->author = of->version = "";
    for ( at = of->bytes; *at; at++ ) {         // as the names in a .zip are
        *at = *at == '\\' ? '/' : *at;
    }
    for ( line = of->bytes; line; line = next ) {
        next = strchr( line, '\n' );
        if ( next ) {
            *next++ = 0;
        }
        r.line++;
        ReadLine( &r, line );
    }
    EndOption( &r );
    for ( i = 0; i < of->lineCount; i++ ) {
        modLine_t   *l = &of->lines[i];

        if ( l->kind == MOD_MUSIC && !l->tunes ) {
            l->tunes = of->options[l->option].tunes;
            if ( !l->tunes ) {
                ModText_Fault( of, l->line, 0, "for which pieces is it? The option \"%.40s\" has no line \"for\"", of->options[l->option].name );
                l->tunes = "";
            }
        }
        k = l->kind == MOD_MUSIC ? ModText_Piece( of, l->what ) : -1;
        if ( k >= 0 && of->pieces[k].isWrong ) {
            ModText_Fault( of, l->line, 0, "the piece \"%.40s\" cannot be used: see line %d", l->what, of->pieces[k].line );
        }
    }
    return of;
}

static int IsWithin( const char *way, const char *named )
{
    size_t length = strlen( named );

    while ( length && named[length - 1] == '/' ) {
        length--;
    }
    return length && !strncasecmp( way, named, length ) && ( !way[length] || way[length] == '/' );
}

int ModText_NamesFile( const modText_t *of, const char *way, const char *within )
{
    int i;

    for ( i = 0; i < of->lineCount; i++ ) {
        if ( of->lines[i].kind != MOD_WORD && IsWithin( way, of->lines[i].what ) && !IsWithin( within, of->lines[i].what ) ) {
            return 1;
        }
    }
    for ( i = 0; i < of->pieceCount; i++ ) {
        if ( of->pieces[i].disc < 0 && of->pieces[i].file && IsWithin( way, of->pieces[i].file ) && !IsWithin( within, of->pieces[i].file ) ) {
            return 1;
        }
    }
    return 0;
}
