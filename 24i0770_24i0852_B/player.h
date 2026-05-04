#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

class Player {
protected:
    float x, y;
    float velocityX, velocityY;
    float acceleration;
    float maxSpeed;
    bool onGround;
    Sprite sprite;
    float jumpStrength;
    float gravity;
    float terminalVelocity;
    double hitBoxX, hitBoxY;
    double pHeight, pWidth;
    const float baseWidth = 24.0f;
    const float baseHeight = 35.0f;
    Texture characterTexture;
    Sprite characterSprite;
    int health = 3;
    bool isAlive = true;
    bool fellInPit = false;
    const float jumpAnimSpeed = 0.1f; //time gap bw jump frame
    bool isJumping = false;
    Texture jumpSpriteSheet;  //texture for jump
    IntRect jumpFrame; //current  fram
    int jumpFrameWidth;       // width of each frame in sprite sheet
    int jumpFrameHeight;
    int currentJumpFrame = 0;
    float jumpTimer = 0.0f;
    const float frameTime = 0.1f;
    bool facingRight = true; //
    float visualYOffset = 0.0f;
public:
    Player() : x(100), y(100), velocityX(0), velocityY(0), acceleration(0.1f),//constrctor
        maxSpeed(15.0f), onGround(false), jumpStrength(-23.0f), gravity(1.0f),
        terminalVelocity(30.0f), hitBoxX(0), hitBoxY(0), pHeight(0), pWidth(0) {

    }
    virtual ~Player() = default;

