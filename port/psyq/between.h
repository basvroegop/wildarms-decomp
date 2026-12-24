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

void Between_Thing( const void *turn );         // what is projected from here on belongs to the thing with this rotation
vertex_t *Between_Corner( int i );              // the geometry unit has projected its vector i
void Between_Store( const void *word, vertex_t *corner );   // its place now stands in word, of a primitive for example
void Between_NextList( const unsigned long *list );         // a list is about to be drawn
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
void Between_Piece( const unsigned long *word, const double eye[3][3] );    // a triangle of the ground that the port has made
void Between_Report( void );                    // --log=mid: how many shapes were found again

#endif
