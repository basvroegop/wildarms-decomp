// scene.h -- what the shapes of a battle's picture belong to (scene.c)
#ifndef PORT_SCENE_H
#define PORT_SCENE_H

typedef enum {
    THING_NONE,             // no corner of the geometry unit
    THING_FIELD,            // the ground and what stands on it
    THING_FIGHTER,          // a model of the party, a monster or a Guardian, its shadow too
    THING_SPRITE,           // an animated sprite
    THING_MODEL,            // a model of an effect
    THING_LINES,            // a set of lines
    THING_OTHER,
    THING_KINDS
} thing_t;

#define FIGHTERS        12

int     Scene_IsBattle( void );                 // a battle is drawn
thing_t Scene_KindOf( const void *turn, int *number );      // the thing with this rotation, and which one of its kind
const char *Scene_ShapeName( const void *word );            // of a shape without a thing
int     Scene_IsOnScreen( const void *turn );   // the thing with this rotation is drawn before the camera, wherever that looks
void    Scene_NextPicture( void );              // the game has put its picture together
int     Scene_Follows( const unsigned long *word );         // which fighter a number or a mark goes along with, or -1
void    Scene_OnScreen( int fighter, short place[2] );      // where the game has that fighter on the screen
// Of point i of the camera (0 the eye, 1 what it looks at): its place, and how far its move goes in a picture.
void    Scene_Camera( int i, int place[3], int *step );
int     Scene_FighterStep( int fighter );       // how far its move goes in a picture, in the world's units; -1: it is no unit of the battle
void    Scene_Place( const void *turn, int place[3] );  // of the thing with this rotation, in the world

#endif
