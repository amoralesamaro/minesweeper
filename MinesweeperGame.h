#pragma once

#include <iostream>
#include <random>
#include <chrono>

using namespace std;

class MinesweeperGame
{
    int rows;
    int cols;
    int mines;
    int **board;
    int **userBoard;
    int flagsCount;
    bool gameOver;
    bool winner;

    int Random(int min, int max)
    {
        static mt19937 random_mt;
        auto seed = chrono::high_resolution_clock::now().time_since_epoch().count();
        random_mt.seed(seed);
        uniform_int_distribution<int> dist(min, max);
        return dist(random_mt);
    }

public:
    // this const variables are for userBoard
    enum
    {
        CELL_COVERED = 100
    };
    enum
    {
        CELL_UNCOVERED = -100
    };
    enum
    {
        CELL_FLAG = 300
    };

    // this const variables are for board
    enum
    {
        CELL_EMPTY = 0
    };
    enum
    {
        CELL_NUMBER_1 = 1
    };
    enum
    {
        CELL_NUMBER_2 = 2
    };
    enum
    {
        CELL_NUMBER_3 = 3
    };
    enum
    {
        CELL_NUMBER_4 = 4
    };
    enum
    {
        CELL_NUMBER_5 = 5
    };
    enum
    {
        CELL_NUMBER_6 = 6
    };
    enum
    {
        CELL_NUMBER_7 = 7
    };
    enum
    {
        CELL_NUMBER_8 = 8
    };
    enum
    {
        CELL_MINE = -1
    };

    MinesweeperGame(int rows, int cols, int mines)
    {
        this->rows = rows;
        this->cols = cols;
        this->mines = mines;

        board = new int *[rows];
        userBoard = new int *[rows];
        for (int i = 0; i < rows; i++)
        {
            board[i] = new int[cols];
            userBoard[i] = new int[cols];
        }

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                board[i][j] = CELL_EMPTY;
                userBoard[i][j] = CELL_COVERED;
            }
        }

        flagsCount = 0;

        // set the mine on the board
        // Seed the random number generator with current time

        int minesPending = mines;
        while (minesPending > 0)
        {
            int row = Random(0, rows - 1);
            int col = Random(0, cols - 1);

            if (board[row][col] == CELL_MINE)
            {
                continue;
            }

            board[row][col] = CELL_MINE;

            minesPending--;
        }

        // set the numbers on the board
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (board[i][j] == CELL_MINE)
                {
                    continue;
                }

                int minesCount = 0;
                for (int di = -1; di <= 1; di++)
                {
                    for (int dj = -1; dj <= 1; dj++)
                    {
                        int numI = i + di;
                        int numJ = j + dj;

                        if (numI >= 0 && numI < rows && numJ >= 0 && numJ < cols && board[numI][numJ] == CELL_MINE)
                        {
                            minesCount++;
                        }
                    }
                }
                if (minesCount > 0)
                {
                    board[i][j] = minesCount;
                }
            }
        }

        gameOver = false;
        winner = false;
    }

    // Copy assignment operator
    MinesweeperGame &operator=(const MinesweeperGame &other)
    {
        if (this == &other)
        {
            // Handle self-assignment
            return *this;
        }

        // Release existing resources
        for (int i = 0; i < rows; i++)
        {
            delete[] board[i];
            delete[] userBoard[i];
        }
        delete[] board;
        delete[] userBoard;

        // Copy data from 'other'
        rows = other.rows;
        cols = other.cols;
        mines = other.mines;
        flagsCount = other.flagsCount;
        gameOver = other.gameOver;
        winner = other.winner;

        // Allocate new memory
        board = new int *[rows];
        userBoard = new int *[rows];
        for (int i = 0; i < rows; i++)
        {
            board[i] = new int[cols];
            userBoard[i] = new int[cols];
        }

        // Copy the game state
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                board[i][j] = other.board[i][j];
                userBoard[i][j] = other.userBoard[i][j];
            }
        }

        return *this;
    }

    ~MinesweeperGame()
    {

        for (int i = 0; i < rows; i++)
        {
            delete[] board[i];
            delete[] userBoard[i];
        }
        delete[] board;
        delete[] userBoard;
    }

    // retorna si el juego termino
    bool isGameOver()
    {
        return gameOver;
    }

    // retrona si el jugador gano
    bool isWinner()
    {
        return winner;
    }

    // descubre una casilla
    void discover(int row, int col)
    {
        if (gameOver)
        {
            return;
        }

        if (userBoard[row][col] == CELL_UNCOVERED || userBoard[row][col] == CELL_FLAG)
        {
            return;
        }

        if (board[row][col] == CELL_MINE)
        {
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    userBoard[i][j] = CELL_UNCOVERED;
                }
            }

            gameOver = true;
            winner = false;
            return;
        }

        if (board[row][col] == CELL_EMPTY)
        {
            expand(row, col);
        }

        userBoard[row][col] = CELL_UNCOVERED;

        // verify if the if there is a winner
        int totalDiscoveredCells = 0;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (userBoard[i][j] == CELL_UNCOVERED)
                {
                    totalDiscoveredCells++;
                }
            }
        }

        int cellsToWin = (cols * rows) - mines;
        if (totalDiscoveredCells == cellsToWin)
        {
            winner = true;
            gameOver = true;

            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    if (board[i][j] == CELL_MINE)
                    {
                        userBoard[i][j] = CELL_FLAG;
                    }
                }
            }

            flagsCount = mines;
        }
    }

    void expand(int row, int col)
    {
        if (row < 0 || row >= rows || col < 0 || col >= cols ||
            userBoard[row][col] == CELL_UNCOVERED || userBoard[row][col] == CELL_FLAG)
        {
            return;
        }

        userBoard[row][col] = CELL_UNCOVERED;

        if (board[row][col] == CELL_EMPTY)
        {
            expand(row - 1, col - 1);
            expand(row - 1, col);
            expand(row - 1, col + 1);
            expand(row, col - 1);
            expand(row, col + 1);
            expand(row + 1, col - 1);
            expand(row + 1, col);
            expand(row + 1, col + 1);
        }
    }

    // marca la casilla
    void flag(int row, int col)
    {
        if (gameOver)
        {
            return;
        }

        if (userBoard[row][col] == CELL_UNCOVERED)
        {
            return;
        }

        if (userBoard[row][col] == CELL_FLAG)
        {
            userBoard[row][col] = CELL_COVERED;
            flagsCount--; // Decrease count when a flag is removed
        }
        else
        {
            userBoard[row][col] = CELL_FLAG;
            flagsCount++; // Increase count when a flag is placed
        }
    }

    int minesLeft()
    {
        return mines - flagsCount;
    }

    bool isMine(int row, int col)
    {
        return board[row][col] == CELL_MINE;
    }

    int getCellDisplay(int x, int y)
    {
        if (userBoard[x][y] == CELL_UNCOVERED)
        {
            return board[x][y];
        }
        else
        {
            return userBoard[x][y];
        }
    }
};