#include "../MinesweeperGame.h"
#include <cassert>
#include <iostream>

int main()
{
    MinesweeperGame board(8, 8, 1);
    int mineRow = -1, mineCol = -1;
    for (int row = 0; row < 8; ++row)
        for (int col = 0; col < 8; ++col)
            if (board.isMine(row, col))
            {
                mineRow = row;
                mineCol = col;
            }
    assert(mineRow >= 0 && mineCol >= 0);

    // Pick the opposite corner so its neighbors are safe for every random layout.
    int row = mineRow < 4 ? 7 : 0;
    int col = mineCol < 4 ? 7 : 0;
    int next = col == 0 ? 1 : 6;
    board.flag(row, next);
    board.discover(row, next);
    assert(board.getCellDisplay(row, next) == MinesweeperGame::CELL_FLAG);
    board.discover(row, col);
    assert(board.getCellDisplay(row, col) == MinesweeperGame::CELL_EMPTY);
    assert(board.getCellDisplay(row, next) == MinesweeperGame::CELL_FLAG);
    assert(board.minesLeft() == 0);
    assert(!board.isGameOver());

    board.flag(row, next);
    assert(board.minesLeft() == 1);
    board.discover(row, next);
    // A mine on the edge can leave other numbered tiles outside this region.
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c)
            if (!board.isMine(r, c))
                board.discover(r, c);
    assert(board.isWinner());
    assert(board.minesLeft() == 0);

    board = MinesweeperGame(8, 8, 1);
    assert(!board.isWinner() && !board.isGameOver());
    assert(board.minesLeft() == 1);
    std::cout << "Flag, expansion, completion and reset passed.\n";
}
