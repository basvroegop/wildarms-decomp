// modwords.h -- other words in the game's texts: putting them in, and breaking the lines anew (modwords.c). port/game/words.c does so where the game draws
#ifndef SYS_MODWORDS_H
#define SYS_MODWORDS_H

#define WORDS_TEXT          6000                // bytes that a changed text may have; a longer one stays as it is
#define WORDS_ROOM          32                  // letters that a line of the text box can hold

typedef struct {
    unsigned char   text[WORDS_TEXT + 4];
    short           back[WORDS_TEXT + 4];       // for each byte: which one of the old text the game would be at. It never goes down
    int             length;                     // of what is new, without its end
    int             oldLength;                  // also when nothing changes
    int             found;                      // words that were put in
    int             moreLines;                  // than the old one had
    int             broken;                     // words that had to be broken, as they are longer than a line
} wordsText_t;

extern int  wordsOn;                            // how many words are others now: 0, and nothing of this runs
extern unsigned wordsSum;                       // another number for other words

// text: as the game's scripts have it, up to its end. room: letters in a line, 0 for a text of one line. lines: that the box shows at once. inserted: how many
// letters a code of the text puts in. keep: a list that NULL ends, of names that stay as they are, or NULL. 0: there is nothing to change.
typedef int ( *wordsInserted_t )( int code, int digit );
int Words_Change( const unsigned char *text, int room, int lines, wordsInserted_t inserted, const char *const *keep, wordsText_t *to );
int Words_Place( const wordsText_t *in, int old );      // where a place of the old text is in the new one

const char *Words_Of( const char *text );       // for what the port draws itself: the text, or a changed one that stays for the next few calls

void Words_Count( const unsigned char *bytes, int size, int *counts );         // how often each word in force is in there. There has to be a 0 behind them
int Words_CountOf( const char *word, const int *counts );                       // of that, one word's
int Words_IsLetters( const char *text );        // whether the game has a picture of every letter in it

#endif
