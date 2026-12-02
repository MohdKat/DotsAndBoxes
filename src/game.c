    #include <stdio.h>
    #include "board.h"
    #include "display.h"
    #include "input.h"
    #include "game.h"
    #include "bot.h"

    void run_game(int play_against_bot, char bot_player)
    {
        Board *b = board_create();

        if (b == NULL) {
            printf("Error: Could not create the game board.\n");
            return;
        }

        int score_a = 0;
        int score_b = 0;
        char current_player = 'A';

        printf("\n========== DOTS AND BOXES ==========\n");
        printf("Board size: %d x %d boxes\n", BOX_ROWS, BOX_COLS);
        printf("Enter moves as: r1 c1 r2 c2\n");
        printf("Coordinates start at 0.\n");

        display_board(b);
        display_scores(score_a, score_b, play_against_bot, bot_player);

        //Game ends iff board is full
        while (!board_is_full(b)) {
            Move m;

        if (play_against_bot && current_player == bot_player) {
        printf("\nBot is thinking...\n");
        m = get_bot_move(b);

        printf("Bot's move: %d %d %d %d\n",
            m.r1, m.c1, m.r2, m.c2);
    } else {
        m = get_move(b, current_player);
    }
            //Exiting the game
            if (m.r1 == -1) {
                printf("\nInput ended. Exiting game.\n");
                board_destroy(b);
                return;
            }
            
            //Apply move returns the number of boxes won
            int boxes_won = board_apply_move(b, m, current_player);

            if (current_player == 'A') {
                score_a += boxes_won;
            } else {
                score_b += boxes_won;
            }

            //Display the board with the changes
            display_board(b);
            display_scores(score_a, score_b, play_against_bot, bot_player);
            //Switching turns
            if (boxes_won == 0) {
                current_player = (current_player == 'A') ? 'B' : 'A';
            }
        }

        printf("\n========== GAME OVER ==========\n");

        //Winner Verdict
        if (score_a > score_b) {
            printf("Player A wins!\n");
        } else if (score_b > score_a) {
            printf("Player B wins!\n");
        } else {
            printf("It's a draw!\n");
        }

        //Final scores
        printf("Final score: A = %d | B = %d\n", score_a, score_b);

        board_destroy(b);
    }