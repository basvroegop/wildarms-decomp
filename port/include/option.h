// option.h -- the port's entry in the Options window (option.c), for src/main/menu_status.c
#ifndef PORT_OPTION_H
#define PORT_OPTION_H

void SetMenu_Ask( void );               // port/sys/setmenu.c
s32  Option_AddEntry( menuWindow_t *win, s32 entries );
s32  Option_Pick( s32 entry );

#endif
