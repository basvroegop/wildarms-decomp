// interrupt.h -- what the libraries tell each other about interrupts (libetc.c)
//
// Nothing interrupts the game: a callback runs on the game's own thread, inside a library call. Interrupt_Deliver is
// that moment; the functions that wait or poll call it.
#ifndef PORT_INTERRUPT_H
#define PORT_INTERRUPT_H

void Interrupt_Deliver( void );             // runs the callbacks of the vertical blanks that have passed
void Interrupt_Wait( void );                // for a function the game asks again and again: lets a little time pass
int  Interrupt_Block( int on );             // Enter/ExitCriticalSection; returns the state before
void Pad_Refresh( void );                   // libapi.c: a vertical blank fills the buffers of InitPAD
void Event_Deliver( unsigned long desc, unsigned long spec );   // libapi.c

#endif
