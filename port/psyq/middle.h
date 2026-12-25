// middle.h -- the picture between two of a battle's (middle.c)
#ifndef PORT_MIDDLE_H
#define PORT_MIDDLE_H

extern int  middleTakes;                        // what goes into the game's picture is taken down
extern int  middleLate;                         // the picture that the game shows now comes a vertical blank after its time

void Middle_Background( int isCleared, int x, int y, int w, int h, unsigned short colour );    // the game begins a picture there
void Middle_BeginList( void );
void Middle_Take( const unsigned long *word, int length );  // a primitive that is being drawn, with the state in draw
void Middle_EndList( unsigned microseconds );   // so long did the drawing take
void Middle_Draw( void );                       // the game's work is done: draws it, when there is time
int  Middle_Show( void );                       // a vertical blank that brings no picture of the game's: this one then
void Middle_NextFrame( int blanks );            // the game goes on after so many vertical blanks: sets middleLate
int  Middle_ShowLate( int y );                  // the game shows its picture at that row: the one before it, if there is one
void Middle_ShowTook( unsigned microseconds );
unsigned Middle_Took( void );                   // microseconds, in this frame

// A texture that is a part of the game's own picture, for DRAW_MIDDLE: rows y0 to y1 of video memory.
void Middle_TakePicture( int y0, int y1, int *pageX, int *pageY );

void Middle_LogTimes( void );

// port/sys/middletest.c. The three pictures begin in these rows of vram, the one in the middle in column STAGE_X.
typedef struct {
    int     before, middle, after;
    int     x;                                  // the console's column 0 in the two others
} middleRows_t;

int  MiddleTest_Wants( void );                  // the tests want all of them, whether there is time or not
void MiddleTest_Look( const middleRows_t *rows );
int  MiddleTest_ParseShots( const char *text ); // --shot-middle=FRAME[-FRAME]:FILE
void MiddleTest_Report( void );

#endif
