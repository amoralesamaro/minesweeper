# Minesweeper

I built Minesweeper in C++ for a computer science course at the University of Florida. When you open an empty square, the game recursively uncovers neighboring squares until it reaches numbered tiles.

## Play

Enter your name, left-click to uncover a square and right-click to place or remove a flag. Use the face button to reset the board. You can pause a game and check the five fastest times on the local leaderboard.

Change the three lines in [board_config.cfg](files/board_config.cfg) to set the column count, row count and number of mines, in that order. Use fewer mines than squares. Restart the program to load the new settings.

## Build and run

Use a C++17 compiler and SFML 2.x. Run the game from the repository root so it can load the font, images and board settings from `files/`.

The [Makefile](Makefile) uses the Apple Silicon Homebrew path `/opt/homebrew/opt/sfml@2`. With that layout, run these commands.

```sh
brew install sfml@2
make run
```

If your Homebrew prefix differs, use the paths returned by Homebrew.

```sh
sfml="$(brew --prefix sfml@2)"
g++ -std=c++17 -I"$sfml/include" main.cpp -o minesweeper \
  -L"$sfml/lib" -lsfml-graphics -lsfml-window -lsfml-system
./minesweeper
```

On Linux with the SFML 2 development libraries on the compiler’s default search paths, build directly.

```sh
g++ -std=c++17 main.cpp -o minesweeper -lsfml-graphics -lsfml-window -lsfml-system
./minesweeper
```

For a Windows build, configure the same SFML 2 graphics, window and system libraries in your C++ project and set the working directory to the repository root.

## Code guide

- [MinesweeperGame.h](MinesweeperGame.h) handles mine placement, tile expansion, flags and win conditions.
- [main.cpp](main.cpp) draws the board and handles input, timing and resets.
- [LeaderBoardWindow.h](LeaderBoardWindow.h) reads and writes the best times in `files/leaderboard.txt`.
