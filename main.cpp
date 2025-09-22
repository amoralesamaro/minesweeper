#include <iostream>
#include <cctype> // to use is alpha()
#include <fstream>
#include <string>

#include <SFML/Graphics.hpp>

#include "WelcomeWindow.h"
#include "MinesweeperGame.h"
#include "LeaderBoardWindow.h"

using namespace std;

void setText(sf::Text &text, float x, float y)
{
    // getlocal bounds  obtiene un rectángulo flotante que representa el área mínima que encierra completamente el texto
    sf::FloatRect textRect = text.getLocalBounds();

    // a set origen establece el origen del objeto

    // textRect.left + textRect.width / 2.0f calcula el punto medio del ancho del text
    // textRect.left es la posición x del borde izquierdo del texto, y textRect.width / 2.0f es la mitad de su ancho
    text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

    // coloca el objeto de texto en la posición especificada por las coordenadas (x, y)
    text.setPosition(sf::Vector2f(x, y));
}

void drawCounter(sf::RenderWindow &window, int mineCount, map<char, sf::Sprite> &digitsMap, int rows)
{
    string mineCountStr = to_string(mineCount);
    int start = 33;

    // Initialize the counter with zeros
    for (int i = 0; i < 3; i++)
    {
        digitsMap['0'].setPosition(start, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap['0']);
        start += 21;
    }

    if (mineCount < 0)
    {
        digitsMap['-'].setPosition(12, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap['-']);
        mineCountStr = mineCountStr.substr(1);
    }

    // Draw each digit of the flag mine count
    int startCount = 75;
    for (int i = mineCountStr.size() - 1; i >= 0; i--)
    {
        char digit = mineCountStr[i];
        digitsMap[digit].setPosition(startCount, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap[digit]);
        startCount -= 21; // Move left for the next digit
    }
}

void drawTimer(sf::RenderWindow &window, int timeInSeconds, map<char, sf::Sprite> &digitsMap, int rows, int cols)
{
    int minutes = timeInSeconds / 60;
    int seconds = timeInSeconds % 60;

    string minutestStr = to_string(minutes);
    string secondstStr = to_string(seconds);
    int startMin = 97;
    int startSec = 54;

    // Initialize the counter with zeros
    for (int i = 0; i < 2; i++)
    {
        digitsMap['0'].setPosition((cols * 32) - startMin, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap['0']);
        digitsMap['0'].setPosition((cols * 32) - startSec, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap['0']);
        startMin -= 21;
        startSec -= 21;
    }

    int startMinutes = 76;
    int startSeconds = 33;

    for (int i = minutestStr.size() - 1; i >= 0; i--)
    {
        char digitMin = minutestStr[i];
        digitsMap[digitMin].setPosition((cols * 32) - startMinutes, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap[digitMin]);
        startMinutes += 21; // Move left for the next digit
    }

    for (int i = secondstStr.size() - 1; i >= 0; i--)
    {
        char digitSec = secondstStr[i];
        digitsMap[digitSec].setPosition((cols * 32) - startSeconds, 32 * (rows + 0.5) + 16);
        window.draw(digitsMap[digitSec]);
        startSeconds += 21; // Move left for the next digit
    }
}

