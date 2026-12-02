#include "strategy.h"

/* Hard-bot strategy (T06, T07, T08). Deterministic: no rand().
 * The board is read by chains_build (chains.c); everything here is a short rule on top.
 * Sources:
 *   Allcock, D. (2021). Best play in Dots and Boxes endgames. Int. J. Game Theory.
 *     Theorem 1.1 (the standard move) and section 2 (keeping control).
 *   Berlekamp, E. (2000). The Dots and Boxes Game, A K Peters, p. 84 (when to keep control).
 * Our own design decisions: 1- and 2-chains are opened first, smallest first; on a tie,
 * the first component found row by row. */

/* The smallest component of the given type, or -1 if there is none */
static int smallest_of_type(const Component comps[], int n, CompType type)
{
    int best = -1;
    for (int i = 0; i < n; i++) {
        if (comps[i].type == type && (best < 0 || comps[i].size < comps[best].size)) {
            best = i;                          /* strict <: on a tie the first one stays */
        }
    }
    return best;
}

int strategy_choose_open(const Component comps[], int n)
{
    int i;

    /* 1- and 2-chains first: they cost the fewest boxes (our design) */
    i = smallest_of_type(comps, n, COMP_SHORT_CHAIN);
    if (i >= 0) {
        return i;
    }
    /* Allcock's standard move (Theorem 1.1): a 3-chain if there is one... */
    for (i = 0; i < n; i++) {
        if (comps[i].type == COMP_LONG_CHAIN && comps[i].size == 3) {
            return i;
        }
    }
    /* ...otherwise the shortest loop... */
    i = smallest_of_type(comps, n, COMP_LOOP);
    if (i >= 0) {
        return i;
    }
    /* ...otherwise the shortest chain (-1 if there is nothing at all) */
    return smallest_of_type(comps, n, COMP_LONG_CHAIN);
}

int strategy_keep_control(CompType opened, const Component rest[], int n)
{
    (void)opened;   /* Berlekamp's rule looks only at what is still unopened */

    /* Keep control while some unopened chain has 4+ boxes or some loop has 8+ */
    for (int i = 0; i < n; i++) {
        if (rest[i].type == COMP_LONG_CHAIN && rest[i].size >= 4) {
            return 1;
        }
        if (rest[i].type == COMP_LOOP && rest[i].size >= 8) {
            return 1;
        }
    }
    return 0;
}

/* The components nobody has opened yet (takeable == 0), copied into rest[] */
static int unopened(const ChainMap *map, Component rest[])
{
    int n = 0;
    for (int i = 0; i < map->count; i++) {
        if (map->comps[i].takeable == 0) {
            rest[n++] = map->comps[i];
        }
    }
    return n;
}

/* Rule 4 (T07): no box can be taken and every line gives boxes away, so open the
 * component strategy_choose_open picks, with the line chains.c found for it */
Move strategy_endgame_move(const Board *b)
{
    ChainMap map;
    Component rest[MAX_COMPONENTS];
    chains_build(b, &map);

    int n = unopened(&map, rest);
    int i = strategy_choose_open(rest, n);
    if (i < 0) {
        Move none = { -1, -1, -1, -1 };
        return none;
    }
    return rest[i].open_move;
}

/* Rule 2 (T08): called by bot.c before it takes a box in the endgame. Returns 1 and sets
 * *decline when the bot should keep control instead of taking the last boxes */
int strategy_should_decline(const Board *b, Move *decline)
{
    ChainMap map;
    Component rest[MAX_COMPONENTS];
    chains_build(b, &map);

    /* Find the one opened component. If more than one is open, take the boxes first. */
    int opened = -1;
    for (int i = 0; i < map.count; i++) {
        if (map.comps[i].takeable > 0) {
            if (opened >= 0) {
                return 0;
            }
            opened = i;
        }
    }
    if (opened < 0 || !map.comps[opened].can_keep) {
        return 0;                       /* not at the moment to decide: keep taking */
    }

    int n = unopened(&map, rest);
    if (!strategy_keep_control(map.comps[opened].type, rest, n)) {
        return 0;
    }
    *decline = map.comps[opened].keep_move;
    return 1;
}
