#include "chains.h"

/* How chains_build works (T07):
 * 1. A box with 2 or 3 sides drawn is part of a chain or loop. Two such boxes next to
 *    each other are in the same one when the line between them is undrawn.
 *    (Berlekamp, Conway & Guy 1982, Winning Ways, Vol. 2, Ch. 16)
 * 2. Scanning row by row, each box not yet labelled starts a new component. A flood fill
 *    (breadth-first search, CLRS Ch. 22) labels every box it reaches in comp_of[][].
 *    Each box is visited once, so the whole board costs O(rows x cols).
 * 3. describe() reads the component's details from its list of boxes. */

/* A box position (row, column), or the outside of the board when r is -1 */
typedef struct {
    int r, c;
} Cell;

static const Cell OUTSIDE = { -1, -1 };

/* The undrawn sides of a box. For each one: the line itself, and what is across it
 * (the neighbouring box, or OUTSIDE at the edge). Returns how many (4 minus its sides).
 * Line layout from board.h: box (r,c) has top h[r][c], bottom h[r+1][c],
 * left v[r][c] and right v[r][c+1]. */
static int box_exits(const Board *b, Cell box, Move lines[4], Cell across[4])
{
    int r = box.r, c = box.c, k = 0;

    if (!b->h[r][c]) {                                        /* top */
        Move m = { r, c, r, c + 1 };
        Cell up = { r - 1, c };
        lines[k] = m;
        across[k++] = (r > 0) ? up : OUTSIDE;
    }
    if (!b->h[r + 1][c]) {                                    /* bottom */
        Move m = { r + 1, c, r + 1, c + 1 };
        Cell down = { r + 1, c };
        lines[k] = m;
        across[k++] = (r + 1 < BOX_ROWS) ? down : OUTSIDE;
    }
    if (!b->v[r][c]) {                                        /* left */
        Move m = { r, c, r + 1, c };
        Cell left = { r, c - 1 };
        lines[k] = m;
        across[k++] = (c > 0) ? left : OUTSIDE;
    }
    if (!b->v[r][c + 1]) {                                    /* right */
        Move m = { r, c + 1, r + 1, c + 1 };
        Cell right = { r, c + 1 };
        lines[k] = m;
        across[k++] = (c + 1 < BOX_COLS) ? right : OUTSIDE;
    }
    return k;
}

/* A box belongs to a chain or loop when it has 2 or 3 sides drawn.
 * Boxes with 0 or 1 sides act as chain ends, like the board's edge (our simplification). */
static int in_component(const Board *b, Cell x)
{
    return x.r >= 0 && (b->sides[x.r][x.c] == 2 || b->sides[x.r][x.c] == 3);
}

/* What we know about the component made of box[0..len-1].
 * Step 2: its size, how many of its boxes can be taken now, and its type.
 * Step 3 replaces this whole function again to add the lines. */
static Component describe(const Board *b, const Cell box[], int len)
{
    Move none = { -1, -1, -1, -1 };
    Component comp;
    int ends = 0;                   /* undrawn sides that lead out of the component */

    comp.size = len;
    comp.takeable = 0;
    for (int i = 0; i < len; i++) {
        Move lines[4];
        Cell across[4];
        int k = box_exits(b, box[i], lines, across);
        if (k == 1) {                               /* 3 sides drawn: can be taken now */
            comp.takeable++;
        }
        for (int j = 0; j < k; j++) {
            if (!in_component(b, across[j])) {
                ends++;                             /* leads to the edge or a 0/1-side box */
            }
        }
    }

    /* A loop has no ends; an opened loop can be taken from both ends (Allcock 2021, sec. 2) */
    if ((comp.takeable == 0 && ends == 0) || (comp.takeable == 2 && len >= 4)) {
        comp.type = COMP_LOOP;
    } else if (len >= 3) {
        comp.type = COMP_LONG_CHAIN;
    } else {
        comp.type = COMP_SHORT_CHAIN;
    }

    comp.open_move = none;
    comp.can_keep = 0;
    comp.keep_move = none;
    return comp;
}

void chains_build(const Board *b, ChainMap *map)
{
    map->count = 0;
    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            map->comp_of[r][c] = NO_COMPONENT;
        }
    }

    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            Cell start = { r, c };
            if (!in_component(b, start) || map->comp_of[r][c] != NO_COMPONENT) {
                continue;                       /* not in a chain, or already labelled */
            }

            /* Flood fill from start. box[] is the list of the component's boxes and also
             * the to-do list: box[i] is checked at step i, and each new neighbour is added
             * to the end. It stops when every box in the list has been checked. */
            int id = map->count;
            Cell box[TOTAL_BOXES];
            int len = 0;
            map->comp_of[r][c] = id;
            box[len++] = start;
            for (int i = 0; i < len; i++) {
                Move lines[4];
                Cell across[4];
                int k = box_exits(b, box[i], lines, across);
                for (int j = 0; j < k; j++) {
                    Cell next = across[j];
                    if (in_component(b, next) && map->comp_of[next.r][next.c] == NO_COMPONENT) {
                        map->comp_of[next.r][next.c] = id;
                        box[len++] = next;
                    }
                }
            }
            map->comps[map->count++] = describe(b, box, len);
        }
    }
}