#pragma once

#include <iostream>
#include "player.h"

#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;
class Menu {
private:
    Texture bgTexture;
    Sprite bgSprite;
    Font font;
    Text menuItems[4];
    int selectedItemIndex;
    Text titleText;
    Font titleFont;
public:
    Menu() : selectedItemIndex(0) {
        // Load background
        if (!bgTexture.loadFromFile("Data/settingsbg.jpeg")) {
            cout << "Failed to load menu background\n";
        }
        bgSprite.setTexture(bgTexture);
        bgSprite.setScale(2.2f, 2.2f);  // No scaling needed
        bgSprite.setPosition(0, 0);     // Top-left corner

        //bgSprite.setScale(900, 600);


        // Load font
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) {
            cout << "Failed to load menu font\n";
        }
        // Load special font for title (optional)
        if (!titleFont.loadFromFile("Data/font1.ttf")) {
            titleFont = font; // Fallback to regular font
        }

        titleText.setFont(titleFont);
        titleText.setString("SONIC THE HEDGEHOG");
        titleText.setCharacterSize(100); // Large size
        titleText.setFillColor(Color(255, 215, 0)); // Gold color
        titleText.setStyle(Text::Bold);

        titleText.setOutlineColor(Color::Black);
        titleText.setOutlineThickness(3.5f);
        titleText.setPosition(100, 100);

        // Set up menu items
        string items[] = { "Start Game", "Settings", "Continue Game", "Scoreboards" };
        for (int i = 0; i < 4; i++) {
            menuItems[i].setFont(font);
            menuItems[i].setString(items[i]);
            menuItems[i].setCharacterSize(40);
            menuItems[i].setPosition(400, 300 + i * 80);

            if (i == 0) {
                menuItems[i].setFillColor(Color::Red); // Selected item
            }
            else {
                menuItems[i].setFillColor(Color::White);
            }
        }
    }
    void draw(RenderWindow& window) {
        window.draw(bgSprite);
        window.draw(titleText); 
        for (int i = 0; i < 4; i++) {
            window.draw(menuItems[i]);
        }
    }    
    void moveUp() {
        if (selectedItemIndex - 1 >= 0) {
            menuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex--;
            menuItems[selectedItemIndex].setFillColor(Color::Red);
        }
    }

    void moveDown() {
        if (selectedItemIndex + 1 < 4) {
            menuItems[selectedItemIndex].setFillColor(Color::White);
            selectedItemIndex++;
            menuItems[selectedItemIndex].setFillColor(Color::Red);
        }
    }

    int handleInput(RenderWindow& window) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return -1;
            }

            if (event.type == Event::KeyPressed) {
                switch (event.key.code) {
                case Keyboard::Up:
                    moveUp();
                    break;
                case Keyboard::Down:
                    moveDown();
                    break;
                case Keyboard::Enter:
                    return selectedItemIndex; // Return selected option
                case Keyboard::Escape:
                    return -1; // Close game
                default:
                    break;
                }
            }
        }
        return -2; // No selection made yet
    }
    int getSelectedItem() const { return selectedItemIndex; }

};
