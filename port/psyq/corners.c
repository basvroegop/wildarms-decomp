// corners.c -- what the geometry unit rounds off of a corner's place on the screen, kept for the finer picture
//
// The console puts every corner of a polygon on a whole dot, so a model that turns slowly trembles: its corners jump one
// by one. The geometry unit knows the place to 1/65536 of a dot, and with more dots there is a use for that. The game must
// not notice: it stores the whole dots in its primitive as ever and may read them again. So the fraction is noted here,
// by the address the place was stored at (Gte_StorePlace), and looked up when the primitive at that address is drawn.
//
// It counts only if the same place still stands there and was put there for this picture or the one before. If the game has
// moved the corner afterwards, or copied it from somewhere else, there is no fraction and the corner is where the console
// has it. Models, most sprites that turn and the lines of a battle are stored right into their primitives.
// Where the port itself draws a copy, it takes the fractions along (Corner_Keep, Corner_Give): beside the same thing drawn from
// the original it would lie up to a dot off.
#include "port.h"
#include "corners.h"
#include "../game/idle.h"

#define NOTES           ( RAM_SIZE / 4 )     // one for every word of the console's memory: no two corners may share one,
#define OTHER_NOTES     0x8000              // or a model tears open where one of them is lost. The same for all of strips.c's
#define PASSING_NOTES   64                  // more than a primitive has words

typedef struct {
    const void      *word;
    unsigned        place;                  // what was stored
    unsigned short  x, y;
    int             frame;
} note_t;

static note_t       *notes;             // NOTES of the console's memory, OTHER_NOTES of variables of the program, on its stack for example, and
static const char   *passing;           // PASSING_NOTES for words of which each primitive is drawn as soon as it is noted
static unsigned     passingSize;
static int          frame;
static const char   *given;             // a copy of a primitive, and what was known of the corners it was copied from
static const unsigned *givenFractions;
static unsigned     givenSize;

// They would take the places of others that are still needed.
void Corner_Passing( const void *words, unsigned size )
{
    passing = words;
    passingSize = size;
}

void Corner_NextFrame( void )
{
    frame++;
}

// Another game is taken up (port/sys/state.c): what stands in its memory was not put there by this one.
void Corner_Forget( void )
{
    frame += 3;
}

static note_t *NoteFor( const void *word )
{
    unsigned at = (unsigned)word - RAM_BASE;

    if ( !notes ) {
        notes = Program_Memory( ( NOTES + OTHER_NOTES + PASSING_NOTES ) * sizeof( *notes ) );
    }
    if ( (unsigned)( (const char *)word - passing ) < passingSize ) {
        return &notes[NOTES + OTHER_NOTES + (unsigned)word / 4 % PASSING_NOTES];
    }
    if ( at >= RAM_SIZE ) {
        at = (unsigned)Idle_Home( word ) - RAM_BASE;    // a fighter that moves on in a menu
    }
    return &notes[at < RAM_SIZE ? at / 4 : NOTES + (unsigned)word / 4 % OTHER_NOTES];
}

void Corner_Note( const void *word, int fractionX, int fractionY )
{
    note_t *n = NoteFor( word );

    n->word = word;
    n->place = *(const unsigned *)word;
    n->x = fractionX;
    n->y = fractionY;
    n->frame = frame;
}

void Corner_Find( const void *word, int *fractionX, int *fractionY )
{
    const note_t    *n;
    unsigned        at = (unsigned)( (const char *)word - given );

    if ( at < givenSize ) {
        if ( !coarseCorners ) {
            *fractionX = givenFractions[at / 4] >> 16;
            *fractionY = givenFractions[at / 4] & 0xFFFF;
        }
        return;
    }
    n = NoteFor( word );
    if ( n->word == word && n->place == *(const unsigned *)word && frame - n->frame <= 2 && !coarseCorners ) {
        *fractionX = n->x;
        *fractionY = n->y;
    }
}

void Corner_Keep( const void *word, int words, unsigned *to )
{
    int i;

    for ( i = 0; i < words; i++ ) {
        int x = 0, y = 0;

        Corner_Find( (const unsigned *)word + i, &x, &y );
        to[i] = (unsigned)x << 16 | y;
    }
}

void Corner_Give( const void *copy, int words, const unsigned *kept )
{
    given = copy;
    givenSize = words * 4;
    givenFractions = kept;
}
