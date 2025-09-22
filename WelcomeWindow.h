#pragma once

#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iomanip> // Used for output formatting (setw, setfill).

#include <SFML/Graphics.hpp>

using namespace std;

class WelcomeWindow
{
private:
    int width;
    int height;
    sf::Font font;
    sf::RenderWindow welcomeWindow;

    string userInput;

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

public:
    WelcomeWindow(int width, int height) : welcomeWindow(sf::VideoMode(width, height), "Minesweeper", sf::Style::Close)
    {
        this->width = width;
        this->height = height;
    }

    void run()
    {
        font.loadFromFile("files/font.ttf");

        sf::Text welcomeText("WELCOME TO MINESWEEPER!", font, 24);
        // Create a text como parameter string, font
        welcomeText.setStyle(sf::Text::Bold | sf::Text::Underlined);
        // se le puede pasar uno o mas styles a set style
        welcomeText.setFillColor(sf::Color::White);
        setText(welcomeText, width / 2, height / 2 - 150);

        sf::Text enterNameText("Enter your name:", font, 20);
        enterNameText.setStyle(sf::Text::Bold);
        enterNameText.setFillColor(sf::Color::White);
        setText(enterNameText, width / 2, height / 2 - 75);

        sf::Text userNameText("", font, 18);
        userNameText.setStyle(sf::Text::Bold);
        userNameText.setFillColor(sf::Color::Yellow);
        setText(userNameText, width / 2, height / 2 - 45);

        // Create the cursor
        sf::Text cursor("|", font, 18);
        cursor.setFillColor(sf::Color::Yellow);
        setText(cursor, width / 2, height / 2 - 45);

        sf::Clock cursorBlinkClock;
        bool cursorVisible = true;

        while (welcomeWindow.isOpen())
        {

            sf::Event event;
            // Event processing: contains the type of the event (mouse moved, key pressed, window closed, ...)

            while (welcomeWindow.pollEvent(event))
            // selecciona el ultimo evento en el queue y si no hay eventos pendientes retorna falso
            {
                if (event.type == sf::Event::Closed)
                {
                    exit(0);
                }

                // Handle text input
                if (event.type == sf::Event::TextEntered)
                {
                    if (isalpha(event.text.unicode) && userInput.length() < 10)
                    { // is alpha chekea que sea una letra incluyendo mayuscula y minuscula
                        char inputChar = (char)(event.text.unicode);
                        if (userInput.empty())
                        {
                            userInput += toupper(inputChar);
                        }
                        else
                        {
                            userInput += tolower(inputChar);
                        }
                        userNameText.setString(userInput);
                    }
                }

                if (event.type == sf::Event::KeyReleased)
                {
                    // lee las teclas del keyboard: delete
                    if (event.key.code == sf::Keyboard::Backspace)
                    {
                        if (!userInput.empty())
                        {
                            userInput.pop_back(); // elimina el ultimo caracter del string
                            userNameText.setString(userInput);
                        }
                    }

                    if (event.key.code == sf::Keyboard::Enter)
                    {
                        if (!userInput.empty())
                        {
                            welcomeWindow.close();
                            // elemina lo que aparece en el background con blanco;
                        }
                    }
                }
            }

            setText(userNameText, width / 2, height / 2 - 45);
            // Update cursor position and blinking

            sf::FloatRect textRect = userNameText.getLocalBounds();
            // Calcula el nuevo rectángulo delimitador basado en el texto actual

            cursor.setPosition(userNameText.getPosition().x + textRect.width / 2, userNameText.getPosition().y);
            // Actualiza la posición del cursor

            if (cursorBlinkClock.getElapsedTime().asSeconds() > 0.5)
            {
                cursorVisible = !cursorVisible;
                cursorBlinkClock.restart();
            }

            // elemina lo que aparece en el background con azul;
            welcomeWindow.clear(sf::Color::Blue);

            // pinta el cursor
            if (cursorVisible)
            {
                welcomeWindow.draw(cursor);
            }
            // pinta el text en el window
            welcomeWindow.draw(welcomeText);
            welcomeWindow.draw(enterNameText);
            welcomeWindow.draw(userNameText);
            welcomeWindow.display();
        }
    }

    string getUserInput()
    {
        return userInput;
    }
};