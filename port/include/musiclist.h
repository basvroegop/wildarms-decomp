// musiclist.h -- what the list of the game's music (port/sys/musiclist.c) gets from the game's side of it (port/game/musiclist.c)
#ifndef PORT_MUSICLIST_H
#define PORT_MUSICLIST_H

// Goes through the game's tables and its maps, and calls what is below. withSound: also plays every piece.
void MusicList_Gather( int withSound );

// A piece of the sequencer: the data are in the console's memory. 1: it is a new one, and wanted with its sound.
int  MusicList_AddTune( const void *header, const char *where );
// A piece of the disc: channel of the file with the number first, that many sectors. isVoice: it is of the table of voices.
int  MusicList_AddTrack( const char *at, int channel, int sectors, int repeats, int isVoice, const char *where );
void MusicList_Quiet( void );                       // before it begins: until nothing sounds any more
void MusicList_Record( void );                      // it has just begun: writes it down up to its end
int  MusicList_Load( const char *file, int offset, void *to, int most );    // as much of it as there is; 0: nothing

#endif
