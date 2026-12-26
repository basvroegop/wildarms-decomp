// modwords.c -- other words in the game's texts: a line "text" in a mod.txt, as text "Zepet" = "Gepetto" (port/MODDING.md)
//
// Nothing of the disc and nothing in the game's memory becomes another one. Whenever the game is about to draw a text, port/game/words.c gives it a changed copy
// for that moment. So a word can be longer than the old one although the scripts have no room for it, nothing of it gets into a save or a save state, and a
// choice on the page of the mod counts from the next text on.
//
// Which words. A word is found as a whole, not within another one, in large or small letters. What takes its place is as the maker wrote it, where the
// game writes the old one as the maker does; else it follows the game: THIS for all large letters, This for a large first one, this for a small one.
// Behind the word may stand what is no letter, so "Zepet's" becomes "Gepetto's". Where a mod's line has a space the game may have a new line. The last mod in the
// list comes first, and of one mod the longest word. What has been put in is not looked through again.
//
// Where a line gets too long for the box it is broken at a space, and what is left goes into the next line as far as that is the same sentence going on. If
// the page gets more lines than the box shows, the game waits for the button before the first one would go away unread.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "mods.h"
#include "modwords.h"
#include "../include/state.h"

#define CODE_CLEAR          12                  // of a text (reports/mapdata.md, 6)
#define CODE_LINE           13
#define CODE_WAIT           16

typedef struct {
    char    *from, *to;
    int     length;                             // of "from"
    int     mod;
    int     next;                               // another one that begins with the same two letters, or -1
} word_t;

int             wordsOn;
unsigned        wordsSum;
static word_t   *words;
static int      first[65536], single[256];      // by the first two letters, small ones, and those of one letter or with a space in front, for which there may be several
STATE_OUT( "the mods' that are on", wordsOn, wordsSum, words, first, single );

static int Key( const unsigned char *at )
{
    return tolower( *at ) << 8 | ( at[1] == CODE_LINE ? ' ' : tolower( at[1] ) );
}

static int *ListOf( const char *word )
{
    return word[1] && *word != ' ' ? &first[Key( (const unsigned char *)word )] : &single[tolower( (unsigned char)*word )];
}

/* ===== What is in force ===== */

// The longer one of a mod comes first, and the last mod before the others.
static int Before( const word_t *a, const word_t *b )
{
    return a->mod != b->mod ? a->mod > b->mod : a->length > b->length;
}

void Words_SetForce( content_t *const *mods, int modCount )
{
    int count = 0, i, k, *at;

    for ( i = 0; i < wordsOn; i++ ) {
        free( words[i].from );
        free( words[i].to );
    }
    wordsOn = wordsSum = 0;
    memset( first, -1, sizeof( first ) );
    memset( single, -1, sizeof( single ) );
    for ( i = 0; i < modCount; i++ ) {
        count += mods[i]->wordCount;
    }
    free( words );
    words = count ? calloc( count, sizeof( *words ) ) : NULL;
    for ( i = 0; words && i < modCount; i++ ) {
        for ( k = 0; k < mods[i]->wordCount; k++ ) {
            word_t *new = &words[wordsOn];

            new->from = strdup( mods[i]->words[k].from );
            new->to = strdup( mods[i]->words[k].to );
            if ( !new->from || !new->to ) {
                free( new->from );
                free( new->to );
                break;
            }
            new->length = strlen( new->from );
            new->mod = i;
            for ( at = ListOf( new->from ); *at >= 0 && !Before( new, &words[*at] ); at = &words[*at].next ) {
            }
            new->next = *at;
            *at = wordsOn++;
            wordsSum = Port_Sum( Port_Sum( wordsSum, new->from, new->length + 1 ), new->to, strlen( new->to ) + 1 );
        }
    }
    if ( wordsOn ) {
        Log_Always( "mods: %d word%s of the game's texts are others", wordsOn, wordsOn == 1 ? "" : "s" );
    }
}

int Words_IsLetters( const char *text )
{
    for ( ; *text >= ' ' && *text < 127; text++ ) {
    }
    return !*text;
}

/* ===== Finding ===== */

static int IsEnd( int c )
{
    return c == 0 || c >= 0xFD;
}

static int IsPair( int c )                      // the first byte of a Japanese letter
{
    return ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD );
}

// What of the text belongs together: a letter, or a code with what it is about.
static int StepOf( const unsigned char *at )
{
    static const char   about[32] = { [1] = 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, [17] = 1, 3, [21] = 2, 2, [26] = 1 };
    int                 more = *at < 32 ? about[*at] : IsPair( *at ), i;

    for ( i = 1; i <= more && !IsEnd( at[i] ); i++ ) {
    }
    return i;
}

