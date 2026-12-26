// enemies.h -- the monsters of a battle, for the bars of their HP and the marks of their weaknesses (port/game/enemies.c, port/sys/hpbars.c)
#ifndef PORT_ENEMIES_H
#define PORT_ENEMIES_H

#define ENEMIES_MOST    12                      // the figures a battle can have
#define COVERS_MOST     48

typedef struct {
    int     isThere;                            // it takes part in the battle, seen or not
    int     isSeen;                             // it is in the picture
    int     kind;                               // which of the game's 256 monsters: its place in the table of their names
    int     isBoss;
    int     weak;                               // what hits it double: 1 evil, 2 holy, 4 thunder, 8 wind, 16 fire, 32 water, 64 earth
    int     hp, maxHp;
    float   x, y;                               // the point over its head: the console's dots, from the corner of its picture
    float   bodyY;                              // the middle of its body
    float   size;                               // of its model in the world, the larger of its height and its width
} enemy_t;

typedef struct {
    int     x0, y0, x1, y1;                     // the console's dots. In a wider picture they begin left of 0
} cover_t;

typedef struct {
    int     how;                                // 0: none, 1: it is added to the picture (to white), 2: taken off it (to black)
    int     colour[3];                          // red, green and blue
} fade_t;

int  Enemies_Read( enemy_t to[ENEMIES_MOST] );  // each at the number of its figure; 0: there is no battle, or its beginning or end runs
int  Enemies_WeakTo( const void *unit );         // enemy_t's weak of a btlUnit_t
int  Enemies_Covers( cover_t to[COVERS_MOST], int beside );     // the windows, the numbers of the hits and the arrows, in a picture with so many columns more at each side
void Enemies_Fade( fade_t *to );                // the flash or the fade that lies over the whole picture
int  Enemies_Analyzed( void );                  // the kind of monster that Analyze has told the HP of; -1 from when it tells the weakness
void Enemies_Forget( void );                    // another game is taken up

#endif
