// words_test.c -- for words.py: which words are found, what takes their place and where the lines break (port/sys/modwords.c), by a list of examples; and with
// texts and words of any kind, built with the compiler's guards
//
//     words_test ROUNDS [SEED]
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/mods.h"
#include "../sys/modwords.h"

void Log_Always( const char *format, ... ) {}

unsigned Port_Sum( unsigned sum, const void *data, unsigned size )
{
    const unsigned char *at = data;

    while ( size-- ) {
        sum = ( sum ^ *at++ ) * 16777619;
    }
    return sum;
}

static int Eight( int code, int digit )
{
    return 8;
}

static wordsText_t done;

/* ===== Examples ===== */

#define NONE    NULL                            // nothing changes

static const struct {
    const char  *words;                         // "from=to|from=to"
    int         room;                           // with a box of three lines
    const char  *text, *wanted;
} examples[] = {
    // which words, and their letters
    { "Zepet=Gepetto", 0, "Zepet", "Gepetto" },
    { "Zepet=Gepetto", 0, "Old Zepet, Zepet's and (Zepet).", "Old Gepetto, Gepetto's and (Gepetto)." },
    { "Zepet=Gepetto", 0, "Zepetto Zepets aZepet Zepet2", NONE },
    { "Zepet=Gepetto", 0, "ZEPET zepet Zepet", "GEPETTO gepetto Gepetto" },
    { "zepet=gepetto", 0, "ZEPET zepet Zepet", "GEPETTO gepetto Gepetto" },
    { "ARM=weapon", 0, "ARM Arm arm", "weapon Weapon weapon" },
    { "Zepet=old Mr. G", 0, "Zepet and ZEPET", "old Mr. G and OLD MR. G" },
    { "Zepet=zEpet", 0, "Zepet", "zEpet" },
    { "a=b|b=a", 0, "a b", "b a" },                                                 // what is new is not looked through again
    { "Heal=Mole|Heal Berry=Potion", 0, "Heal Berry, Heal", "Potion, Mole" },       // the longer one first
    { "...=!", 0, "Well...", "Well!" },
    { "!=.", 0, "No!No!", "No.No." },
    // codes of the text stay what they are, and are no part of a word
    { "1=2", 0, "\x05" "1 1", "\x05" "1 2" },
    { "Zepet=Gepetto", 0, "\x11" "3Zepet\x11" "1", "\x11" "3Gepetto\x11" "1" },
    { "Zepet=Gepetto", 0, "\x81\x75" "Zepet\x81\x78", "\x81\x75" "Gepetto\x81\x78" },
    { "u=v", 0, "\x81" "u u", "\x81" "u v" },
    // a space of the maker's is a new line of the game's too, and that comes behind the word
    { "old man=father", 32, "@the old\r man said", "@the father\r said" },
    { "old man=father", 32, "@the old\r man, then", "@the father,\r then" },
    { "old man=father", 32, "@the old\r man\r said", "@the father\r said" },
    // lines: 12 letters
    { "cat=elephant", 12, "@a cat sat\r there", "@a elephant\r sat there" },
    { "cat=elephant", 12, "@the cat sat\r on it\r and\r\x10@So", "@the\r elephant\r sat on it\x10\r and\r\x10@So" },
    { "cat=elephant", 12, "@a cat is it\x10\r@Yes", "@a elephant\r is it\x10\r@Yes" },
    { "cat=elephant", 12, "cat is in it\rYes", "elephant is\rin it\rYes" },                  // no mark of who speaks, so nothing joins
    { "cat=hippopotamus1234", 12, "@cat ok", "@hippopotamu\r s1234 ok" },
    { "cat=elephant", 12, "@one\r two\r cat is here", "@one\r two\r elephant is\x10\r here" },
    { "cat=elephant", 12, "@cat said it\x0c" "Bob:\r@cat sat too", "@elephant\r said it\x0c" "Bob:\r@elephant\r sat too" },
    { "cat=elephant", 12, "@\x05" "0 cat", "@\x05" "0\r elephant" },
    { "cat=dog", 12, "@this line was too long before\r cat", "@this line was too long before\r dog" },
};

static void SetWords( const char *list )
{
    char                all[2000], *at, *next;
    static content_t    one;
    content_t           *mods[1] = { &one };
    static modWord_t    words[64];

    snprintf( all, sizeof( all ), "%s", list );
    one.words = words;
    one.wordCount = 0;
    for ( at = strtok_r( all, "|", &next ); at; at = strtok_r( NULL, "|", &next ) ) {
        char *equals = strchr( at, '=' );

        *equals = 0;
        words[one.wordCount++] = ( modWord_t ){ .from = at, .to = equals + 1 };
    }
    Words_SetForce( mods, 1 );
}