// How many bytes of the text the word takes, or 0.
static int LengthThere( const word_t *of, const unsigned char *at, int *hasLine )
{
    const unsigned char *is = at;
    const char          *wanted;

    *hasLine = 0;
    for ( wanted = of->from; *wanted; wanted++ ) {
        if ( *wanted == ' ' ) {
            if ( *is != ' ' && *is != CODE_LINE ) {
                return 0;
            }
            while ( *is == ' ' || *is == CODE_LINE ) {
                *hasLine |= *is++ == CODE_LINE;
            }
        } else if ( tolower( *is++ ) != tolower( (unsigned char)*wanted ) ) {
            return 0;
        }
    }
    return isalnum( (unsigned char)wanted[-1] ) && *is < 128 && isalnum( *is ) ? 0 : is - at;
}

static int IsKept( const char *const *keep, const unsigned char *at, int length )
{
    for ( ; keep && *keep; keep++ ) {
        if ( (int)strlen( *keep ) == length && !memcmp( *keep, at, length ) ) {
            return 1;
        }
    }
    return 0;
}

// The new word as the maker wrote it, where the old one is written as the maker has it too. Else in letters as large as the old one's. to: as long as of->to
static void Follow( const word_t *of, const unsigned char *at, int length, char *to )
{
    const char  *wanted = of->from;
    int         large = 0, small = 0, isOther = 0, i;

    strcpy( to, of->to );
    for ( i = 0; i < length; i++ ) {
        large += at[i] >= 'A' && at[i] <= 'Z';
        small += at[i] >= 'a' && at[i] <= 'z';
        if ( at[i] > ' ' ) {
            wanted += strspn( wanted, " " );
            isOther |= at[i] != (unsigned char)*wanted++;
        }
    }
    if ( isOther && large > 1 && !small ) {
        for ( i = 0; to[i]; i++ ) {
            to[i] = toupper( (unsigned char)to[i] );
        }
    } else if ( isOther && isalpha( *at ) ) {
        *to = isupper( *at ) ? toupper( (unsigned char)*to ) : tolower( (unsigned char)*to );
    }
}

// The first of a list that stands here, or -1.
static int FirstThere( int which, const unsigned char *at, int afterLetter, const char *const *keep, int *length, int *hasLine )
{
    for ( ; which >= 0; which = words[which].next ) {
        if ( afterLetter && isalnum( (unsigned char)*words[which].from ) ) {
            continue;
        }
        *length = LengthThere( &words[which], at, hasLine );
        if ( *length && !IsKept( keep, at, *length ) ) {
            return which;
        }
    }
    return -1;
}

void Words_Count( const unsigned char *bytes, int size, int *counts )
{
    int at, k, length, hasLine;

    memset( counts, 0, wordsOn * sizeof( *counts ) );
    for ( at = 0; wordsOn && at < size; at++ ) {
        int afterLetter = at && bytes[at - 1] < 128 && isalnum( bytes[at - 1] );

        for ( k = 0; k < 2; k++ ) {
            int which = k ? single[tolower( bytes[at] )] : first[Key( bytes + at )];

            while ( ( which = FirstThere( which, bytes + at, afterLetter, NULL, &length, &hasLine ) ) >= 0 ) {
                counts[which]++;
                which = words[which].next;
            }
        }
    }
}

int Words_CountOf( const char *word, const int *counts )
{
    int which = wordsOn ? *ListOf( word ) : -1;

    while ( which >= 0 && strcasecmp( words[which].from, word ) ) {
        which = words[which].next;
    }
    return which < 0 ? 0 : counts[which];
}

/* ===== The new text ===== */

typedef struct {
    unsigned char   c[WORDS_TEXT + 4];
    short           back[WORDS_TEXT + 4];
    unsigned char   isNew[WORDS_TEXT + 4];
    int             length, isFull;
} draft_t;

static void Put( draft_t *to, int c, int back, int isNew )
{
    if ( to->length >= WORDS_TEXT ) {
        to->isFull = 1;
        return;
    }
    to->c[to->length] = c;
    to->back[to->length] = back;
    to->isNew[to->length++] = isNew;
}

