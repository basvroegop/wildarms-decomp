// modpage.h -- the page of one mod with options (modpage.c), for the page "Mods" (modmenu.c)
#ifndef SYS_MODPAGE_H
#define SYS_MODPAGE_H

enum { MODPAGE_STAYS, MODPAGE_BACK, MODPAGE_ABOUT, MODPAGE_ANEW };

void ModPage_Open( int number );
int  ModPage_Press( unsigned pressed );         // every frame, also when nothing is pressed. ABOUT: the player wants to read what the mod says of itself
int  ModPage_Number( void );                    // of the mod: it may have been moved in the order
void ModPage_Rest( void );                      // the page is left, for a while or for good
void ModPage_Draw( int frame );
void ModPage_DrawRight( void );                 // what the title bar has for it...
int  ModPage_TitleRoom( void );                 // ...and how many letters are left for the title

#endif