    void takeDamage(int damage) {
        health -= damage;//hp reduced if damage detected
        if (health <= 0) {
        }
    }
    virtual void setVelocityX(float vx) { //setter
        velocityX = vx;
    }
    virtual void setVelocityY(float vx) {
        velocityY = vx;
    }
    float getVelocityX() const { //getter
        return velocityX;
    }
    bool checkPitCollision(char** lvl, int width, int height, int cellSize) {
        if (y > height * cellSize) {//checkin if player is bellow the level size (fell in pit)
            fellInPit = true;
            return true;
        }
        int feetRow = static_cast<int>((y + hitBoxY + pHeight) / cellSize);//if player is standing on pit
        int leftCol = static_cast<int>((x + hitBoxX) / cellSize);
        int rightCol = static_cast<int>((x + hitBoxX + pWidth) / cellSize);

        if (feetRow >= 0 && feetRow < height) {// if standing on pit then fell
            for (int col = leftCol; col <= rightCol; col++) {
                if (col >= 0 && col < width) {
                    if (lvl[feetRow][col] == 'p') {
                        fellInPit = true;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool isInPit() const {
        return fellInPit;
    }
    bool isPlayerAlive() const {
        return isAlive;
    }
    void respawn() {
        fellInPit = false;
        isAlive = true;
        setPosition(100, 100);
    }
    virtual void update(char** lvl, int width, int height, int cellSize) {//virtual so can be overriden
        if (y < 0) {//if player escapes screen, should come bacl
            y = 0;
            velocityY = 0;
        }
        if (!isAlive) return;
        checkIfShouldFall(lvl, width, height, cellSize);
        if (!onGround) {//gravity to bring player down 
            velocityY += gravity;
            if (velocityY > terminalVelocity) velocityY = 1.2 * terminalVelocity;
        }
        x += velocityX;//movement
        y += velocityY;

        handleCollisions(lvl, width, height, cellSize);//checks if collided
    }
    void checkIfShouldFall(char** lvl, int width, int height, int cellSize) {
        if (onGround && velocityY >= 0) { // only check if supposedly on ground
            float checkY = y + hitBoxY + pHeight + 1; // check below feet
            int tileY = static_cast<int>(checkY / cellSize);

            int tileLeft = static_cast<int>((x + hitBoxX) / cellSize);//checking across player
            int tileMid = static_cast<int>((x + hitBoxX + pWidth / 2) / cellSize);
            int tileRight = static_cast<int>((x + hitBoxX + pWidth) / cellSize);

            bool hasGround = false;
            if (tileY < height) {
                auto isSolid = [](char t) { return t == 'w' || t == 'h' || t == 'b'; };

                if ((tileLeft >= 0 && isSolid(lvl[tileY][tileLeft])) ||
                    (tileRight < width && isSolid(lvl[tileY][tileRight])) ||
                    (tileMid >= 0 && tileMid < width && isSolid(lvl[tileY][tileMid]))) {
                    hasGround = true;
                }
            }

            if (!hasGround) {
                onGround = false; // player falling
            }
        }
    }
    void handleCollisions(char** lvl, int width, int height, int cellSize) {
        //checking coordintes of coll
        int rowBelow = static_cast<int>((y + hitBoxY + pHeight) / cellSize);
        int colLeft = static_cast<int>((x + hitBoxX) / cellSize);
        int colRight = static_cast<int>((x + hitBoxX + pWidth) / cellSize);
        int rowMid = static_cast<int>((y + hitBoxY + pHeight / 2) / cellSize);

        //ckecking if player is below lvl
        if (rowBelow >= height) {
            fellInPit = true;
            isAlive = false;
            return;
        }
        //floor collision
        if (velocityY > 0) {
            bool onSolidGround = false;
            bool inPit = false;
            for (int col = colLeft; col <= colRight; col++) {
                if (col >= 0 && col < width) {
                    char tileBelow = lvl[rowBelow][col];
                    if (tileBelow == 'w' || tileBelow == 'h' || tileBelow == 'b') {
                        onSolidGround = true;
                    }
                    else if (tileBelow == 'p') {
                        inPit = true;
                    }
                }
            }

            if (onSolidGround) {
                y = rowBelow * cellSize - (pHeight + hitBoxY);
                velocityY = 0;
                onGround = true;
            }
            else if (inPit) {
                fellInPit = true;
                isAlive = false;
                return;
            }
        }
        //horizomtal coll
        if (velocityX > 0) { //move right
            if (colRight >= 0 && colRight < width) {
                char rightTile = lvl[rowMid][colRight];
                if (rightTile == 'w' || rightTile == 'h' || rightTile == 'b') {
                    x = colRight * cellSize - (hitBoxX + pWidth);
                    velocityX = 0;
                }
            }
        }
        else if (velocityX < 0) { //left
            if (colLeft >= 0 && colLeft < width) {
                char leftTile = lvl[rowMid][colLeft];
                if (leftTile == 'w' || leftTile == 'h' || leftTile == 'b') {
                    x = (colLeft + 1) * cellSize - hitBoxX;
                    velocityX = 0;
                }
            }
        }
    }
    virtual void handleInput() {
    }
    void jump() {
        velocityY = jumpStrength;
        onGround = false;
    }
    void move() {
        //movement left or right with acceleration
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            velocityX += acceleration;
            if (velocityX > maxSpeed) velocityX = maxSpeed;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Left)) {
            velocityX -= acceleration;
            if (velocityX < -maxSpeed) velocityX = -maxSpeed;
        }
        else {//decelartion when no key prssed
            if (velocityX > 0) {
                velocityX -= acceleration;
                if (velocityX < 0) velocityX = 0;
            }
            else if (velocityX < 0) {
                velocityX += acceleration;
                if (velocityX > 0) velocityX = 0;
            }
        }
    }
    virtual void loadJumpTextures() = 0;
    bool getisjumping() {
        return isJumping;
    }
    void startJump() {
        if (!isJumping) {
            isJumping = true;
            currentJumpFrame = 0;
            jumpTimer = 0.1f;
        }
    }
    void updateJumpAnimation(float time_change) {
        if (!isJumping) return;

        jumpTimer += time_change;
        if (jumpTimer >= frameTime) {
            jumpTimer = 0.0f;
            currentJumpFrame = (currentJumpFrame + 1) % 6;
        }
    }
    void endJump() {
        isJumping = false;
    }
    //getters
    void setVisualYOffset(float offset) { visualYOffset = offset; }
    float getVisualYOffset() const { return visualYOffset; }
    float& getY() { return y; }
    float& getX() { return x; }
    float& getVelocityY() { return velocityY; }
    bool& getOnGround() { return onGround; }
    float getGravity() const { return gravity; }
    float getTerminalVelocity() const { return terminalVelocity; }
    float getHitBoxY() const { return hitBoxY; }
    float getHeight() const { return pHeight; }
    float getWidth() const { return pWidth; }
    float getHitBoxX() const { return hitBoxX; }
    //setters
    void setSprite(const Texture& tex, float scaleX, float scaleY) {
        sprite.setTexture(tex);
        sprite.setScale(scaleX, scaleY);

        pWidth = baseWidth * scaleX;
        pHeight = baseHeight * scaleY;
        hitBoxX = 8 * scaleX;
        hitBoxY = 5 * scaleY;

        sprite.setOrigin(0, pHeight - (35.0f * scaleY)); //adjusts sprite to where sonic height starts
    }
    void setPosition(float px, float py) {
        x = px;//setting pos to given coor
        y = py;

        sprite.setPosition(x, y - 10);
    }
    void setX(float newX) { x = newX; }
    void setGravity(float g) { gravity = g; }
    void setFriction(float f) { acceleration = f; }
    bool getOnGround() const { return onGround; }
    void setOnGround(bool value) { onGround = value; }
    virtual bool loadTexture(const string& path) {
        if (!characterTexture.loadFromFile(path)) return false;
        characterSprite.setTexture(characterTexture);
        characterSprite.setScale(2.5f, 2.5f);
        return true;
    }
    virtual void draw(RenderWindow& window, float offset_x) {
        Sprite currentSprite;
        float originY = pHeight - (35.0f * 2.5f) - 2;
        if (isJumping) {
            currentSprite.setTexture(jumpSpriteSheet);
            currentSprite.setTextureRect(jumpFrame);
        }
        else {
            currentSprite.setTexture(characterTexture);
        }
        float renderY = y + visualYOffset;
        currentSprite.setPosition(x - offset_x, renderY);
        currentSprite.setScale(facingRight ? 2.5f : -2.5f, 2.5f);
        currentSprite.setOrigin(0, pHeight - (35.0f * 2.5f));
        window.draw(currentSprite);
    }

    Sprite& getSprite() { return characterSprite; }
    void setFacingRight(bool right) {
        facingRight = right;
    }
    bool getFacingRight() const {
        return facingRight;
    }
};

class Sonic : public Player {
public:
    Sonic() {//sonic data
        maxSpeed = 18.0f;
        jumpStrength = -23.0f;
        if (!loadTexture("Data/0right_still.png")) {
            cout << "Failed to load Sonic texture\n";
        }
        setSprite(characterTexture, 2.5f, 2.5f);
        loadJumpTextures();
        setVisualYOffset(-60.0f);
    }
    void handleInput() override {
        move();
        if (Keyboard::isKeyPressed(Keyboard::Up) && onGround) {
            startJump();
            jump();
        }
    }
    void loadJumpTextures() override {
        if (!jumpSpriteSheet.loadFromFile("Data/0upR.png")) {
            cout << "Failed to load Sonic jump sprite sheet\n";
            return;
        }
        jumpFrameWidth = 35;
        jumpFrameHeight = 35;
        jumpFrame = IntRect(0, 0, jumpFrameWidth, jumpFrameHeight);
    }
};

class Tails : public Player {
private:
    Clock flyTimer;
    const float maxFlyTime = 7.0f; // 7 seconds
    bool isFlying = false;
public:
    Tails() {
        maxSpeed = 10.0f;
        jumpStrength = -20.0f;
        gravity = 0.8;
        setVisualYOffset(0.0f);

        if (loadTexture("Data/tails.png")) {
            cout << "texture loaded succesfully" << endl;
        }
        else {
            cout << "Failed to load Tails texture\n";
        }
        setSprite(characterTexture, 2.5f, 2.5f);
        loadJumpTextures();
    }

    void handleInput() override {
        move();  // Common movement code

        if (Keyboard::isKeyPressed(Keyboard::Up)) {
            if (onGround) {
                startJump();
                jump();
            }
            else if (flyTimer.getElapsedTime().asSeconds() < maxFlyTime) {
                // Flying logic
                velocityY -= 0.8f;
                isFlying = true;
            }
        }
        else {
            isFlying = false;
            if (onGround) {
                flyTimer.restart(); // Reset timer when on ground
            }
        }
    }
    void loadJumpTextures() override {
        if (!jumpSpriteSheet.loadFromFile("Data/jump.png")) {
            cout << "Failed to load Tails jump sprite sheet\n";
            return;
        }
        jumpFrameWidth = 35;  // Set according to your sprite sheet
        jumpFrameHeight = 35;
        jumpFrame = IntRect(0, 0, jumpFrameWidth, jumpFrameHeight);
    }
    void update(char** lvl, int width, int height, int cellSize) override {
        Player::update(lvl, width, height, cellSize);

        // Reset fly timer when on ground
        if (onGround) {
            flyTimer.restart();
        }
    }
};

class Knuckles : public Player {
public:
    Knuckles() {
        maxSpeed = 12.0f;
        jumpStrength = -20.0f;
        setVisualYOffset(0.0f);

        if (loadTexture("Data/knuckles.png")) {
            cout << "texture loaded succesfully" << endl;
        }
        else {
            cout << "Failed to load Tails texture\n";
        }
        setSprite(characterTexture, 2.5f, 2.5f);
        loadJumpTextures();
    }

    void handleInput() override {
        move();
        if (Keyboard::isKeyPressed(Keyboard::Up) && onGround) {
            startJump();
            jump();
        }
    }
    void loadJumpTextures() override {
        if (!jumpSpriteSheet.loadFromFile("Data/knucjump.png")) {
            cout << "Failed to load Knuckles jump sprite sheet\n";
            return;
        }
        jumpFrameWidth = 35;
        jumpFrameHeight = 35;
        jumpFrame = IntRect(0, 0, jumpFrameWidth, jumpFrameHeight);
    }
};




