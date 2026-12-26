// words.c -- a mod's words in the texts of the game: where the game draws one (port/sys/modwords.c has the words, port/MODDING.md what a maker can do)
//
// The linker leads the game's calls of a few functions here while a mod has such words (before.S). Each gives the function a changed copy of the text and
// leaves the game's own memory as it was, so nothing of a mod gets into a save or a save state:
//
// - Menu_TypeText types the text boxes, a letter a frame, and remembers how far it is as a place in the text of the script. For the time of the call that is a place in
//   our copy, and after it the place in the script again. The copy is made anew each frame; it is the same as long as the words are;
// - Menu_DrawText and Menu_LoadText draw a line at once, and the queue for the video memory keeps the game's own address of it;
// - Menu_Printf puts names and numbers together: here behind its Sys_VSprintf, in a buffer that every call fills anew.
//
// The names that the player has given stay as they are, also when one of them is such a word: those of the characters, and of an ARM, a Fast Draw or a spell
// that is no longer called as on the disc.
#include "common.h"
#include <memory.h>
#include <strings.h>
#include "main/main.h"
#include "../sys/modwords.h"
#include "mapview.h"
#include "state.h"
#include "words.h"

#define BOXES           4                       // of the list of text boxes; the game never has more than two
#define ARGUMENTS       10                      // of a text, by one digit
#define NAME_ARGS       8                       // of one Menu_Printf
#define PRINT_ROOM      0x140                   // printfText
#define SPRITES         500                     // letters of one picture (textSprtPool), and how many of them stay for the game's own texts
#define SPRITES_LEFT    100
#define PROGRAM         "\\EXE\\WILDARMS.EXE;1"
#define TABLES          0x80011420              // the game's names and tables: from the program's first byte in memory,
#define TABLES_BYTES    0xD100
#define TABLES_AT       0x800                   // and in the file
#define FIRST_OF_MENU   0x801B0000              // UT0.OVR: what it prints with %s are the names in saves and of files

extern __typeof__( Menu_TypeText )      __real_Menu_TypeText;
extern __typeof__( Menu_DrawText )      __real_Menu_DrawText;
extern __typeof__( Menu_LoadText )      __real_Menu_LoadText;
extern __typeof__( Menu_DrawTextLines ) __real_Menu_DrawTextLines;
extern __typeof__( Sys_VSprintf )       __real_Sys_VSprintf;

static wordsText_t  copies[BOXES], line;
static char         arguments[ARGUMENTS][100];  // changed strings that code 1 puts into a text
STATE_OUT( "used within one call", copies, line, arguments );

static const char *const    party[] = { charNames[0], charNames[1], charNames[2], charNames[3], NULL };

// Whether a name in the game's tables is another than the disc has there: the player has given it, or it comes from the save.
static int IsRenamed( const char *at )
{
    static char tables[TABLES_BYTES + 1];
    static int  isRead;
    STATE_OUT( "of the disc", tables, isRead );
    u32         place = (u32)at - TABLES;

    if ( place >= TABLES_BYTES ) {
        return 0;
    }
    if ( !isRead ) {
        isRead = Disc_ReadPart( PROGRAM, TABLES_AT, tables, TABLES_BYTES ) ? 1 : -1;
    }
    return isRead > 0 && memcmp( at, tables + place, strlen( at ) + 1 ) != 0;
}

static int IsPlayers( const void *text )
{
    const char *at = text;

    return IsRenamed( at ) || ( at >= charNames[0] && at < charNames[4] ) || ( at >= nameText && at < nameText + sizeof( nameText ) );
}

static int IsOurs( const void *text )
{
    const char *at = text;

    return ( at >= (char *)&line && at < (char *)( &line + 1 ) ) || ( at >= arguments[0] && at < arguments[ARGUMENTS] );
}

/* ===== The text boxes ===== */

// How far a box was. A place in the script says it but for one thing: several letters of ours may stand for one of the game's.
static struct {
    u8          *text;                          // where the text begins that the box shows
    u8          *at;                            // the game's place after the last call
    s32         ours;                           // and ours, in the copy of this text with these words:
    u8          *of;
    u32         sum;
} boxes[BOXES];
STATE_CONSOLE( 1, boxes );

typedef struct {
    menuTextLine_t  *line;                      // NULL: the box has the game's own text
    u8              *text;                      // of the game, that the copy is of
    char            *had;                       // line->text
} swap_t;

// How many letters a code puts in.
static int Inserted( int code, int digit )
{
    char *text;

    if ( digit < 0 || digit > 9 ) {
        return 0;
    }
    switch ( code ) {
    case 5:
        return strlen( charNames[digit >= 4 ? gameState.party.ids[0] : digit] );
    case 6:
        text = itemNames[scriptBlock.vars[digit].n & 0xFF]->name;
        break;
    case 7:
        text = spellNames[scriptBlock.vars[digit].n & 0x7F] + 1;
        break;
    case 10:
        text = toolNames[scriptBlock.vars[digit].n % 12u];
        break;
    case 1:
        text = scriptBlock.vars[digit].str;
        break;
    default:
        return strlen( Sys_IntToStr( scriptBlock.vars[digit].n, code == 4 ? 16 : 10 ) );
    }
    return (u32)text < 0x80010000 || (u32)text >= 0x80200000 ? 0 : strlen( text );
}

