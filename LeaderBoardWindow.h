#pragma once

#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iomanip> // Used for output formatting (setw, setfill).

#include <SFML/Graphics.hpp>

using namespace std;

struct Record
{
    string name;
    int time;
    string fmtTime;
};

class LeaderboardWindow
{
private:
    int width;
    int height;
    sf::Font font;
    sf::RenderWindow leaderboardWindow;
    sf::Text leaderboardText;
    sf::Text playersText;
    int lastRecord;

    void setText(sf::Text &text, float x, float y)
    {
        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
        text.setPosition(sf::Vector2f(x, y));
    }

public:
    LeaderboardWindow(int width, int height) : leaderboardWindow(sf::VideoMode(width, height), "Leaderboard", sf::Style::Close)
    {
        this->width = width;
        this->height = height;

        lastRecord = -1;

        leaderboardWindow.setVisible(false);
    }

    void show()
    {
        font.loadFromFile("files/font.ttf");

        // Initialize the leaderboard text
        leaderboardText.setFont(font);
        leaderboardText.setString("LEADERBOARD");
        leaderboardText.setCharacterSize(20);
        leaderboardText.setStyle(sf::Text::Bold | sf::Text::Underlined);
        leaderboardText.setFillColor(sf::Color::White);
        setText(leaderboardText, width / 2, height / 2 - 120);

        // Get each player infromation
        ifstream file("files/leaderboard.txt");
        if (!file.is_open()) {
            // Create the file if it doesn't exist yet so we don't crash.
            ofstream create("files/leaderboard.txt");
            create.close();
            file.open("files/leaderboard.txt");
        }

        if (!file.is_open())
        {
            throw runtime_error("Unable to open file.");
        }

        vector<Record> playerRecords;
        string line;
        while (getline(file, line))
        {
            istringstream ss(line);
            string time, name;
            getline(ss, time, ',');
            getline(ss, name);

            Record playerRecord;
            playerRecord.fmtTime = time;
            playerRecord.name = name;

            playerRecords.push_back(playerRecord);
        }
        file.close();

        string playerInfo = "";
        for (size_t i = 0; i < playerRecords.size(); i++)
        {
           playerInfo += to_string(i + 1) + ".\t" + playerRecords[i].fmtTime + "\t" +
              playerRecords[i].name + (static_cast<int>(i) == lastRecord ? "*" : "") + "\n\n";
        }

        playersText.setFont(font);
        playersText.setString(playerInfo);
        playersText.setCharacterSize(18);
        playersText.setStyle(sf::Text::Bold);
        playersText.setFillColor(sf::Color::White);
        setText(playersText, width / 2, height / 2 + 20);

        leaderboardWindow.setVisible(true);
        leaderboardWindow.clear(sf::Color::Blue);
        leaderboardWindow.draw(playersText);
        leaderboardWindow.draw(leaderboardText);
        leaderboardWindow.display();
    }

    bool pollCloseEvent(sf::Event &event)
    {
        leaderboardWindow.pollEvent(event);

        if (event.type == sf::Event::Closed)
        {
            leaderboardWindow.setVisible(false);
            return true;
        }

        return false;
    }

    void newPlayerData(string userName, int timeInSecs)
    {
        vector<Record> records;

        // Read file with players infromation and added to my vector of records
        ifstream inputFile("files/leaderboard.txt");
        if (!inputFile.is_open()) {
            // Create empty leaderboard file if missing
            ofstream create("files/leaderboard.txt");
            create.close();
            inputFile.open("files/leaderboard.txt");
        }


        if (!inputFile.is_open())
        {
            throw runtime_error("Unable to open file.");
        }

        string line;
        while (getline(inputFile, line))
        {
            istringstream ss(line);
            string time, name;
            getline(ss, time, ',');
            getline(ss, name);

            istringstream ms(line);
            string min, sec;
            getline(ms, min, ':');
            getline(ms, sec);

            int totalSeconds = stoi(min) * 60 + stoi(sec);

            Record oldRecord;
            oldRecord.name = name;
            oldRecord.time = totalSeconds;

            records.push_back(oldRecord);
        }
        inputFile.close();

        Record record;
        record.name = userName;
        record.time = timeInSecs;

        lastRecord = -1;
        bool inserted = false;
        for (size_t i = 0; i < records.size(); i++)
        {
            if (records[i].time > timeInSecs)
            {
                records.insert(records.begin() + i, record);
                inserted = true;
                lastRecord = static_cast<int>(i);
                break;
            }
        }

        if (!inserted)
        {
            records.push_back(record);
        }

        if (records.size() > 5)
        {
            records.pop_back();
        }

        ofstream file("files/leaderboard.txt");

        if (!file.is_open())
        {
            throw runtime_error("Unable to open file");
        }

        for (size_t i = 0; i < records.size(); i++)
        {

            int min = records[i].time / 60;
            int sec = records[i].time % 60;

            string minStr = to_string(min);
            string secStr = to_string(sec);

            file << setw(2) << setfill('0') << minStr << ":" << setw(2) << setfill('0') << secStr << "," << records[i].name << endl;
        }

        file.close();
    }

    void resetLastRecord()
    {
        lastRecord = -1;
    }
};
