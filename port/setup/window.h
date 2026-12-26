// window.h -- Setup in a window (window.c), and the same without one, by a script, for tests (rehearse.c)
#ifndef SETUP_WINDOW_H
#define SETUP_WINDOW_H

#include "pages.h"

// Each shows the pages until the player has had enough. 0: good; or what the program ends with. files: the folder with font.ttf and letters.xz.
// -1: there can be no window, and "why" says it for the player.
int     Window_Run( const wishes_t *wishes, const char *files, const char *library, const char **why );
int     Rehearse_Run( const wishes_t *wishes, const char *files, const char *script );

#endif
