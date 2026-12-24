// quickwipe.h -- the way into a battle (port/game/quickwipe.c), for port/sys/rush.c
#ifndef PORT_QUICKWIPE_H
#define PORT_QUICKWIPE_H

int  QuickWipe_StandsReady( void );         // everybody is in their place, and the battle's first round begins; or there is no battle
int  QuickWipe_IsFading( void );            // the field is on its way to black, before a script's battle

#endif
