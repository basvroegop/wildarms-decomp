// draw.h -- the picture in Setup's window: letters, boxes and lines, drawn by ourselves into plain memory, so that they are the same on every system
//
// All places and sizes are in units of a window that is 960 wide and 600 high at least; Draw_Begin says how many dots a unit has. Colours are 0xRRGGBB.
#ifndef SETUP_DRAW_H
#define SETUP_DRAW_H

int     Draw_Load( const char *folder );                                    // font.ttf and letters.xz there; 0: they cannot be read
void    Draw_Begin( unsigned *pixels, int width, int height, float dots );
void    Draw_Clip( float x, float y, float w, float h );                    // only within that; w 0: everywhere

void    Draw_Box( float x, float y, float w, float h, float round, int colour );
void    Draw_Frame( float x, float y, float w, float h, float round, float thick, int colour );        // drawn inwards
void    Draw_Line( float x1, float y1, float x2, float y2, float thick, int colour );
void    Draw_Ring( float x, float y, float radius, float thick, int colour );                          // thick 0: a disc
void    Draw_Shade( int colour, int percent );                              // over all there is

// y is the top of a line of size * LINE_HIGH
#define LINE_HIGH   1.4f
float   Draw_Text( float x, float y, float size, int colour, const char *text );                       // gives where it ends
float   Draw_Width( float size, const char *text );
void    Draw_Path( float x, float y, float w, float size, int colour, const char *path );              // what does not fit is left out in the middle
float   Draw_Lines( float x, float y, float w, float size, int colour, const char *text );             // as many lines as it takes; gives its height. colour -1: only that

#endif