// With the words put in, the lines as they were. How many words that was.
static int PutWords( const unsigned char *text, const char *const *keep, draft_t *to, int *oldLength )
{
    int at = 0, afterLetter = 0, wantsLine = 0, found = 0, step, i, k, hasLine = 0;

    to->length = to->isFull = 0;
    while ( !IsEnd( text[at] ) && at < 0x7000 ) {
        int length = 0, oneLength, oneLine;
        int which = FirstThere( first[Key( text + at )], text + at, afterLetter, keep, &length, &hasLine );
        int one = FirstThere( single[tolower( text[at] )], text + at, afterLetter, keep, &oneLength, &oneLine );

        if ( one >= 0 && ( which < 0 || Before( &words[one], &words[which] ) ) ) {
            which = one;
            length = oneLength;
            hasLine = oneLine;
        }
        if ( which >= 0 ) {
            char new[MOST_WORD + 1];

            Follow( &words[which], text + at, length, new );
            for ( i = 0; new[i]; i++ ) {
                Put( to, (unsigned char)new[i], at + ( i < length ? i : length - 1 ), 1 );
            }
            found++;
            at += length;
            afterLetter = isalnum( text[at - 1] ) != 0;
            wantsLine |= hasLine;               // the next space becomes the new line that was in the word
            continue;
        }
        step = StepOf( text + at );
        if ( text[at] < 32 ) {
            wantsLine = 0;
        }
        if ( wantsLine && text[at] == ' ' ) {
            Put( to, CODE_LINE, at, 1 );
            wantsLine = 0;
        }
        for ( k = 0; k < step; k++ ) {
            Put( to, text[at + k], at + k, 0 );
        }
        afterLetter = step == 1 && text[at] < 128 && isalnum( text[at] );
        at += step;
    }
    *oldLength = at;
    Put( to, text[at], at, 0 );                 // its end
    return found;
}

int Words_Place( const wordsText_t *in, int old )
{
    int from = 0, to = in->length;

    while ( from < to ) {
        int middle = ( from + to ) / 2;

        if ( in->back[middle] >= old ) {
            to = middle;
        } else {
            from = middle + 1;
        }
    }
    return from;
}

/* ===== Lines ===== */

typedef struct {
    const draft_t   *in;
    int             at;                         // the next that nobody has taken
    draft_t         *out;
    draft_t         line;                       // the one being filled
    int             room, lines;
    wordsInserted_t inserted;
    int             shown;                      // lines since the game last waited for the button
    int             more;                       // of them: ours
    int             moreInAll, broken;
} breaking_t;

static int LettersOf( const breaking_t *b, const unsigned char *at )
{
    if ( *at >= 32 ) {
        return 1;
    }
    return ( *at >= 1 && *at <= 7 ) || *at == 10 ? b->inserted( *at, at[1] - '0' ) : 0;
}

static int Width( const breaking_t *b )
{
    int width = 0, i;

    for ( i = 0; i < b->line.length; i += StepOf( b->line.c + i ) ) {
        width += LettersOf( b, b->line.c + i );
    }
    return width;
}

// Whether the lines after the first begin with a space, as they do under the mark of who speaks.
static int IsIndented( const breaking_t *b )
{
    int i;

    for ( i = 0; i < b->line.length && b->line.c[i] < 32; i += StepOf( b->line.c + i ) ) {
    }
    return i < b->line.length && ( b->line.c[i] == '@' || b->line.c[i] == ' ' );
}

// The next line of the draft goes behind what is in the line already. What ended it.
static int TakeLine( breaking_t *b, int *isChanged )
{
    const draft_t   *in = b->in;
    int             step, i;

    while ( b->at < in->length - 1 && in->c[b->at] != CODE_LINE && in->c[b->at] != CODE_CLEAR ) {
        step = StepOf( in->c + b->at );
        for ( i = 0; i < step; i++, b->at++ ) {
            Put( &b->line, in->c[b->at], in->back[b->at], 0 );
            *isChanged |= in->isNew[b->at];
        }
    }
    b->line.c[b->line.length] = 0;
    return b->at < in->length - 1 ? in->c[b->at] : 0;
}

static void PutLine( breaking_t *b, int from, int to )
{
    int i;

    for ( i = from; i < to; i++ ) {
        if ( b->line.c[i] == CODE_WAIT ) {
            b->shown = b->more = 0;
        }
        Put( b->out, b->line.c[i], b->line.back[i], 0 );
    }
}

static void NewLine( breaking_t *b, int back, int isOurs )
{
    b->more += isOurs;
    b->moreInAll += isOurs;
    if ( ++b->shown > b->lines && b->more > 0 ) {
        Put( b->out, CODE_WAIT, back, 0 );
        b->shown = 1;
        b->more = 0;
    }
    Put( b->out, CODE_LINE, back, 0 );
}

