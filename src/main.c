
#include <stdio.h>
#include <ctype.h>
#include "game.h"

int main(void)
{
    int choice;
    char line[128];

    while (1) {
        printf("\n===== DOTS AND BOXES =====\n");
        printf("1. Two players\n");
        printf("2. Play against bot\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nGoodbye!\n");
            break;
        }

        if (sscanf(line, "%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }
        else if (choice == 1) {
            run_game(0, '\0');
        }
        else if (choice == 2) {
            char answer;

            while (1) {
                printf("Do you want to play first? (y/n): ");
                fflush(stdout);

                if (fgets(line, sizeof(line), stdin) == NULL) {
                    printf("\nGoodbye!\n");
                    return 0;
                }

                if (sscanf(line, " %c", &answer) == 1) {
                    answer = (char)tolower((unsigned char)answer);

                    if (answer == 'y' || answer == 'n')
                        break;
                }

                printf("Please enter y or n.\n");
            }

            char bot_player = (answer == 'y') ? 'B' : 'A';
            run_game(1, bot_player);
        }
        else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
