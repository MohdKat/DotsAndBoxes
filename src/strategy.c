#include <limits.h>
#include <stdlib.h>
#include "strategy.h"

/* Hard-bot strategy (T06, T07, T08). Deterministic: no rand().
 *
 * Sources:
 *   Allcock, D. (2021). Best play in Dots and Boxes endgames. Int. J. Game Theory.
 *     - equation (3): the controller's margin when one component is opened
 *     - equation (4): v(G) is the smallest margin the opener can choose
 *     - Theorem 1.3:  keep control only if v(rest) > 2 after a chain, > 4 after a loop
 *     - section 2:    short chains can't be used to keep control; loops are even, >= 4
 *   Berlekamp, Conway & Guy (1982). Winning Ways, Vol. 2, Ch. 16 (chains, loops, control).
 *
 * Our own design decisions (no paper makes these for us):
 *   - Short chains in the value function: margin = size - v(rest) (Allcock's
 *     "give up control" case only).
 *   - Boxes with 0 or 1 sides in the endgame are treated as chain ends.
 *   - Ties between equal margins: the first component found. Equality in Theorem 1.3: take.
 *   - Where to open: a line inside the component (a 2-chain by its middle line). */

#define NOT_COMPUTED INT_MIN

/* The controller's margin when component c is opened and the rest is worth rest_value
 * (equation 3, plus our extension for short chains). */
static int margin_given_rest(const Component *c, int rest_value)
{   
    switch (c->type) {
    case COMP_LOOP:
        return (c->size - 4) + abs(rest_value - 4);
    case COMP_LONG_CHAIN:
        return (c->size - 2) + abs(rest_value - 2);
    default: /* COMP_SHORT_CHAIN: the controller takes it all and must open next */
        return c->size - rest_value;
    }
}

/* v of the components whose bit is set in mask (equation 4). memo[mask] stores each
 * subset's value the first time it is computed, so each subset is worked out once. */
static int value_of(const Component comps[], int n, unsigned mask, int memo[])
{
    if (mask == 0) {
        return 0;                                   /* empty endgame: worth nothing */
    }
    if (memo[mask] != NOT_COMPUTED) {
        return memo[mask];
    }

    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (mask & (1u << i)) {                     /* comps[i] is still unopened */
            int rest = value_of(comps, n, mask & ~(1u << i), memo);
            int m = margin_given_rest(&comps[i], rest);
            if (m < best) {
                best = m;                           /* the opener picks the smallest margin */
            }
        }
    }
    memo[mask] = best;
    return best;
}

/* A memo table with one slot per subset of n components, all marked "not computed".
 * n <= MAX_COMPONENTS (20), so at most 2^20 ints (4 MB). Returns NULL if out of memory. */
static int *new_memo(int n)
{
    size_t count = (size_t)1 << n;
    int *memo = malloc(count * sizeof *memo);
    if (memo == NULL) {
        return NULL;
    }
    for (size_t k = 0; k < count; k++) {
        memo[k] = NOT_COMPUTED;
    }
    return memo;
}

static unsigned full_mask(int n)
{
    return (1u << n) - 1u;
}

int strategy_value(const Component comps[], int n)
{
    if (n <= 0 || n > MAX_COMPONENTS) {
        return 0;
    }
    int *memo = new_memo(n);
    if (memo == NULL) {
        return 0;
    }
    int v = value_of(comps, n, full_mask(n), memo);
    free(memo);
    return v;
}

int strategy_open_margin(const Component comps[], int n, int i)
{
    (void)comps;
    (void)n;
    (void)i;
    return 0; /* TODO step 2 */
}

int strategy_choose_open(const Component comps[], int n)
{
    (void)comps;
    return (n == 0) ? -1 : 0; /* TODO step 2 */
}

int strategy_keep_control(CompType opened, const Component rest[], int n)
{
    (void)opened;
    (void)rest;
    (void)n;
    return 0; /* TODO step 2 */
}

/* ===================== Reading the board (T07) ===================== */

int strategy_find_components(const Board *b, Component out[MAX_COMPONENTS])
{
    (void)b;
    (void)out;
    return 0; /* TODO step 3 */
}

Move strategy_endgame_move(const Board *b)
{
    Move none = { -1, -1, -1, -1 };
    (void)b;
    return none; /* TODO step 4 */
}

/* ===================== Keeping control (T08) ===================== */

int strategy_should_decline(const Board *b, Move *decline)
{
    (void)b;
    (void)decline;
    return 0; /* TODO step 5 */
}
