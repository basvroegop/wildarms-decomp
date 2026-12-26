// wide.h -- a picture that shows more than the console's (wide.c), for libgpu.c and port/game's sides.c and strips.c
#ifndef PORT_WIDE_H
#define PORT_WIDE_H

// What the next picture shows. The columns are the console's: its own picture has 0 to 319.
typedef enum {
    WIDE_NOT,                   // nothing beside the console's picture: black
    WIDE_BATTLE,                // the lists of the world reach beyond it by themselves
    WIDE_FIELD,                 // what lies beside it is drawn from lists of its own, Wide_AddSide
    WIDE_WIPE                   // the wipe before a battle (Btl_DrawWipe)
} wideScene_t;

// left to right - 1: the columns there is something for; black beyond them. shift and rise: the lists of the world, and with them
// the sides, lie so many columns further left and rows further up than on the console.
void Wide_SetScene( int scene, int left, int right, int shift, int rise );
// After Wide_SetScene, on the field: no more than the columns from left to right - 1 of it are seen. The rest is black.
void Wide_SetWindow( int left, int right );
// The ordering table of what lies on the screen and not in the world: windows, letters, fades.
void Wide_SetScreenList( const void *table, int entries );
// A list drawn by a camera that stood "by" dots to the right, for the columns from left to right - 1. It is copied.
void Wide_AddSide( const unsigned long *list, int by, int left, int right );
int  Wide_KindOf( const unsigned long *word );      // what wide.c has to know of a primitive in the game's memory, for the next two
// for zoomed.c
void Wide_OnScreen( const unsigned long *word, int length, int kind, int by, int down, int x0, int x1 );
void Wide_OnGround( const unsigned long *word, int length, double by, double left, double top );
const unsigned long *Wide_Lengthen( const unsigned long *word, int length, int kind );

// how a list is drawn (libgpu.c)
void Wide_BeginFrame( void );
void Wide_Tag( const unsigned long *tag );
void Wide_Draw( const unsigned long *word, int length );
void Wide_EndFrame( void );

// port/game/strips.c: the rows of tiles above and below the field that the port has put into the game's list
int  Strips_Has( const unsigned long *word );
void Strips_TakeOut( void );
void Strips_Forget( void );

// port/game/zoom.c: the next picture of the field begins anew
void Zoom_Reset( int isBattle );

// port/game/backdrops.c: whether this is a piece of a sky that lies on the screen, or the black cover from the left of map 77
int  Backdrops_Stays( const unsigned long *word );
int  Backdrops_Covers( const unsigned long *word );

// port/game/windows.c: the game's windows at the sides of a wider picture
void Windows_Entry( const unsigned long *entry );
void Windows_Packet( const unsigned long *packet );
int  Windows_Shift( const unsigned long *word, int left, int right, int *isFree );
int  Windows_Lift( const unsigned long *word );
void Windows_EndFrame( void );

void List_Copy( const unsigned long *tag, void (*take)( const unsigned long *word, int length ) );      // libgpu.c
void List_DrawInto( unsigned short (*memory)[1024], int (*wanted)( const unsigned long *word ) );       // for port/sys/lowerbattle.c
void List_Origin( int *x, int *y );            // where in video memory the picture is that the list was drawn into
void List_CopyPacket( const unsigned long *tag, void (*take)( const unsigned long *word, int length ) );

#endif
