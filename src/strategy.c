
#include <limits.h>
#include <stdlib.h>
#include "strategy.h"

#define NOT_COMPUTED INT_MIN

/* Calculate the controller's margin when component c is opened. */
static int margin_given_rest(const Component *c, int rest_value)
{
    switch (c->type) {
    case COMP_LOOP:
        return (c->size - 4) + abs(rest_value - 4);

    case COMP_LONG_CHAIN:
        return (c->size - 2) + abs(rest_value - 2);

    case COMP_SHORT_CHAIN:
    default:
        return c->size - rest_value;
    }
}

/* Calculate the value of a subset of components.
   Each subset is calculated only once using memoization. */
static int value_of(const Component comps[], int n,
                    unsigned mask, int memo[])
{
    if (mask == 0)
        return 0;

    if (memo[mask] != NOT_COMPUTED)
        return memo[mask];

    int best = INT_MAX;

    for (int i = 0; i < n; i++) {
        if (mask & (1u << i)) {
            unsigned rest_mask = mask & ~(1u << i);

            int rest_value =
                value_of(comps, n, rest_mask, memo);

            int margin =
                margin_given_rest(&comps[i], rest_value);

            if (margin < best)
                best = margin;
        }
    }

    memo[mask] = best;
    return best;
}

/* Allocate and initialize the memoization table. */
static int *new_memo(int n)
{
    size_t count = (size_t)1 << n;

    int *memo = malloc(count * sizeof(int));

    if (memo == NULL)
        return NULL;

    for (size_t i = 0; i < count; i++)
        memo[i] = NOT_COMPUTED;

    return memo;
}

static unsigned full_mask(int n)
{
    return (1u << n) - 1u;
}

/* T06: Calculate v(G). */
int strategy_value(const Component comps[], int n)
{
    if (n < 0 || n > MAX_COMPONENTS)
        return 0;

    if (n == 0)
        return 0;

    int *memo = new_memo(n);

    if (memo == NULL)
        return 0;

    int result = value_of(comps, n, full_mask(n), memo);

    free(memo);
    return result;
}

/* T06: Calculate the margin if component i is opened. */
int strategy_open_margin(const Component comps[], int n, int i)
{
    if (comps == NULL || n <= 0 ||
        n > MAX_COMPONENTS || i < 0 || i >= n)
        return INT_MAX;

    Component rest[MAX_COMPONENTS];
    int count = 0;

    for (int j = 0; j < n; j++) {
        if (j != i)
            rest[count++] = comps[j];
    }

    int rest_value = strategy_value(rest, count);

    return margin_given_rest(&comps[i], rest_value);
}

/* T06: Select the component with the smallest opening margin.
   Equal margins are resolved by keeping the first component. */
int strategy_choose_open(const Component comps[], int n)
{
    if (comps == NULL || n <= 0 || n > MAX_COMPONENTS)
        return -1;

    int best_index = 0;
    int best_margin = strategy_open_margin(comps, n, 0);

    for (int i = 1; i < n; i++) {
        int margin = strategy_open_margin(comps, n, i);

        if (margin < best_margin) {
            best_margin = margin;
            best_index = i;
        }
    }

    return best_index;
}

/* T06: Decide whether keeping control is better than taking everything. */
int strategy_keep_control(CompType opened,
                          const Component rest[], int n)
{
    int value = strategy_value(rest, n);

    if (opened == COMP_LOOP)
        return value > 4;

    if (opened == COMP_LONG_CHAIN)
        return value > 2;

    return 0;
}

/* T07: Component detection will be implemented in the next step. */
int strategy_find_components(const Board *b,
                             Component out[MAX_COMPONENTS])
{
    (void)b;
    (void)out;
    return 0;
}

/* T07: Endgame move selection will be implemented in the next step. */
Move strategy_endgame_move(const Board *b)
{
    (void)b;
    return (Move){-1, -1, -1, -1};
}

/* T08: Keep-control move selection will be implemented in the next step. */
int strategy_should_decline(const Board *b, Move *decline)
{
    (void)b;
    (void)decline;
    return 0;
}
