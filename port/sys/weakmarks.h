// weakmarks.h -- the small marks of the seven elements, for hpbars.c (weakmarks.c)
#ifndef WEAKMARKS_H
#define WEAKMARKS_H

#define MARK_SIDE       11                      // of the console's dots, across and down
#define MARK_ASKS       7                       // in place of an element: "?"
#define MARKS           8

typedef struct {
    unsigned    colour;
    unsigned    part;                           // 0..256: so much it covers of the dot below
} markDot_t;

void WeakMarks_Make( void );                    // draws them all, once. On the game's thread, before the first WeakMarks_Dot

// The dot (x, y) of a mark, MARK_SIDE * by across and down, for a picture that is by times as fine. element: 0 evil, 1 holy, 2 thunder, 3 wind,
// 4 fire, 5 water, 6 earth, in the order of the game's bits.
const markDot_t *WeakMarks_Dot( int element, int by, int x, int y );

#endif
