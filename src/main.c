
#include <stdio.h>
#include "game.h"

int main(void) {
    int choice;

    while (1) {
        printf("\n===== DOTS AND BOXES =====\n");
        printf("1. Two players\n");
        printf("2. Play against bot\n");
        printf("0. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Exiting...\n");
            break;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }
        else if (choice == 1) {
            run_game();
        }
        else if (choice == 2) {
            printf("Bot mode will be implemented next.\n");
        }
        else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
