#pragma once
#include <iomanip>
#include <fstream>
#include <sstream>
#include "menu.h"
#include "level.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
using namespace sf;
using namespace std;
class Game {
private:
    RenderWindow window;
    Menu menu;
    Level* chosenLevel;
    int screenWidth;
    int screenHeight;
    bool inMenu;
    float musicVol;
    float soundVol;
    bool isMuted;
    bool useDiffMusic = false;
    Music bgMusic;
    Texture playerTexture;
    int lives = 3;
    int hp = 3;
    Text livesText;
    Text hpText;
    Font font;
    string playerName;

    //
    Clock gameTimer;

    string formatTime(float seconds) {
        int mins = static_cast<int>(seconds) / 60;
        int secs = static_cast<int>(seconds) % 60;

        stringstream ss;
        ss << mins << ":" << setfill('0') << setw(2) << secs;
        return ss.str();
    }

public:
    Game() : screenWidth(1200), screenHeight(900), inMenu(true), chosenLevel(nullptr),
        musicVol(50.0f), soundVol(100.0f), isMuted(false) {
        window.create(VideoMode(screenWidth, screenHeight), "Sonic the Hedgehog-OOP", Style::Close);
        window.setVerticalSyncEnabled(true);
        window.setFramerateLimit(60);

    }

    ~Game() {}
    //new
    void promptPlayerName() {
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) {
            cout << "Failed to load font for name prompt\n";
            return;
        }
        Text prompt("Enter your name:", font, 50);
        prompt.setFillColor(Color::White);
        prompt.setPosition(300, 300);
        Text input("", font, 40);
        input.setFillColor(Color::Yellow);
        input.setPosition(300, 400);
        string inputStr;
        bool done = false;
        while (!done && window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                    return;
                }
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode == '\b') {
                        if (!inputStr.empty())
                            inputStr.pop_back();
                    }
                    else if (event.text.unicode == '\r' || event.text.unicode == '\n') {
                        if (!inputStr.empty()) {
                            playerName = inputStr;
                            done = true;
                        }
                    }
                    else if (inputStr.size() < 15 && event.text.unicode < 128) {
                        inputStr += static_cast<char>(event.text.unicode);
                    }
                    input.setString(inputStr);
                }
            }
            window.clear(Color::Black);
            window.draw(prompt);
            window.draw(input);
            window.display();
        }
    }

    //
    void showLevelSelection() {
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) {
            cout << "Failed to load font\n";
            return;
        }
        Text title("Select Level", font, 65);
        title.setFillColor(Color::White);
        title.setPosition(screenWidth / 2 - title.getLocalBounds().width / 2, 100);
        const int numLevels = 4;
        Text levelOptions[numLevels];
        string levelNames[numLevels];
        levelNames[0] = "Level 1";
        levelNames[1] = "Level 2";
        levelNames[2] = "Level 3";
        levelNames[3] = "Boss Level";
        for (int i = 0; i < numLevels; i++) {
            levelOptions[i].setFont(font);
            levelOptions[i].setString(levelNames[i]);
            levelOptions[i].setCharacterSize(45);
            float optionX = screenWidth / 2 - 100;
            float optionY = 250 + i * 100;
            levelOptions[i].setPosition(optionX, optionY);
        }
        int selectedLevel = 0;
        bool levelSelected = false;
        Texture bgTexture;
        Sprite bgSprite;
        if (!bgTexture.loadFromFile("Data/menubg.jpeg")) {
            cout << "Failed to load background texture, creating solid color\n";
            bgTexture.create(screenWidth, screenHeight);
            Image bgImage;
            bgImage.create(screenWidth, screenHeight, Color(0, 0, 50, 255));
            bgTexture.update(bgImage);
        }
        bgSprite.setTexture(bgTexture);

        float scaleX = (float)screenWidth / bgTexture.getSize().x;
        float scaleY = (float)screenHeight / bgTexture.getSize().y;
        bgSprite.setScale(scaleX, scaleY);
        Text instructions("Use UP / DOWN arrows to select, and ENTER to confirm", font, 20);
        instructions.setFillColor(Color::White);
        instructions.setPosition(screenWidth / 2 - instructions.getLocalBounds().width / 2, screenHeight - 50);
        Text characterText("Character: ", font, 25);
        characterText.setFillColor(Color::White);
        characterText.setPosition(50, screenHeight - 100);
        Text descriptionTitle("Level Description:", font, 25);
        descriptionTitle.setFillColor(Color::Yellow);
        descriptionTitle.setPosition(screenWidth - 400, 250);
        Text descriptionText("", font, 20);
        descriptionText.setFillColor(Color::White);
        descriptionText.setPosition(screenWidth - 400, 290);

        string descriptions[numLevels];
        descriptions[0] = "Green Hill Zone: The classic\nstarting level with rings and\nbasic enemies";
        descriptions[1] = "Ice Cap Zone: Slippery terrain\nand challenging jumps await";
        descriptions[2] = "Chemical Plant Zone: Toxic\nwaste and moving platforms\nmake this level tricky";
        descriptions[3] = "Final Zone: Face Dr. Robotnik\nin an epic boss battle.";

        while (!levelSelected && window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                    return;
                }
                if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Up && selectedLevel > 0) {
                        selectedLevel--;
                    }
                    else if (event.key.code == Keyboard::Down && selectedLevel < numLevels - 1) {
                        selectedLevel++;
                    }
                    else if (event.key.code == Keyboard::Enter) {
                        levelSelected = true;
                    }
                    else if (event.key.code == Keyboard::Escape) {
                        inMenu = true;//goes ack to menu
                        return;
                    }
                }
            }
            for (int i = 0; i < numLevels; i++) {
                if (i == selectedLevel) {
                    levelOptions[i].setFillColor(Color::Yellow);
                    string selectedText = "> ";//to show selection
                    selectedText += levelNames[i];
                    selectedText += " <";
                    levelOptions[i].setString(selectedText);
                    descriptionText.setString(descriptions[i]);
                }
                else {
                    levelOptions[i].setFillColor(Color::White);
                    levelOptions[i].setString(levelNames[i]);
                }
                float optionX = screenWidth / 2 - levelOptions[i].getLocalBounds().width / 2;
                float optionY = 250 + i * 100;
                levelOptions[i].setPosition(optionX, optionY);
            }
            window.clear();
            window.draw(bgSprite);
            window.draw(title);
            for (int i = 0; i < numLevels; i++) {
                window.draw(levelOptions[i]);
            }
            window.draw(instructions);
            window.draw(characterText);
            window.draw(descriptionTitle);
            window.draw(descriptionText);
            window.display();
        }
        if (levelSelected) {
            startGame(selectedLevel + 1);
            inMenu = false;
        }
    }


    void run() {
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
            }
            if (inMenu) {
                window.clear();
                menu.draw(window);
                window.display();
                int choice = menu.handleInput(window);

                if (choice == 0) {
                    promptPlayerName(); //gets name
                    showLevelSelection(); //shows level sel screen, not in menu anym
                }
                else if (choice == 1) {
                    showSettings();
                }
                else if (choice == 3) {
                    showScoreboards();
                }
            }
            else {
                if (!chosenLevel) {
                    startGame();
                }
                window.clear();
                chosenLevel->update(1.0f / 60.0f);
                chosenLevel->draw(window);
                window.display();
                if (chosenLevel->shouldReturnToMenu()) {
                    string timeTaken = formatTime(gameTimer.getElapsedTime().asSeconds());
                    gameOover(chosenLevel->getScore(), timeTaken);
                    delete chosenLevel;
                    chosenLevel = nullptr;
                    inMenu = true;
                }
                if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                    if (chosenLevel) delete chosenLevel;
                    chosenLevel = nullptr;
                    inMenu = true;
                }
            }
        }
        if (chosenLevel) {
            delete chosenLevel;
        }
    }
    void gameOover(int finalScore, const string& timeTaken) {
        cout << "Game Over!" << endl;

        ofstream scoreFile("Data/scores.txt", ios::app);
        if (scoreFile.is_open()) {
            scoreFile << playerName << " " << finalScore << " " << timeTaken << "\n";
            scoreFile.close();
            cout << "Score saved!\n";
        }
        else {
            cout << "Unable to open score file!\n";
        }
    }