// The line that is being typed, or NULL.
static menuTextLine_t *TypedLine( menuTextBox_t *box )
{
    s32 lines = box->lastLine + 1 < box->lineCount ? box->lastLine + 1 : box->lineCount, n;

    for ( n = 0; n < lines; n++ ) {
        menuTextLine_t *of = &box->lines[( n + box->scrolled + box->dropped ) % box->lineCount];

        if ( of->endW == 0 ) {
            return (u32)of->text < 0x10000 ? NULL : of;
        }
    }
    return NULL;
}

static void PutIn( s32 number, swap_t *to )
{
    menuTextBox_t   *box = textBoxList[number];
    menuTextLine_t  *of = box->open && box->lineCount > 0 ? TypedLine( box ) : NULL;
    wordsText_t     *copy = &copies[number];
    s32             room = ( box->panel.rect.w - 16 ) / 8, changed = 0;
    u8              *at;

    to->line = NULL;
    if ( of == NULL || IsPlayers( of->text ) ) {
        return;
    }
    room = room < 8 || room > WORDS_ROOM ? WORDS_ROOM : room;
    at = (u8 *)of->text + of->pos;
    if ( of->pos == 0 && of->glyphs == 0 && box->lastLine == 0 && textReturnDepth == 0 ) {
        boxes[number].text = (u8 *)of->text;
    }
    // it goes on in the text that the box began with, or it is a name that a code has put in
    to->text = boxes[number].text;
    if ( to->text != NULL && at >= to->text ) {
        changed = Words_Change( to->text, room, box->lineCount, Inserted, NULL, copy );
        if ( at > to->text + copy->oldLength ) {
            to->text = NULL;
        }
    } else {
        to->text = NULL;
    }
    if ( to->text == NULL ) {
        to->text = (u8 *)of->text;
        changed = Words_Change( to->text, room, box->lineCount, Inserted, NULL, copy );
    }
    if ( !changed ) {
        return;
    }
    to->line = of;
    to->had = of->text;
    of->text = (char *)copy->text;
    of->pos = boxes[number].at == at && boxes[number].of == to->text && boxes[number].sum == wordsSum ? boxes[number].ours : Words_Place( copy, at - to->text );
}

// The game's address for one in our copy.
static u8 *Home( const swap_t *of, const wordsText_t *copy, const char *at )
{
    return of->text + copy->back[(u8 *)at - copy->text];
}

static void Remember( s32 number, const swap_t *of, const wordsText_t *copy, const char *at )
{
    boxes[number].at = Home( of, copy, at );
    boxes[number].ours = (u8 *)at - copy->text;
    boxes[number].of = of->text;
    boxes[number].sum = wordsSum;
}

static int IsIn( const wordsText_t *copy, const char *at )
{
    return (u8 *)at >= copy->text && (u8 *)at <= copy->text + copy->length;
}

static void TakeOut( s32 number, const swap_t *of )
{
    menuTextBox_t       *box = textBoxList[number];
    const wordsText_t   *copy = &copies[number];
    s32                 i;

    for ( i = 0; i < 5; i++ ) {
        menuTextLine_t *is = &box->lines[i];

        if ( IsIn( copy, is->text ) ) {
            char *begins = is == of->line && is->text == (char *)copy->text ? of->had : (char *)Home( of, copy, is->text );
            char *at = is->text + is->pos;

            if ( is->endW == 0 ) {
                Remember( number, of, copy, at );
            }
            is->pos = (char *)Home( of, copy, at ) - begins;
            is->text = begins;
        }
    }
    for ( i = 0; i < 20; i++ ) {
        if ( IsIn( copy, textReturns[i] ) ) {
            Remember( number, of, copy, textReturns[i] );
            textReturns[i] = (char *)boxes[number].at;
        }
    }
}

void Words_TypeText( void )
{
    swap_t  swaps[BOXES];
    s32     count = textBoxCount < BOXES ? textBoxCount : BOXES, i;

    if ( !( runFlags & RUNF_TEXTBOX ) ) {
        return;
    }
    for ( i = 0; i < count; i++ ) {
        PutIn( i, &swaps[i] );
    }
    __real_Menu_TypeText();
    for ( i = 0; i < count; i++ ) {
        if ( swaps[i].line != NULL ) {
            TakeOut( i, &swaps[i] );
        }
    }
}

/* ===== Lines drawn at once ===== */

// The changed text, or NULL.
static u8 *Changed( const u8 *str )
{
    if ( (u32)str < 0x10000 || IsPlayers( str ) || IsOurs( str ) ) {
        return NULL;
    }
    return Words_Change( str, 0, 1, NULL, str == (u8 *)btlMessageText ? party : NULL, &line ) ? line.text : NULL;
}

