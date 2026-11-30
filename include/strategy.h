#ifndef STRATEGY_H
#define STRATEGY_H

#include "board.h"

/* Hard-bot strategy. Deterministic: no rand() anywhere.
 * Sources: Allcock, D. (2021), "Best play in Dots and Boxes endgames",
 *          International Journal of Game Theory.
 *          Berlekamp, Conway & Guy (1982), Winning Ways, Vol. 2, Ch. 16. */

/* A 4x5 board has 20 boxes, so it never holds more than 20 components. */
#define MAX_COMPONENTS TOTAL_BOXES

typedef enum {
    COMP_SHORT_CHAIN,   /* 1 or 2 boxes: can't be used to keep control (Allcock, sec. 2) */
    COMP_LONG_CHAIN,    /* 3 or more boxes */
    COMP_LOOP           /* closed chain: even length, at least 4 boxes (Allcock, sec. 2) */
} CompType;

typedef struct {
    int      size;       /* number of boxes in the component */
    CompType type;
    Move     open_move;  /* line the bot draws to open it; the middle line for a 2-chain (filled by T07) */
} Component;

/* ---- Value function (T06) ---- */

/* v(G): how many boxes the controller ends ahead by in the endgame made of comps[0..n-1]
 * if both players play their best. v(empty) = 0. Allcock (2021), equations (3) and (4).
 * 0 <= n <= MAX_COMPONENTS. */
int strategy_value(const Component comps[], int n);

/* The controller's margin if the opener opens comps[i] and the others stay unopened:
 *   long chain of size s:  (s - 2) + |v(rest) - 2|    (equation 3)
 *   loop of size s:        (s - 4) + |v(rest) - 4|    (equation 3)
 *   short chain of size s: s - v(rest)                (our extension: give-up-control case only) */
int strategy_open_margin(const Component comps[], int n, int i);

/* Index of the component to open: the smallest margin, the first one found on a tie
 * (equation 4). Returns -1 when n == 0. */
int strategy_choose_open(const Component comps[], int n);

/* The opponent has just opened a component of type `opened`; rest[0..n-1] are still unopened.
 * Returns 1 to keep control (leave the last 2 boxes, 4 for a loop) or 0 to take everything.
 * Keep control only if v(rest) > 2 after a chain, or > 4 after a loop (Allcock, Theorem 1.3).
 * On equality, take (the paper says either choice is optimal). */
int strategy_keep_control(CompType opened, const Component rest[], int n);

/* ---- Board-level functions (T07, T08) ---- */

/* Fills out[] with every unopened chain and loop on the board and returns how many (T07). */
int strategy_find_components(const Board *b, Component out[MAX_COMPONENTS]);

/* Rule 4: the move to play when no box can be completed and no safe line is left (T07). */
Move strategy_endgame_move(const Board *b);

/* Rule 2: called by bot.c before it takes a box in the endgame. Returns 1 and sets *decline
 * to the keep-control move if the bot should leave the last boxes; returns 0 to take (T08). */
int strategy_should_decline(const Board *b, Move *decline);

#endif