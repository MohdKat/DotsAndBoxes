
#include "bot.h"
#include "strategy.h"

/* Check whether drawing m completes a box. */
static int completes_box(const Board *b, Move m)
{
    if (m.r1 == m.r2) {
        int r = m.r1;
        int c = (m.c1 < m.c2) ? m.c1 : m.c2;

        if (r > 0 && b->sides[r - 1][c] == 3)
            return 1;

        if (r < BOX_ROWS && b->sides[r][c] == 3)
            return 1;
    } else {
        int r = (m.r1 < m.r2) ? m.r1 : m.r2;
        int c = m.c1;

        if (c > 0 && b->sides[r][c - 1] == 3)
            return 1;

        if (c < BOX_COLS && b->sides[r][c] == 3)
            return 1;
    }

    return 0;
}

/* A safe line must not give any adjacent box its third side. */
static int is_safe(const Board *b, Move m)
{
    if (m.r1 == m.r2) {
        int r = m.r1;
        int c = (m.c1 < m.c2) ? m.c1 : m.c2;

        if (r > 0 && b->sides[r - 1][c] == 2)
            return 0;

        if (r < BOX_ROWS && b->sides[r][c] == 2)
            return 0;
    } else {
        int r = (m.r1 < m.r2) ? m.r1 : m.r2;
        int c = m.c1;

        if (c > 0 && b->sides[r][c - 1] == 2)
            return 0;

        if (c < BOX_COLS && b->sides[r][c] == 2)
            return 0;
    }

    return 1;
}

/* Find the first valid move matching the requested rule.
   mode 1 = completes a box
   mode 2 = safe move
   mode 0 = any valid move */
static Move find_move(const Board *b, int mode)
{
    Move m = {-1, -1, -1, -1};

    /* Scan horizontal lines first. */
    for (int r = 0; r < DOT_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            m = (Move){r, c, r, c + 1};

            if (!board_is_valid_move(b, m))
                continue;

            if (mode == 1 && completes_box(b, m))
                return m;

            if (mode == 2 && is_safe(b, m))
                return m;

            if (mode == 0)
                return m;
        }
    }

    /* Then scan vertical lines. */
    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < DOT_COLS; c++) {
            m = (Move){r, c, r + 1, c};

            if (!board_is_valid_move(b, m))
                continue;

            if (mode == 1 && completes_box(b, m))
                return m;

            if (mode == 2 && is_safe(b, m))
                return m;

            if (mode == 0)
                return m;
        }
    }

    return (Move){-1, -1, -1, -1};
}

Move get_bot_move(const Board *b)
{
    Move take = find_move(b, 1);
    Move safe = find_move(b, 2);
    Move decline;

    /* Rule 1: a box can be completed and a safe line is still left: take the box. */
    if (take.r1 != -1 && safe.r1 != -1)
        return take;

    /* Rule 2: a box can be completed in the endgame: keep control if the strategy says so
       (leave the last 2 boxes of a chain, or 4 of a loop), otherwise take the box. */
    if (take.r1 != -1) {
        if (strategy_should_decline(b, &decline) && board_is_valid_move(b, decline))
            return decline;
        return take;
    }

    /* Rule 3: otherwise, choose the first safe line. */
    if (safe.r1 != -1)
        return safe;

    /* Rule 4: no safe line is left: open the component the strategy picks. */
    Move m = strategy_endgame_move(b);
    if (board_is_valid_move(b, m))
        return m;

    /* Safety net: the first undrawn line (never needed when the strategy works). */
    return find_move(b, 0);
}