private:
    void startGame(int startLevel = 1) {
        int levelWidth;
        switch (startLevel) {
        case 2:
            levelWidth = 250;
            break;
        case 3:
            levelWidth = 300;
            break;
        case 4:
            levelWidth = 200;
            break;
        default:
            levelWidth = 200;
        }
        chosenLevel = new Level(levelWidth, 14, 64);
        chosenLevel->setCurrentLevel(startLevel);
        chosenLevel->generateLevel();
        Texture playerTex;
        if (!playerTex.loadFromFile("Data/0right_still.png")) {
            cout << "Failed to load player texture\n";
        }
        else {
            cout << "Texture loaded successfully\n";
        }
        if (playerTexture.loadFromFile("Data/0right_still.png")) {
            chosenLevel->getPlayer()->setSprite(playerTexture, 2.0f, 2.0f);
        }
        gameTimer.restart();
    }
    void showSettings() {
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) {
            cout << "Failed to load font\n";
            return;
        }
        Text title("Settings", font, 65);
        title.setPosition(screenWidth / 2 - 150, 150);
        title.setFillColor(Color::White);

        Text option1;
        Text option2;
        Text option3;
        option1.setFont(font);
        option2.setFont(font);
        option3.setFont(font);
        option1.setCharacterSize(45);
        option2.setCharacterSize(45);
        option3.setCharacterSize(45);
        option1.setPosition(screenWidth / 2 - 150, 325);
        option2.setPosition(screenWidth / 2 - 150, 400);
        option3.setPosition(screenWidth / 2 - 150, 475);

        int selected = 0;
        bool inSettings = true;
        while (inSettings && window.isOpen()) {
            //update opt text
            option1.setString(isMuted ? "Unmute Music" : "Mute Music");
            option2.setString("Change Music");
            option3.setString("Back to Menu");

            //hghlight chosen  lev
            option1.setFillColor(selected == 0 ? Color::Yellow : Color::White);
            option2.setFillColor(selected == 1 ? Color::Yellow : Color::White);
            option3.setFillColor(selected == 2 ? Color::Yellow : Color::White);

            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed)
                    window.close();

                if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Up && selected > 0)
                        selected--;
                    else if (event.key.code == Keyboard::Down && selected < 2)
                        selected++;
                    else if (event.key.code == Keyboard::Enter) {
                        if (selected == 0) {
                            isMuted = !isMuted;
                            bgMusic.setVolume(isMuted ? 0 : musicVol);
                            if (isMuted) bgMusic.pause();
                            else bgMusic.play();


                        }
                        else if (selected == 1) {
                            \
                                bgMusic.stop();  // stops alr playing music
                            useDiffMusic = !useDiffMusic;
                            bool loaded = useDiffMusic ?
                                bgMusic.openFromFile("Data/greenhillmusic.mp3") :
                                bgMusic.openFromFile("Data/labrynth.ogg");
                            if (loaded) {
                                bgMusic.setLoop(true);
                                bgMusic.setVolume(isMuted ? 0 : musicVol);
                                if (!isMuted)
                                    bgMusic.play();
                            }
                            else {
                                cout << "Failed to load alternate music\n";
                            }
                        }

                        else if (selected == 2) {
                            inSettings = false;
                        }
                    }
                }
            }
            window.clear(Color::Black);
            window.draw(title);
            window.draw(option1);
            window.draw(option2);
            window.draw(option3);
            window.display();
        }
    }
    void continueGame();
    void showScoreboards() {
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) {
            cout << "Failed to load font\n";
            return;
        }
        struct Scoress {
            string name;
            int score;
            string time;
        };
        const int maxScores = 10;
        Scoress scores[maxScores];
        int scoreCount = 0;
        ifstream scoreFile("scores.txt");//reading scores

        if (scoreFile.is_open()) {
            string line;
            while (getline(scoreFile, line) && scoreCount < maxScores) {
                stringstream ss(line);
                ss >> scores[scoreCount].name >> scores[scoreCount].score >> scores[scoreCount].time;
                scoreCount++;
            }
            scoreFile.close();
        }
        for (int i = 0; i < scoreCount - 1; i++) {//bubb;e sort in descending score order
            for (int j = 0; j < scoreCount - i - 1; j++) {
                if (scores[j].score < scores[j + 1].score) {
                    Scoress temp = scores[j];
                    scores[j] = scores[j + 1];
                    scores[j + 1] = temp;
                }
            }
        }
        Text title("High Scores", font, 65);
        title.setPosition(screenWidth / 2 - 150, 100);
        title.setFillColor(Color::White);
        Text scoreText[maxScores];
        Text nameTexts[maxScores];
        Text timetext[maxScores];
        Text name("Player", font, 30);
        name.setPosition(250, 200);
        name.setFillColor(Color::Yellow);
        Text scoreHeading("Score", font, 30);
        scoreHeading.setPosition(500, 200);
        scoreHeading.setFillColor(Color::Yellow);

        Text timeheading("Time", font, 30);
        timeheading.setPosition(700, 200);
        timeheading.setFillColor(Color::Yellow);
        for (int i = 0; i < scoreCount; i++) {
            nameTexts[i].setFont(font);
            nameTexts[i].setCharacterSize(25);
            nameTexts[i].setFillColor(Color::White);
            nameTexts[i].setPosition(250, 250 + i * 40);
            nameTexts[i].setString(scores[i].name);

            scoreText[i].setFont(font);
            scoreText[i].setCharacterSize(25);
            scoreText[i].setFillColor(Color::White);
            scoreText[i].setPosition(500, 250 + i * 40);
            scoreText[i].setString(to_string(scores[i].score));

            timetext[i].setFont(font);
            timetext[i].setCharacterSize(25);
            timetext[i].setFillColor(Color::White);
            timetext[i].setPosition(700, 250 + i * 40);
            timetext[i].setString(scores[i].time);
        }

        Text backText("Press Escape to return to menu", font, 30);
        backText.setPosition(screenWidth / 2 - 200, screenHeight - 100);
        backText.setFillColor(Color::White);

        bool inScoreboard = true;
        while (inScoreboard && window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
                if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Escape) {
                        inScoreboard = false;
                    }
                }
            }
            window.clear(Color::Black);
            window.draw(title);
            window.draw(name);
            window.draw(scoreHeading);
            window.draw(timeheading);
            for (int i = 0; i < scoreCount; i++) {
                window.draw(nameTexts[i]);
                window.draw(scoreText[i]);
                window.draw(timetext[i]);
            }
            window.draw(backText);
            window.display();
        }
    }

};