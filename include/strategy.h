#ifndef STRATEGY_H
#define STRATEGY_H

#include "board.h"
#include "chains.h"

/* Hard-bot strategy (T06, T08). Deterministic: no rand() anywhere.
 * It reads the board through chains.h (one O(rows x cols) pass per bot move) and then
 * decides with two short rules from the sources:
 *   Allcock, D. (2021), "Best play in Dots and Boxes endgames", Int. J. Game Theory,
 *     Theorem 1.1 (which component to open) and section 2 (keeping control).
 *   Berlekamp, E. (2000), The Dots and Boxes Game, A K Peters, p. 84 (when to keep control). */

/* Which component to open: 1- and 2-chains first, smallest first (our design); then
 * Allcock's standard move (Theorem 1.1): a 3-chain if there is one, otherwise the
 * shortest loop, otherwise the shortest chain. First one found on a tie. -1 if n == 0. */
int strategy_choose_open(const Component comps[], int n);

/* After a component of type `opened` was opened, with rest[0..n-1] still unopened:
 * 1 = keep control, 0 = take everything. Berlekamp's control strategy (2000, p. 84):
 * keep control until every unopened component is a chain < 4 or a loop < 8. */
int strategy_keep_control(CompType opened, const Component rest[], int n);

/* Rule 4: the move when no box can be completed and no safe line is left (T07). */
Move strategy_endgame_move(const Board *b);

/* Rule 2: called by bot.c before it takes a box in the endgame. Returns 1 and sets
 * *decline to the keep-control line if the bot should leave the last boxes (T08). */
int strategy_should_decline(const Board *b, Move *decline);

#endif