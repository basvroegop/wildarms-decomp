// corners.h -- the fractions of the corners of polygons (corners.c)
#ifndef PORT_CORNERS_H
#define PORT_CORNERS_H

void Corner_NextFrame( void );                  // a list is about to be drawn
void Corner_Note( const void *word, int fractionX, int fractionY );     // word has just got a place of the geometry unit
void Corner_Find( const void *word, int *fractionX, int *fractionY );   // leaves them alone when nothing is known
void Corner_Passing( const void *words, unsigned size );                // here lie primitives that are noted and drawn one by one

// A primitive that is drawn from a copy (wide.c): what is known of its corners goes with it. One value for each of its words, x << 16 | y
void Corner_Keep( const void *word, int words, unsigned *to );
void Corner_Give( const void *copy, int words, const unsigned *kept );  // until the next one; kept has to stay where it is

#endif