// Takes from the line what fits. 0: that is all of it.
static int BreakLine( breaking_t *b, int indented )
{
    draft_t *line = &b->line;
    int     width = 0, space = -1, i, end, rest;

    for ( i = 0; i < line->length; i += StepOf( line->c + i ) ) {
        int letters = LettersOf( b, line->c + i );

        if ( line->c[i] == ' ' && width > 1 && width <= b->room ) {
            space = i;
        }
        if ( letters && width + letters > b->room && width > indented ) {
            break;
        }
        width += letters;
    }
    if ( i >= line->length ) {
        return 0;
    }
    for ( end = 0; end < space && ( line->c[end] < 32 || line->c[end] == ' ' || line->c[end] == '@' ); end++ ) {
    }
    space = end == space ? -1 : space;          // nothing but the beginning is before it
    b->broken += space < 0;
    end = space < 0 ? i : space;
    rest = space < 0 ? i : space + 1;
    PutLine( b, 0, end );
    NewLine( b, line->back[end], 1 );
    // the rest is the line now
    i = indented ? 1 : 0;
    memmove( line->c + i, line->c + rest, line->length - rest );
    memmove( line->back + i, line->back + rest, ( line->length - rest ) * sizeof( line->back[0] ) );
    if ( indented ) {
        line->c[0] = ' ';
        line->back[0] = b->out->back[b->out->length - 1];
    }
    line->length += i - rest;
    line->c[line->length] = 0;
    return line->length > indented;
}

// Whether the line that comes is the same sentence going on.
static int GoesOn( const breaking_t *b )
{
    const unsigned char *next = b->in->c + b->at + 1;
    int                 last = b->line.length ? b->line.c[b->line.length - 1] : 0;

    return last >= 32 && next[0] == ' ' && next[1] > ' ' && next[1] < 127;
}

static void BreakAnew( breaking_t *b )
{
    int isChanged = 0, ended, indented, hasRest;

    for ( ;; ) {
        ended = TakeLine( b, &isChanged );
        indented = IsIndented( b );
        hasRest = 0;
        while ( isChanged && Width( b ) > b->room && BreakLine( b, indented ) ) {
            hasRest = 1;
        }
        if ( hasRest && ended == CODE_LINE && indented && GoesOn( b ) ) {
            b->at++;                            // its new line goes, and the space of the next one stays between the two
            b->more--;
            b->moreInAll--;
            continue;
        }
        PutLine( b, 0, b->line.length );
        b->line.length = isChanged = 0;
        if ( !ended ) {
            break;
        }
        if ( ended == CODE_LINE ) {
            NewLine( b, b->in->back[b->at], 0 );
        } else {
            Put( b->out, ended, b->in->back[b->at], 0 );
            b->shown = 1;
            b->more = 0;
        }
        b->at++;
    }
    Put( b->out, b->in->c[b->in->length - 1], b->in->back[b->in->length - 1], 0 );
}

int Words_Change( const unsigned char *text, int room, int lines, wordsInserted_t inserted, const char *const *keep, wordsText_t *to )
{
    static draft_t      draft, broken;
    static breaking_t   b;
    STATE_OUT( "used at once", draft, broken, b );
    const draft_t       *last = &draft;

    to->moreLines = to->broken = 0;
    to->found = PutWords( text, keep, &draft, &to->oldLength );
    if ( !to->found || draft.isFull ) {
        return 0;
    }
    if ( room > 0 ) {
        broken.length = broken.isFull = b.line.length = b.line.isFull = b.at = b.more = b.moreInAll = b.broken = 0;
        b.in = &draft;
        b.out = &broken;
        b.room = room;
        b.lines = lines;
        b.inserted = inserted;
        b.shown = 1;
        BreakAnew( &b );
        if ( broken.isFull || b.line.isFull ) {
            return 0;
        }
        last = &broken;
        to->moreLines = b.moreInAll;
        to->broken = b.broken;
    }
    to->length = last->length - 1;
    memcpy( to->text, last->c, last->length );
    memcpy( to->back, last->back, last->length * sizeof( to->back[0] ) );
    memset( to->text + last->length, 0, sizeof( to->text ) - last->length > 4 ? 4 : sizeof( to->text ) - last->length );
    return 1;
}

const char *Words_Of( const char *text )
{
    static wordsText_t  changed;
    static char         some[8][200];
    static int          next;
    STATE_OUT( "of the picture that is being drawn", changed, some, next );

    if ( !wordsOn || !text || !Words_Change( (const unsigned char *)text, 0, 1, NULL, NULL, &changed ) ) {
        return text;
    }
    next = ( next + 1 ) % 8;
    snprintf( some[next], sizeof( some[0] ), "%.199s", (const char *)changed.text );
    return some[next];
}
