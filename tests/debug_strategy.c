/* Debug driver for strategy.c (T06, T07, T08). Build with: make debugstrategy
 * Part 1 hands the two rules hand-made lists of components; part 2 hands the board
 * functions hand-made boards. GDB stops at inspect_rule() and inspect_move() to show
 * what came back. Valgrind checks the memory. In step 3 it also asks the strategy about
 * thousands of random positions, checked with assert(). */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "chains.h"
#include "strategy.h"

/* GDB stops here for the rule cases (break inspect_rule).
 * `name` says which case it is, `answer` is what the rule returned. */
static void inspect_rule(const char *name, int answer)
{
    (void)name;
    (void)answer;
}

/* GDB stops here for the board cases (break inspect_move).
 * `name` says which board it is. `decided` is what the function returned (1 = it chose
 * a line), and `move` is that line, or -1 -1 -1 -1 for none. */
static void inspect_move(const char *name, int decided, Move move)
{
    (void)name;
    (void)decided;
    (void)move;
}

/* A component with only a type and a size, for the rule cases */
static Component comp(CompType type, int size)
{
    Component c;
    Move none = { -1, -1, -1, -1 };
    c.size = size;
    c.type = type;
    c.takeable = 0;
    c.open_move = none;
    c.can_keep = 0;
    c.keep_move = none;
    return c;
}