const char *Words_Shown( const char *text )
{
    u8 *changed = Changed( (const u8 *)text );

    return changed ? (char *)changed : text;
}

// Code 1 of a text puts a string in, such as a monster's name in a message of a battle. For the time of a call those are changed ones as well.
static void PutArguments( const u8 *str, char *had[ARGUMENTS] )
{
    s32 i;

    for ( i = 0; i < ARGUMENTS; i++ ) {
        had[i] = NULL;
    }
    if ( (u32)str < 0x10000 ) {
        return;
    }
    for ( ; *str && *str < 0xFD; str++ ) {
        s32 n = str[1] - '0';

        if ( *str != 1 || n < 0 || n >= ARGUMENTS || had[n] != NULL || !Changed( (u8 *)scriptBlock.vars[n].str ) || line.length >= sizeof( arguments[0] ) ) {
            continue;
        }
        memcpy( arguments[n], line.text, line.length + 1 );
        had[n] = scriptBlock.vars[n].str;
        scriptBlock.vars[n].str = arguments[n];
    }
}

static void TakeArguments( char *const had[ARGUMENTS] )
{
    s32 i;

    for ( i = 0; i < ARGUMENTS; i++ ) {
        if ( had[i] != NULL ) {
            scriptBlock.vars[i].str = had[i];
        }
    }
}

s32 Words_DrawText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    char    *had[ARGUMENTS];
    s32     before = vramQueueCount, width;
    u8      *changed;

    PutArguments( str, had );
    changed = Changed( str );
    width = __real_Menu_DrawText( changed ? changed : str, x, y, max, stop, flags );
    if ( changed && vramQueueCount > before ) {
        vramQueueData[before] = str;            // it is changed again when the queue is run
    }
    TakeArguments( had );
    return width;
}

s32 Words_LoadText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    char    *had[ARGUMENTS];
    s32     width;
    u8      *changed;

    PutArguments( str, had );
    changed = Changed( str );
    width = __real_Menu_LoadText( changed ? changed : str, x, y, max, stop, flags );
    TakeArguments( had );
    return width;
}

// The two answers to a question.
s32 Words_DrawTextLines( s32 flags )
{
    static u8   lines[2][200];
    STATE_OUT( "used within one call", lines );
    u8          *had[2], *changed;
    char        *hadThere[2][ARGUMENTS];
    s32         width, i;

    for ( i = 0; i < 2; i++ ) {
        had[i] = scriptBlock.vars[10 + i].text;
        PutArguments( had[i], hadThere[i] );
        changed = Changed( had[i] );
        if ( changed && line.length < sizeof( lines[0] ) ) {
            memcpy( lines[i], changed, line.length + 1 );
            scriptBlock.vars[10 + i].text = lines[i];
        }
    }
    width = __real_Menu_DrawTextLines( flags );
    for ( i = 0; i < 2; i++ ) {
        scriptBlock.vars[10 + i].text = had[i];
        TakeArguments( hadThere[1 - i] );      // the last one that has changed them comes first
    }
    return width;
}

/* ===== Menu_Printf ===== */

// The arguments that are names of the player's. How many.
static s32 NamesIn( const char *fmt, va_list args, const char **to )
{
    s32 count = 0;

    for ( ; *fmt; fmt++ ) {
        if ( *fmt != '%' ) {
            continue;
        }
        for ( fmt++; ( *fmt >= '0' && *fmt <= '9' ) || *fmt == 'l'; fmt++ ) {
        }
        if ( *fmt == 's' ) {
            const char *text = va_arg( args, char * );

            if ( ( IsPlayers( text ) || (u32)text >= FIRST_OF_MENU ) && count < NAME_ARGS ) {
                to[count++] = text;
            }
        } else if ( *fmt == 'd' || *fmt == 'u' || *fmt == 'x' || *fmt == 'X' || *fmt == 'c' ) {
            va_arg( args, s32 );
        } else if ( !*fmt ) {
            break;
        }
    }
    return count;
}

char *Words_VSprintf( char *dst, char *fmt, va_list args )
{
    const char  *names[NAME_ARGS + 1];
    va_list     again;
    char        *done;
    SPRT        *end;

    __builtin_va_copy( again, args );
    done = __real_Sys_VSprintf( dst, fmt, args );
    if ( Words_Change( (u8 *)dst, 0, 1, NULL, NULL, &line ) ) {
        names[NamesIn( fmt, again, names )] = NULL;
        end = nextTextSprt < textSprtPool[1] ? textSprtPool[1] : textSprtPool[2];
        if ( Words_Change( (u8 *)dst, 0, 1, NULL, names, &line ) && line.length < PRINT_ROOM && nextTextSprt + line.length + SPRITES_LEFT < end ) {
            memcpy( dst, line.text, line.length + 1 );
        }
    }
    va_end( again );
    return done;
}
