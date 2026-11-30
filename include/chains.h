#ifndef CHAINS_H
#define CHAINS_H

#include "board.h"

/* Chains and loops on the board (T07).
 * A chain is a run of boxes joined by undrawn lines, each box with 2 sides drawn.
 * A loop is a chain that closes on itself. Drawing any line inside one gives the
 * opponent boxes. (Berlekamp, Conway & Guy 1982, Winning Ways, Vol. 2, Ch. 16;
 * Allcock 2021, section 2.) */

/* A 4x5 board has 20 boxes, so there are never more than 20 components */
#define MAX_COMPONENTS TOTAL_BOXES

/* Value in comp_of[][] for a box that is in no chain or loop */
#define NO_COMPONENT (-1)

typedef enum {
    COMP_SHORT_CHAIN,  /* 1 or 2 boxes: can't be used to keep control (Allcock, sec. 2) */
    COMP_LONG_CHAIN,   /* 3 or more boxes */
    COMP_LOOP          /* closes on itself (even length, at least 4: Allcock, sec. 2).
                          For an opened component: both of its ends can be taken */
} CompType;

typedef struct {
    int      size;       /* boxes still in it */
    CompType type;
    int      takeable;   /* boxes in it with 3 sides: 0 = nobody opened it yet */
    Move     open_move;  /* if unopened: the line that opens it (a 2-chain's middle line) */
    int      can_keep;   /* if opened: 1 when this is the moment to keep control,
                            i.e. 2 boxes left in a chain or 4 in a loop (Allcock, sec. 2) */
    Move     keep_move;  /* if can_keep: the line that leaves the last boxes as dominoes */
} Component;

typedef struct {
    int       comp_of[BOX_ROWS][BOX_COLS];  /* index into comps[] for each box, or NO_COMPONENT */
    Component comps[MAX_COMPONENTS];
    int       count;                        /* number of components in comps[] */
} ChainMap;

/* Reads the board once and fills map: which component each box is in, and what each
 * component looks like. Each box is visited once, so this is O(rows x cols).
 * After it, every question about a box or a component is an O(1) lookup. */
void chains_build(const Board *b, ChainMap *map);

#endif