/* Part 1: the two rules on hand-made lists */
static void rule_cases(void)
{
    Component list[4];

    list[0] = comp(COMP_LONG_CHAIN, 3);
    list[1] = comp(COMP_SHORT_CHAIN, 2);
    list[2] = comp(COMP_SHORT_CHAIN, 1);
    inspect_rule("open, nothing to open (expect -1)", strategy_choose_open(list, 0));
    inspect_rule("open [3-chain, 2-chain, 1-chain] (expect 2)", strategy_choose_open(list, 3));

    list[0] = comp(COMP_SHORT_CHAIN, 2);
    list[1] = comp(COMP_SHORT_CHAIN, 2);
    inspect_rule("open [2-chain, 2-chain] (expect 0)", strategy_choose_open(list, 2));

    list[0] = comp(COMP_LOOP, 4);
    list[1] = comp(COMP_LONG_CHAIN, 5);
    list[2] = comp(COMP_LONG_CHAIN, 3);
    inspect_rule("open [4-loop, 5-chain, 3-chain] (expect 2)", strategy_choose_open(list, 3));

    list[0] = comp(COMP_LONG_CHAIN, 4);
    list[1] = comp(COMP_LOOP, 6);
    list[2] = comp(COMP_LOOP, 4);
    inspect_rule("open [4-chain, 6-loop, 4-loop] (expect 2)", strategy_choose_open(list, 3));

    list[0] = comp(COMP_LONG_CHAIN, 5);
    list[1] = comp(COMP_LONG_CHAIN, 4);
    list[2] = comp(COMP_LONG_CHAIN, 4);
    inspect_rule("open [5-chain, 4-chain, 4-chain] (expect 1)", strategy_choose_open(list, 3));

    list[0] = comp(COMP_LONG_CHAIN, 3);
    list[1] = comp(COMP_LONG_CHAIN, 4);
    inspect_rule("keep, [3-chain, 4-chain] left (expect 1)", strategy_keep_control(COMP_LONG_CHAIN, list, 2));

    list[0] = comp(COMP_LOOP, 8);
    inspect_rule("keep, [8-loop] left (expect 1)", strategy_keep_control(COMP_LONG_CHAIN, list, 1));

    list[0] = comp(COMP_LONG_CHAIN, 3);
    list[1] = comp(COMP_LOOP, 6);
    list[2] = comp(COMP_SHORT_CHAIN, 2);
    inspect_rule("keep, [3-chain, 6-loop, 2-chain] left (expect 0)", strategy_keep_control(COMP_LONG_CHAIN, list, 3));

    inspect_rule("keep, nothing left (expect 0)", strategy_keep_control(COMP_LOOP, list, 0));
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

/* Board A: all 25 horizontal lines, so every row is a chain of 5 */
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

/* Board B: a loop of 4 in the top-left 2x2 block */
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

/* Asks for the opening move on board b, stops in inspect_move(), frees the board */
static void open_case(const char *name, Board *b)
{
    Move m = strategy_endgame_move(b);
    inspect_move(name, m.r1 >= 0, m);
    board_destroy(b);
}

/* Asks whether to keep control on board b, stops in inspect_move(), frees the board */
static void keep_case(const char *name, Board *b)
{
    Move m = { -1, -1, -1, -1 };
    int decided = strategy_should_decline(b, &m);
    inspect_move(name, decided, m);
    board_destroy(b);
}

/* Part 2: the board functions on hand-made boards */
static void board_cases(void)
{
    Board *b;

    open_case("open on C: the 2-chain first (expect 0 4 1 4)", board_c());
    open_case("open on B: the loop (expect 1 0 1 1)", board_b());
    open_case("open on A: the first 5-chain (expect 0 1 1 1)", board_a());

    keep_case("keep on A, nothing opened (expect 0)", board_a());

    b = board_a();                                       /* row 0 opened, 3 taken, 2 left */
    V(b, 0, 0); V(b, 0, 1); V(b, 0, 2); V(b, 0, 3);
    keep_case("keep on A, 2 left, three 5-chains to come (expect 1, 0 5 1 5)", b);

    b = board_create();                                  /* only row 0 is a chain */
    for (int c = 0; c < BOX_COLS; c++) {
        H(b, 0, c);
        H(b, 1, c);
    }
    V(b, 0, 0); V(b, 0, 1); V(b, 0, 2); V(b, 0, 3);
    keep_case("keep on the last chain, 2 left (expect 0)", b);

    b = board_b();
    H(b, 1, 0);                                          /* loop opened */
    keep_case("keep on an opened loop, nothing else (expect 0)", b);

    b = board_b();
    H(b, 1, 0);
    for (int r = 0; r < BOX_ROWS; r++) {                 /* a 4-chain down column 4 */
        V(b, r, 4);
        V(b, r, 5);
    }
    keep_case("keep on an opened loop, a 4-chain to come (expect 1, 1 1 1 2)", b);
}


static int same_move(Move a, Move b)
{
    return a.r1 == b.r1 && a.c1 == b.c1 && a.r2 == b.r2 && a.c2 == b.c2;
}

/* Step 3: plays the 49 lines of 2000 games in a random order and asks the strategy about
 * every position on the way, checked with assert(). rand() is only used here, to make
 * test positions; strategy.c never uses it. */
static void random_positions(void)
{
    long positions = 0;

    srand(241);
    for (int g = 0; g < 2000; g++) {
        Board *b = board_create();
        Move all[2 * DOT_ROWS * DOT_COLS];
        int n = 0;
        for (int r = 0; r < DOT_ROWS; r++) {
            for (int c = 0; c < BOX_COLS; c++) {
                Move m = { r, c, r, c + 1 };
                all[n++] = m;
            }
        }
        for (int r = 0; r < BOX_ROWS; r++) {
            for (int c = 0; c < DOT_COLS; c++) {
                Move m = { r, c, r + 1, c };
                all[n++] = m;
            }
        }
        for (int i = n - 1; i > 0; i--) {                /* shuffle the 49 lines */
            int j = rand() % (i + 1);
            Move t = all[i];
            all[i] = all[j];
            all[j] = t;
        }

        for (int i = 0; i < n; i++) {
            ChainMap map;
            int to_open = 0;
            board_apply_move(b, all[i], 'X');
            chains_build(b, &map);
            positions++;
            for (int k = 0; k < map.count; k++) {
                if (map.comps[k].takeable == 0) {
                    to_open = 1;
                }
            }

            Move m1 = strategy_endgame_move(b);
            Move m2 = strategy_endgame_move(b);
            /* When something is unopened, the opening move is a real, undrawn line */
            assert(!to_open || board_is_valid_move(b, m1));
            /* The same position always gets the same opening move (deterministic) */
            assert(same_move(m1, m2));

            Move d1 = { -1, -1, -1, -1 }, d2 = { -1, -1, -1, -1 };
            int k1 = strategy_should_decline(b, &d1);
            int k2 = strategy_should_decline(b, &d2);
            /* A keep-control move is a real, undrawn line... */
            assert(!k1 || board_is_valid_move(b, d1));
            /* ...and the same position always gets the same answer */
            assert(k1 == k2 && same_move(d1, d2));
        }
        board_destroy(b);
    }
    printf("debug_strategy: %ld random positions, every assert held\n", positions);
}

int main(void)
{
    rule_cases();
    board_cases();
    random_positions();   /* step 3: delete the // at the start of this line */

    printf("debug_strategy: all cases run\n");
    return 0;
}