int main()
{
    ifstream configFile("files/board_config.cfg");

    if (!configFile.is_open())
    {
        cout << "Unable to open file" << endl;
        return 1;
    }

    string line;
    getline(configFile, line);
    int cols = stoi(line);

    getline(configFile, line);
    int rows = stoi(line);

    getline(configFile, line);
    int mines = stoi(line);

    configFile.close();

    WelcomeWindow welcomeWindow(cols * 32, rows * 32 + 100);
    welcomeWindow.run();

    string userName = welcomeWindow.getUserInput();

    MinesweeperGame game(rows, cols, mines);

    sf::RenderWindow gameWindow(sf::VideoMode(cols * 32, rows * 32 + 100), "Minesweeper", sf::Style::Close);

    bool requestFocus = true;

    sf::Texture hiddenTiles;
    hiddenTiles.loadFromFile("files/images/tile_hidden.png");

    sf::Texture revealTiles;
    revealTiles.loadFromFile("files/images/tile_revealed.png");

    sf::Texture flag;
    flag.loadFromFile("files/images/flag.png");

    sf::Texture mine;
    mine.loadFromFile("files/images/mine.png");

    sf::Texture number1;
    number1.loadFromFile("files/images/number_1.png");

    sf::Texture number2;
    number2.loadFromFile("files/images/number_2.png");

    sf::Texture number3;
    number3.loadFromFile("files/images/number_3.png");

    sf::Texture number4;
    number4.loadFromFile("files/images/number_4.png");

    sf::Texture number5;
    number5.loadFromFile("files/images/number_5.png");

    sf::Texture number6;
    number6.loadFromFile("files/images/number_6.png");

    sf::Texture number7;
    number7.loadFromFile("files/images/number_7.png");

    sf::Texture number8;
    number8.loadFromFile("files/images/number_8.png");

    map<int, sf::Texture> texturesMap = {
        {MinesweeperGame::CELL_COVERED, hiddenTiles},
        {MinesweeperGame::CELL_EMPTY, revealTiles},
        {MinesweeperGame::CELL_FLAG, flag},
        {MinesweeperGame::CELL_MINE, mine},
        {MinesweeperGame::CELL_UNCOVERED, revealTiles},
        {MinesweeperGame::CELL_NUMBER_1, number1},
        {MinesweeperGame::CELL_NUMBER_2, number2},
        {MinesweeperGame::CELL_NUMBER_3, number3},
        {MinesweeperGame::CELL_NUMBER_4, number4},
        {MinesweeperGame::CELL_NUMBER_5, number5},
        {MinesweeperGame::CELL_NUMBER_6, number6},
        {MinesweeperGame::CELL_NUMBER_7, number7},
        {MinesweeperGame::CELL_NUMBER_8, number8}};

    vector<vector<sf::Sprite>> tiles(rows, vector<sf::Sprite>(cols));
    vector<vector<sf::Sprite>> grayTiles(rows, vector<sf::Sprite>(cols));


    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            tiles[i][j].setPosition(j * texturesMap[MinesweeperGame::CELL_COVERED].getSize().x, i * texturesMap[MinesweeperGame::CELL_COVERED].getSize().y);
            grayTiles[i][j].setPosition(j * texturesMap[MinesweeperGame::CELL_UNCOVERED].getSize().x, i * texturesMap[MinesweeperGame::CELL_UNCOVERED].getSize().y);
        }
    }

    sf::Texture digitsTexture;
    digitsTexture.loadFromFile("files/images/digits.png");
    sf::Sprite digit[11]; // 9 digits 0-9 and 1 for the negative sign

    for (int i = 0; i < 11; ++i)
    {
        digit[i].setTexture(digitsTexture);
        digit[i].setTextureRect(sf::IntRect(21 * i, 0, 21, 32));
    }

    map<char, sf::Sprite> digitsMap = {
        {'0', digit[0]},
        {'1', digit[1]},
        {'2', digit[2]},
        {'3', digit[3]},
        {'4', digit[4]},
        {'5', digit[5]},
        {'6', digit[6]},
        {'7', digit[7]},
        {'8', digit[8]},
        {'9', digit[9]},
        {'-', digit[10]},
    };

    sf::Texture pause;
    pause.loadFromFile("files/images/pause.png");
    sf::Sprite pauseBttn;
    pauseBttn.setTexture(pause);
    pauseBttn.setPosition((cols * 32) - 240, 32 * (rows + 0.5));

    sf::Texture play;
    play.loadFromFile("files/images/play.png");
    sf::Sprite playBttn;
    playBttn.setTexture(play);
    playBttn.setPosition((cols * 32) - 240, 32 * (rows + 0.5));

    sf::Texture happyFace;
    happyFace.loadFromFile("files/images/face_happy.png");
    sf::Sprite resetBttn;
    resetBttn.setTexture(happyFace);
    resetBttn.setPosition((cols / 2 * 32) - 32, 32 * (rows + 0.5));

    sf::Texture loseFace;
    loseFace.loadFromFile("files/images/face_lose.png");
    sf::Sprite loseBttn;
    loseBttn.setTexture(loseFace);
    loseBttn.setPosition((cols / 2 * 32) - 32, 32 * (rows + 0.5));

    sf::Texture winFace;
    winFace.loadFromFile("files/images/face_win.png");
    sf::Sprite winBttn;
    winBttn.setTexture(winFace);
    winBttn.setPosition((cols / 2 * 32) - 32, 32 * (rows + 0.5));

    sf::Texture debug;
    debug.loadFromFile("files/images/debug.png");
    sf::Sprite debugBttn;
    debugBttn.setTexture(debug);
    debugBttn.setPosition((cols * 32) - 304, 32 * (rows + 0.5));

    sf::Texture leaderboard;
    leaderboard.loadFromFile("files/images/leaderboard.png");
    sf::Sprite leaderboardBttn;
    leaderboardBttn.setTexture(leaderboard);
    leaderboardBttn.setPosition((cols * 32) - 176, 32 * (rows + 0.5));

    bool isPause = false;
    bool isDebugging = false;

    sf::Clock gameClock;
    int elapsedTime = 0;

    LeaderboardWindow leaderBoard(cols * 16, rows * 16 + 50);
    bool showingLeaderboard = false;

    while (gameWindow.isOpen())
    {
        sf::Event event;
        while (gameWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                gameWindow.close();
            }

            if (showingLeaderboard)
            {
                continue;
            }

            if (event.type == sf::Event::MouseButtonReleased)
            {
                int col = event.mouseButton.x / texturesMap[MinesweeperGame::CELL_UNCOVERED].getSize().x;
                int row = event.mouseButton.y / texturesMap[MinesweeperGame::CELL_UNCOVERED].getSize().y;

                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    if (row < rows && col < cols)
                    {
                        if (!isPause && !game.isGameOver())
                        {
                            game.discover(row, col);

                            if (game.isGameOver())
                            {
                                elapsedTime += (int)gameClock.getElapsedTime().asSeconds();
                                isDebugging = false;
                                if (game.isWinner())
                                {
                                    leaderBoard.newPlayerData(userName, elapsedTime);
                                }
                                else
                                {
                                    leaderBoard.resetLastRecord();
                                }
                            }
                        }
                    }

                    // contains checkea que el las coordinadas esten adentro del rectangulo. Returna true or false
                    if (pauseBttn.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y)))
                    {
                        if (!game.isGameOver())
                        {
                            if (!isPause)
                            {
                                elapsedTime += (int)gameClock.getElapsedTime().asSeconds();
                            }
                            else
                            {
                                gameClock.restart();
                            }

                            isPause = !isPause;
                        }
                    }

                    if (debugBttn.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y)))
                    {
                        if (!game.isGameOver() && !isPause)
                        {
                            isDebugging = !isDebugging;
                        }
                    }

                    if (leaderboardBttn.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y)))
                    {
                        showingLeaderboard = true;
                        if (!game.isGameOver() && !isPause)
                        {
                            elapsedTime += (int)gameClock.getElapsedTime().asSeconds();
                        }
                        leaderBoard.show();
                    }

                    if (resetBttn.getGlobalBounds().contains(sf::Vector2f(event.mouseButton.x, event.mouseButton.y)))
                    {
                        MinesweeperGame gameReset(rows, cols, mines);
                        game = gameReset; // Reset the game
                        gameClock.restart();
                        isDebugging = false;
                        isPause = false;
                        elapsedTime = 0;
                        leaderBoard.resetLastRecord();
                    }
                }

                if (event.mouseButton.button == sf::Mouse::Right)
                {
                    if (row < rows && col < cols && !isPause && !game.isGameOver())
                    {
                        game.flag(row, col);
                    }
                }
            }
        }

        if (leaderBoard.pollCloseEvent(event))
        {
            showingLeaderboard = false;
            gameClock.restart();
            gameWindow.requestFocus();
        }

        gameWindow.clear(sf::Color::White);

        gameWindow.draw(resetBttn);
        gameWindow.draw(pauseBttn);

        if (isPause || showingLeaderboard)
        {
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    grayTiles[i][j].setTexture(texturesMap[MinesweeperGame::CELL_UNCOVERED]);
                    gameWindow.draw(grayTiles[i][j]);
                }
            }

            if (isPause)
            {
                gameWindow.draw(playBttn);
            }
        }
        else
        {
            // normal game window
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < cols; j++)
                {
                    // set uncovered background to all the tiles
                    grayTiles[i][j].setTexture(texturesMap[MinesweeperGame::CELL_UNCOVERED]);
                    gameWindow.draw(grayTiles[i][j]);

                    // get texture
                    int textures = game.getCellDisplay(i, j);

                    // set covered background only for flags
                    if (textures == MinesweeperGame::CELL_FLAG)
                    {
                        grayTiles[i][j].setTexture(texturesMap[MinesweeperGame::CELL_COVERED]);
                        gameWindow.draw(grayTiles[i][j]);
                    }

                    tiles[i][j].setTexture(texturesMap[textures]);
                    gameWindow.draw(tiles[i][j]);

                    if (isDebugging)
                    {
                        if (game.isMine(i, j))
                        {
                            grayTiles[i][j].setTexture(texturesMap[MinesweeperGame::CELL_COVERED]);
                            gameWindow.draw(grayTiles[i][j]);

                            grayTiles[i][j].setTexture(texturesMap[MinesweeperGame::CELL_MINE]);
                            gameWindow.draw(grayTiles[i][j]);
                        }
                    }
                }
            }
        }

        drawCounter(gameWindow, game.minesLeft(), digitsMap, rows);

        int currentTime = elapsedTime;

        if (!isPause && !game.isGameOver() && !showingLeaderboard)
        {
            currentTime += (int)gameClock.getElapsedTime().asSeconds();
        }

        drawTimer(gameWindow, currentTime, digitsMap, rows, cols);

        if (game.isGameOver() && game.isWinner())
        {
            gameWindow.draw(winBttn);
        }

        if (game.isGameOver() && !game.isWinner())
        {
            gameWindow.draw(loseBttn);
        }

        gameWindow.draw(debugBttn);
        gameWindow.draw(leaderboardBttn);
        gameWindow.display();

        if (requestFocus)
        {
            gameWindow.requestFocus();
            requestFocus = false;
        }
    }

    return 0;
}