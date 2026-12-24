// wide.h -- a picture that is wider than the console's (wide.c), for libgpu.c and port/game/sides.c
#ifndef PORT_WIDE_H
#define PORT_WIDE_H

// What the next picture shows. The columns are the console's: its own picture has 0 to 319.
typedef enum {
    WIDE_NOT,                   // nothing beside the console's picture: black
    WIDE_BATTLE,                // the lists of the world reach beyond it by themselves
    WIDE_FIELD,                 // what lies beside it is drawn from lists of its own, Wide_AddSide
    WIDE_WIPE                   // the wipe before a battle (Btl_DrawWipe)
} wideScene_t;

// left to right - 1: the columns there is something for; black beyond them. shift: the lists of the world, and with them the sides,
// lie so many columns further left than on the console.
void Wide_SetScene( int scene, int left, int right, int shift );
// The ordering table of what lies on the screen and not in the world: windows, letters, fades.
void Wide_SetScreenList( const void *table, int entries );
// A list drawn by a camera that stood "by" dots to the right, for the columns from left to right - 1. It is copied.
void Wide_AddSide( const unsigned long *list, int by, int left, int right );

// how a list is drawn (libgpu.c)
void Wide_BeginFrame( void );
void Wide_Tag( const unsigned long *tag );
void Wide_Draw( const unsigned long *word, int length );
void Wide_EndFrame( void );

void List_Copy( const unsigned long *tag, void (*take)( const unsigned long *word, int length ) );      // libgpu.c

#endif