static void Show( const char *name, const char *text )
{
    printf( "  %s: ", name );
    for ( ; text && *text; text++ ) {
        printf( *text >= 32 && *text < 127 ? "%c" : "<%02x>", (unsigned char)*text );
    }
    printf( "\n" );
}

static int Examples( void )
{
    int wrong = 0;
    unsigned i;

    for ( i = 0; i < sizeof( examples ) / sizeof( examples[0] ); i++ ) {
        int is;

        SetWords( examples[i].words );
        is = Words_Change( (const unsigned char *)examples[i].text, examples[i].room, 3, Eight, NULL, &done );
        if ( is != ( examples[i].wanted != NULL ) || ( is && strcmp( (char *)done.text, examples[i].wanted ) ) ) {
            printf( "example %u, %s:\n", i + 1, examples[i].words );
            Show( "text  ", examples[i].text );
            Show( "wanted", examples[i].wanted );
            Show( "is    ", is ? (char *)done.text : NULL );
            wrong++;
        }
    }
    return wrong;
}

/* ===== Anything ===== */

static unsigned dice;

static int Random( int below )
{
    dice = dice * 1103515245 + 12345;
    return ( dice >> 12 & 0x7FFFF ) % below;
}

static int Letter( void )
{
    static const char some[] = "aabbc C'A..\r\r  \x10\x0c@";

    return Random( 6 ) ? some[Random( sizeof( some ) - 1 )] : Random( 256 );
}

static void Must( int is, const char *what )
{
    if ( !is ) {
        printf( "%s\n", what );
        exit( 1 );
    }
}

static int Round( void )
{
    int             size = Random( Random( 4 ) ? 200 : 9000 ), room = Random( 3 ) ? 1 + Random( 40 ) : 0, count = 1 + Random( 5 ), changed = 0, i, k;
    unsigned char   *text = malloc( size + 1 );
    modWord_t       words[8];
    content_t       one = { .words = words, .wordCount = count }, *mods[2] = { &one, &one };
    char            *all = malloc( 2 * 8 * ( MOST_WORD + 1 ) );

    for ( i = 0; i < count * 2; i++ ) {
        char    *at = all + i * ( MOST_WORD + 1 );
        int     length = 1 + Random( Random( 5 ) ? 4 : MOST_WORD );

        for ( k = 0; k < length; k++ ) {
            at[k] = Random( 3 ) ? "abc A"[Random( 5 )] : 32 + Random( 95 );
        }
        at[k] = 0;
        *( i & 1 ? &words[i / 2].to : &words[i / 2].from ) = at;
    }
    for ( i = 0; i < size; i++ ) {
        text[i] = Letter();
        text[i] = text[i] || !Random( 20 ) ? text[i] : 'b';
    }
    text[size] = Random( 2 ) ? 0 : 0xFD + Random( 3 );
    Words_SetForce( mods, 1 + Random( 2 ) );
    if ( Words_Change( text, room, 1 + Random( 5 ), Eight, NULL, &done ) ) {
        changed = 1;
        Must( done.length > 0 && done.length < WORDS_TEXT + 4, "a wrong length" );
        Must( done.oldLength <= size && done.back[done.length] == done.oldLength, "its end is not that of the old one" );
        Must( done.text[done.length] == text[done.oldLength], "it ends with something else" );
        for ( i = 0; i < done.length; i++ ) {
            Must( done.back[i] <= done.back[i + 1] && done.back[i] >= 0, "the way back goes down" );
        }
        for ( i = 0; i <= done.oldLength; i++ ) {
            k = Words_Place( &done, i );
            Must( k >= 0 && k <= done.length && done.back[k] >= i && ( !k || done.back[k - 1] < i ), "a wrong place" );
        }
    }
    Must( done.oldLength <= size, "it read on behind the end" );
    Words_Of( size < 1000 && !text[size] ? (char *)text : "abc" );
    free( text );
    free( all );
    return changed;
}

int main( int argc, char **argv )
{
    int rounds = argc > 1 ? atoi( argv[1] ) : 1000, changed = 0, i;

    dice = argc > 2 ? atoi( argv[2] ) : 1;
    if ( Examples() ) {
        return 1;
    }
    for ( i = 0; i < rounds; i++ ) {
        changed += Round();
    }
    printf( "%d examples, and %d texts of any kind, %d of them changed\n", (int)( sizeof( examples ) / sizeof( examples[0] ) ), rounds, changed );
    return 0;
}
