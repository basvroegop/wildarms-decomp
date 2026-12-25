// corners.h -- the fractions of the corners of polygons (corners.c)
#ifndef PORT_CORNERS_H
#define PORT_CORNERS_H

void Corner_NextFrame( void );                  // a list is about to be drawn
void Corner_Note( const void *word, int fractionX, int fractionY );     // word has just got a place of the geometry unit
void Corner_Find( const void *word, int *fractionX, int *fractionY );   // leaves them alone when nothing is known
void Corner_Passing( const void *words, unsigned size );                // here lie primitives that are noted and drawn one by one

#endif
