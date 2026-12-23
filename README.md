# Minesweeper

I built Minesweeper in C++ for a computer science course at the University of Florida. When you open an empty square, the game recursively uncovers neighboring squares until it reaches numbered tiles.

## Play

Enter your name, left-click to uncover a square and right-click to place or remove a flag. Use the face button to reset the board. You can pause a game and check the five fastest times on the local leaderboard.

Change the three lines in [board_config.cfg](files/board_config.cfg) to set the column count, row count and number of mines, in that order. Use fewer mines than squares. Restart the program to load the new settings.

## Build and run

Use a C++17 compiler and SFML 2.x. Run the game from the repository root so it can load the font, images and board settings from `files/`.

Run `make test` with just a C++17 compiler and Make to check flagging, expansion, wins and resets without opening a window or installing SFML.

On macOS, install `sfml@2` with Homebrew. On Linux, install the SFML 2 development libraries and `pkg-config`. Then run `make run` from the project root.

The [Makefile](Makefile) checks Homebrew, then pkg-config and standard system paths. If your installation is elsewhere, use `make run SFML_PREFIX=/path/to/sfml`.

If you use the official SFML 2.6.2 macOS archive, copy its `extlibs/freetype.framework` directory into its `Frameworks/` directory. Set `SFML_PREFIX` to the extracted folder containing `include/` and `lib/`. The Makefile adds that library directory to the runtime search path on macOS and Linux.

For a Windows build, configure the same SFML 2 graphics, window and system libraries in your C++ project and set the working directory to the repository root.

## Code guide

- [MinesweeperGame.h](MinesweeperGame.h) handles mine placement, tile expansion, flags and win conditions.
- [main.cpp](main.cpp) draws the board and handles input, timing and resets.
- [LeaderBoardWindow.h](LeaderBoardWindow.h) reads and writes the best times in `files/leaderboard.txt`.
