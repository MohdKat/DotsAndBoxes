# Introduction and Design

The project implements the game of Dots and Boxes in C. The board is represented using arrays that store drawn horizontal and vertical lines, the number of sides around each box, and the owner of each completed box.

The program is divided into separate source files to keep the responsibilities organized:

- `main.c` starts the program and handles the menu.
- `input.c` handles user input.
- `game.c` controls the game flow and applies the selected moves.
- `board.c` contains the board representation and move-validation logic.
- `display.c` handles displaying the board.
- `bot.c` implements the deterministic basic bot.
- `strategy.c` contains the advanced endgame strategy.

The bot receives the board as read-only input and returns a move. The game logic is responsible for applying that move to the board.

# Game Modes and Basic Bot

The basic bot follows a deterministic sequence of rules:

1. **Take:** If a valid line completes a box, the bot chooses that line.
2. **Safe move:** If no box can be completed, the bot selects the first safe line.
3. **Endgame strategy:** If no safe line exists, the bot calls `strategy_endgame_move()` to request a move from the advanced strategy.
4. **Fallback:** If the strategy does not return a valid move, the bot selects the first available valid line.

The safe-line check ensures that drawing the selected line does not give any adjacent box its third side.

The bot scans horizontal lines row by row, followed by vertical lines. This fixed scanning order is a deliberate design decision: it makes the bot deterministic, meaning that the same board position produces the same move. The trade-off is that the bot does not choose randomly between equally valid moves.

The bot does not apply its own move. It returns the move to the game logic, which validates and applies it.

# References

Allcock, J. (2021). *Best play in Dots and Boxes endgames*. International Journal of Game Theory.

Berlekamp, E. R. (2000). *The Dots and Boxes Game: Sophisticated Child's Play*. A K Peters.

Berlekamp, E. R., Conway, J. H., & Guy, R. K. (1982). *Winning Ways for Your Mathematical Plays* (Vol. 2, Chapter 16, pp. 507–550). Academic Press.