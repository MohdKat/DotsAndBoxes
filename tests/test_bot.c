
#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "bot.h"

#define NUM_GAMES 1000
#define RANDOM_SEED 241
#define MAX_MOVES 49

static int get_available_moves(const Board *b, Move moves[MAX_MOVES])
{
    int count = 0;

    for (int r = 0; r < DOT_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            Move m = {r, c, r, c + 1};

            if (board_is_valid_move(b, m))
                moves[count++] = m;
        }
    }

    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < DOT_COLS; c++) {
            Move m = {r, c, r + 1, c};

            if (board_is_valid_move(b, m))
                moves[count++] = m;
        }
    }

    return count;
}

static Move get_random_move(const Board *b)
{
    Move moves[MAX_MOVES];
    int count = get_available_moves(b, moves);

    if (count == 0)
        return (Move){-1, -1, -1, -1};

    return moves[rand() % count];
}

static int same_move(Move a, Move b)
{
    return a.r1 == b.r1 &&
           a.c1 == b.c1 &&
           a.r2 == b.r2 &&
           a.c2 == b.c2;
}

static int play_game(
    int bot_player,
    int *bot_score,
    int *random_score,
    int *determinism_checks,
    int *determinism_failures,
    int *invalid_moves)
{
    Board *b = board_create();

    if (b == NULL)
        return 0;

    char current_player = 'A';
    int move_count = 0;

    *bot_score = 0;
    *random_score = 0;

    while (!board_is_full(b) && move_count < MAX_MOVES) {
        char bot_symbol = (bot_player == 0) ? 'A' : 'B';
        Move move;

        if (current_player == bot_symbol) {
            move = get_bot_move(b);

            if (move_count % 5 == 0) {
                Move second_move = get_bot_move(b);
                (*determinism_checks)++;

                if (!same_move(move, second_move)) {
                    (*determinism_failures)++;
                    board_destroy(b);
                    return 0;
                }
            }
        } else {
            move = get_random_move(b);
        }

        if (!board_is_valid_move(b, move)) {
            (*invalid_moves)++;
            board_destroy(b);
            return 0;
        }

        int boxes_won = board_apply_move(b, move, current_player);

        if (current_player == bot_symbol)
            *bot_score += boxes_won;
        else
            *random_score += boxes_won;

        move_count++;

        if (boxes_won == 0)
            current_player = (current_player == 'A') ? 'B' : 'A';
    }

    int completed = board_is_full(b);
    board_destroy(b);

    return completed;
}

int main(void)
{
    srand(RANDOM_SEED);

    int wins = 0;
    int losses = 0;
    int draws = 0;
    int invalid_moves = 0;
    int determinism_checks = 0;
    int determinism_failures = 0;
    int completed_games = 0;
    int total_bot_score = 0;

    for (int game = 0; game < NUM_GAMES; game++) {
        int bot_score;
        int random_score;
        int bot_player = game % 2;

        if (!play_game(
                bot_player,
                &bot_score,
                &random_score,
                &determinism_checks,
                &determinism_failures,
                &invalid_moves)) {
            continue;
        }

        completed_games++;
        total_bot_score += bot_score;

        if (bot_score > random_score)
            wins++;
        else if (bot_score < random_score)
            losses++;
        else
            draws++;
    }

    printf("\n===== BOT TEST RESULTS =====\n");
    printf("Games requested:       %d\n", NUM_GAMES);
    printf("Completed games:       %d\n", completed_games);
    printf("Wins:                  %d\n", wins);
    printf("Losses:                %d\n", losses);
    printf("Draws:                 %d\n", draws);
    printf("Invalid moves:         %d\n", invalid_moves);
    printf("Determinism checks:    %d\n", determinism_checks);
    printf("Determinism failures:  %d\n", determinism_failures);

    if (completed_games > 0) {
        printf("Average bot score:     %.2f / %d\n",
               (double)total_bot_score / completed_games,
               TOTAL_BOXES);
    }

    printf("============================\n");

    return (completed_games == NUM_GAMES &&
            invalid_moves == 0 &&
            determinism_failures == 0) ? 0 : 1;
}
