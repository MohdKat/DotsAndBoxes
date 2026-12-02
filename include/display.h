#ifndef DISPLAY_H
#define DISPLAY_H

#include "board.h"

void display_board(const Board *b);
void display_scores(int score_a, int score_b, int play_against_bot, char bot_player);
#endif