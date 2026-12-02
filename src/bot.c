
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
    Move m;

    /* Rule 1: complete a box if possible. */
    m = find_move(b, 1);
    if (m.r1 != -1)
        return m;

    /* Rule 3: otherwise, choose the first safe line. */
    m = find_move(b, 2);
    if (m.r1 != -1)
        return m;

    /* Rule 4: ask the advanced strategy for an endgame move. */
    m = strategy_endgame_move(b);

    if (board_is_valid_move(b, m))
        return m;

    /* Temporary fallback until the advanced strategy is complete. */
    return find_move(b, 0);
}
