// words.h -- the texts of the game with a mod's words in them (words.c), for what the port draws itself
#ifndef PORT_WORDS_H
#define PORT_WORDS_H

const char *Words_Shown( const char *text );        // text itself while no mod has other words for it; else a copy, until the next call

#endif
