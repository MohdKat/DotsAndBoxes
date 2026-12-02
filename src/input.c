
#include <stdio.h>
#include "input.h"

Move get_move(const Board *b, char player)
{
    Move m;
    char line[128];

    while (1) {
        printf("\nPlayer %c, enter your move (r1 c1 r2 c2): ", player);
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            Move quit = {-1, -1, -1, -1};
            return quit;
        }

        if (sscanf(line, "%d %d %d %d",
                   &m.r1, &m.c1, &m.r2, &m.c2) != 4) {
            printf("Invalid input. Enter four integers.\n");
            continue;
        }

        if (!board_is_valid_move(b, m)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        return m;
    }
}
