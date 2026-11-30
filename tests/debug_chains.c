/* Debug driver for chains.c (T07). Build with: make debugchains
 * It draws hand-made boards line by line and runs chains_build on each one. We check the
 * results in GDB: the scripts in tests/gdb/ stop at inspect() and print the map.
 * Valgrind checks the memory. In step 4 it also plays thousands of random positions,
 * checked with assert(): if one fails, GDB stops on that line and `bt` shows where. */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h> 
#include "board.h"
#include "chains.h"

/* GDB stops here (break inspect). `name` says which board it is, `map` is what
 * chains_build found. It does nothing itself: it is only a place to stop. */
static void inspect(const char *name, const ChainMap *map)
{
    (void)name;
    (void)map;
}

/* Draw the horizontal line from dot (r, c) to dot (r, c+1) */
static void H(Board *b, int r, int c)
{
    Move m = { r, c, r, c + 1 };
    board_apply_move(b, m, 'X');
}

/* Draw the vertical line from dot (r, c) to dot (r+1, c) */
static void V(Board *b, int r, int c)
{
    Move m = { r, c, r + 1, c };
    board_apply_move(b, m, 'X');
}

/* Builds the map for board b, stops in inspect(), then frees the board */
static void run(const char *name, Board *b)
{
    ChainMap map;
    chains_build(b, &map);
    inspect(name, &map);
    board_destroy(b);
}

/* Board A: all 25 horizontal lines, so every row is a chain of 5 from edge to edge */
static Board *board_a(void)
{
    Board *b = board_create();
    for (int r = 0; r < DOT_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            H(b, r, c);
        }
    }
    return b;
}

/* Board B: a loop of 4 in the top-left 2x2 block (outer border drawn, inner cross not) */
static Board *board_b(void)
{
    Board *b = board_create();
    H(b, 0, 0); H(b, 0, 1); H(b, 2, 0); H(b, 2, 1);
    V(b, 0, 0); V(b, 1, 0); V(b, 0, 2); V(b, 1, 2);
    return b;
}

/* Board C: a 2-chain at boxes (0,3)-(0,4) and a 3-chain at boxes (3,0)-(3,2) */
static Board *board_c(void)
{
    Board *b = board_create();
    H(b, 0, 3); H(b, 0, 4); H(b, 1, 3); H(b, 1, 4);
    for (int c = 0; c < 3; c++) {
        H(b, 3, c);
        H(b, 4, c);
    }
    return b;
}

/* Board A with row 0 opened at its left end and its first 3 boxes taken: 2 left */
static Board *chain_opened(void)
{
    Board *b = board_a();
    V(b, 0, 0); V(b, 0, 1); V(b, 0, 2); V(b, 0, 3);
    return b;
}

/* Board B with the loop opened by the line 1 0 1 1 */
static Board *loop_opened(void)
{
    Board *b = board_b();
    H(b, 1, 0);
    return b;
}

/* Two 3-sided boxes, (0,3) and (0,4), sharing one undrawn line */
static Board *domino(void)
{
    Board *b = board_create();
    H(b, 0, 3); H(b, 0, 4); H(b, 1, 3); H(b, 1, 4);
    V(b, 0, 3); V(b, 0, 5);
    return b;
}

/* Box (0,0) with 3 sides, next to boxes with 0 or 1 sides */
static Board *lone_box(void)
{
    Board *b = board_create();
    H(b, 0, 0); V(b, 0, 0); H(b, 1, 0);
    return b;
}

/* Box (1,4) on the right edge with its top and bottom drawn: a single unopened box */
static Board *edge_box(void)
{
    Board *b = board_create();
    H(b, 1, 4); H(b, 2, 4);
    return b;
}

/* (step 4: paste random_positions here) */

int main(void)
{
    run("empty board", board_create());
    run("A: every row a 5-chain", board_a());
    run("B: a 2x2 loop", board_b());
    run("C: a 2-chain and a 3-chain", board_c());
    run("A, row 0 opened, 2 left", chain_opened());
    run("B, loop opened", loop_opened());
    run("domino", domino());
    run("lone takeable box", lone_box());
    run("single box on the edge", edge_box());
    // random_positions();   /* step 4: delete the // at the start of this line */

    printf("debug_chains: all boards built\n");
    return 0;
}