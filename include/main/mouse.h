// mouse.h -- the PsyQ mouse library (MOUSE.OBJ), which no SDK header of ours declares

#ifndef MAIN_MOUSE_H
#define MAIN_MOUSE_H

#include "common.h"

// RULE-EXCEPTION: R6, MOUSE.OBJ is linked from the PsyQ 3.0 set (AGENTS.md, section 2), and the
// 4.4 headers have no mouse header; these declarations are what its code reads and writes.
// The parameter and member names are invented from that code (R7)

// what MouseRead fills: three words, the position (the SetMouse position over the SenseMouse
// sensitivity) and the buttons (0x4 and 0x8, from the inverted fourth byte of the port's buffer).
// The position is unsigned: menu_name's Menu_NameEntryMouse compares it with signed bounds unsigned
// (sltu)
typedef struct {
    u_long  x;
    u_long  y;
    long    buttons;
} mouseRead_t;

// keeps the two controller buffers (InitPAD's) the mouse is read from, and clears its state
void InitMouse( char *buf0, char *buf1 );
// the bounds of the position, in units of the sensitivity
void RangeMouse( long xmin, long xmax, long ymin, long ymax );
// the sensitivity, kept as halfwords
void SenseMouse( long sx, long sy );
// puts the mouse of port at x, y
void SetMouse( long port, long x, long y );
// reads the mouse of port into data
void MouseRead( long port, mouseRead_t *data );

#endif
