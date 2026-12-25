// between.h -- the picture between two of the game's own (between.c)
#ifndef PORT_BETWEEN_H
#define PORT_BETWEEN_H

// A thing of the scene: a fighter, a sprite, the ground. Its name is the address of its rotation.
typedef struct {
    const void      *turn;
    int             kind, number;               // thing_t (port/game/scene.h)
    int             picture, seenBefore;        // the last one it was seen in, and the one before that
    int             place[3];                   // in the world
    int             went;                       // how far from picture to picture
    int             jumps;                      // it did not move there but was put there: it has no middle
    int             turnsOver;                  // its shape has no middle, its place has
    short           rot[3][3], rotBefore[3][3]; // the matrix of its first vector
    int             trans[3], transBefore[3];
} scene_t;

// A corner of the scene: one vector of one thing, and where it stood before the eye in this picture and in the one before.
typedef struct {
    scene_t         *thing;
    const void      *vector;                    // which one: the pair is its name from picture to picture
    int             picture, seenBefore;
    int             now[3], before[3];          // seen from the eye, not yet projected
    short           place[2];                   // and projected, as the console has it
} vertex_t;

extern int  betweenOn;                          // the corners are noted

// The notes. They are taken in the middle of the game's work, where some of its variables hold what earlier calls left on the stack
// (Port_Apart). So these run on a stack of their own and leave the game's exactly as it is without them.
#ifdef __wasm__                 // the 64-bit program (port/wasm.mk): there no variable ever holds what an earlier call left
#define Between_Thing( turn )           ( betweenOn ? Between_NoteThing( turn ) : (void)0 )
#define Between_Corner( i )             Between_NoteCorner( i )
#define Between_Store( word, corner )   ( betweenOn ? Between_NoteStore( word, corner ) : (void)0 )
#define Between_Piece( word, eye )      Between_NotePiece( word, eye )
#else
#define Between_Thing( turn )           ( (void)( betweenOn && Beside( Between_NoteThing, turn, 0 ) ) )
#define Between_Corner( i )             ( (vertex_t *)Beside( Between_NoteCorner, (const void *)( i ), 0 ) )
#define Between_Store( word, corner )   ( (void)( betweenOn && Beside( Between_NoteStore, word, corner ) ) )
#define Between_Piece( word, eye )      Beside( Between_NotePiece, word, eye )
#endif

void Between_NoteThing( const void *turn );     // what is projected from here on belongs to the thing with this rotation
vertex_t *Between_NoteCorner( int i );          // the geometry unit has projected its vector i
void Between_NoteStore( const void *word, vertex_t *corner );   // its place now stands in word, of a primitive for example
void Between_NotePiece( const unsigned long *word, const double eye[3][3] );    // a triangle of the ground that the port has made

#ifndef __wasm__
#define BESIDE_WORDS    4096
extern unsigned besideStack[BESIDE_WORDS], *besideGame;

// It needs no more registers than a call does, for what is saved for more of them would lie on the game's stack too.
static inline void *Beside( void *function, const void *a, const void *b )
{
    __asm__ volatile( "movl %%esp, %3\n\tmovl %4, %%esp\n\tpushl %2\n\tpushl %1\n\tcall *%0\n\tmovl %3, %%esp"
                      : "+a"( function ), "+d"( a ), "+c"( b ), "=m"( besideGame )
                      : "i"( &besideStack[BESIDE_WORDS - 2] )       // with the two on it at a multiple of 16, as the compiler expects
                      : "memory", "cc", "st", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)" );
    return function;
}
#endif

void Between_NextList( const unsigned long *list );         // a list is about to be drawn
void Between_Forget( void );                    // another game is taken up
int  Between_IsKnown( void );                   // there is a picture before it, and the camera was not put elsewhere since
void Between_ListDrawn( void );

// The corners of a primitive of this list in the middle between its place in this picture and its place in the one before.
#define PLACES          4
typedef struct {
    int             at;                         // the word that holds the corner
    unsigned long   word;                       // what it is in the middle
    unsigned short  x, y;                       // and the fractions of the dots
} middle_t;

int  Between_Middle( const unsigned long *word, middle_t *to );     // how many; 0: it has none, and stays where it is
int  Between_Corners( const unsigned long *word, middle_t *to );    // those of one that stays, as they are
void Between_Report( void );                    // --log=mid: how many shapes were found again

#endif
