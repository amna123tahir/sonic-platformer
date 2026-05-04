#pragma once
#include <iostream>
#include "player.h"
#include "enemies.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
using namespace std;
using namespace sf;

class Level {
private:
    static const int screenWidth = 1200;
    static const int screenHeight = 900;
    char** lvl;
    int width, height;
    int cellSize;
    float offsetX;
    Sprite wallSprite1, wallSprite2, wallSprite3, ringSprite, spikeSprite, greenbgSprite;
    Texture wallTex1, wallTex2, wallTex3, ringTex, spikeTex, greenbgTex;
    int score;
    Music levelMusic;
    Font font;
    Text scoreText;
    Clock ringClock;
    int currentRingFrame;
    float ringAnimationTimer;
    int hp = 3;
    int lives = 1;
    bool invulnerable = false;
    float invulnTimer = 0.0f;
    const float invulnDuration = 2.0f;
    Text hpText;
    Text livesText;
    bool isHit = false;
    float hitAnimationTimer = 0.0f;
    const float hitAnimationDuration = 0.5f;
    CircleShape hitEffect;
    SoundBuffer hitSoundBuffer;
    Sound hitSound;
    bool isGameOver = false;
    Text gameOverText;
    Text restartText;
    Clock gameOverClock;
    float gameOverDelay = 1.0f;
    bool m_requestMenuReturn = false;
    static const int maxEnemies = 4;
    Enemy* enemies[maxEnemies];
    int activeEnemies = 0;
    int currentLevel = 1;
    const int totalLevels = 4;
    Text levelText;
    int ringsInLevel = 0;
    int ringsCollected = 0;
    bool levelComplete = false;
    Clock levelCompleteTimer;
    const float levelCompleteDelay = 2.0f; // 2 seconds delay before next level
    Text levelCompleteText;
    Texture levelCompleteBgTex;
    Sprite levelCompleteBg;
    Text pressEnterText;
    bool showingLevelComplete = false;
    Texture bgTex1, bgTex2, bgTex3, bgTex4;  // Store both background textures
    Sprite bgSprite;         // Single sprite we'll switch textures on
    int currentBg = 1;
    Texture blackBoxTex;
    Sprite blackBoxSprite;
    const char pitChar = 'p';
    static const char crystal = 'c';
    Texture crystalTex;
    Sprite crystalSprite;
    Texture sonicTex, tailsTex, knucklesTex;
    CrabMeat* crabMeats[3]; // 3 crabs as requested
    Projectile* activeProjectiles[20]; // Pool of projectiles
    int projectileCount = 0;
    static const int maxBats = 3;
    BatBrain* bats[maxBats];      // Array of BatBrain pointers
    int activeBats = 0;
    static const int maxMoto = 3;
    MotoBug* motoBugs[maxMoto];
    int activeMotoBugs = 0;
    static const int maxBeebot = 2;
    BeeBot* beeBots[maxBeebot];
    int activeBeeBots = 0;
    static const int followBufferSize = 60;
    float followPositionsX[followBufferSize];
    float followPositionsY[followBufferSize];
    int followIndex = 0;
    Clock switchCooldownClock;
    const float switchCooldownTime = 0.5f;
    bool canSwitchCharacter = true;
    Texture iceBlockTex, iceBlock2Tex, iceBlock3Tex;
    Sprite iceBlockSprite, iceBlock2Sprite, iceBlock3Sprite;
    Texture greenblock1Tex, greenblock2Tex;
    Sprite greenblock1Sprite, greenblock2Sprite;
    Stinger* stinger;
    bool stingerActive;
    Texture stingerTexture;
protected:
    Player* characters[3];
    Player* player;
    int currentCharacterIndex;
    bool canSwitch = 1;

public:
    Level(int w, int h, int cs) : width(w), height(h), cellSize(cs), offsetX(0), score(0),
        currentRingFrame(0), ringAnimationTimer(0), hp(3), lives(1), canSwitchCharacter(true) {
        lvl = new char* [height];
        for (int i = 0; i < height; i++) {
            lvl[i] = new char[width] {'\0'};
        }
        // players
        characters[0] = new Sonic();
        characters[1] = new Tails();
        characters[2] = new Knuckles();
        // crabmeat
        crabMeats[0] = new CrabMeat(300, 700, 150);
        crabMeats[1] = new CrabMeat(2500, 700, 200);
        crabMeats[2] = new CrabMeat(7600, 700, 180);
        // motobug
        motoBugs[0] = new MotoBug(2800, 700, 200);
        motoBugs[1] = new MotoBug(5300, 700, 180);
        motoBugs[2] = new MotoBug(7000, 700, 150);
        activeMotoBugs = 3;
        // batbrain
        bats[0] = new BatBrain(900, 400);
        bats[1] = new BatBrain(1800, 350);
        bats[2] = new BatBrain(2600, 300);
        activeBats = 3;
        // beebot 
        beeBots[0] = new BeeBot(2500, 300, 500);
        beeBots[1] = new BeeBot(4500, 400, 400);
        activeBeeBots = 2;
        // stinger
        stinger = nullptr;
        stingerActive = false;

        player = characters[0];
        currentCharacterIndex = 0;
        loadTextures();
        generateLevel();
        for (int i = 0; i < 20; i++) {
            activeProjectiles[i] = new Projectile();
        }
        hpText.setFont(font);
        hpText.setCharacterSize(32);
        hpText.setFillColor(Color::Red);
        hpText.setPosition(screenWidth - 200, 10);

        livesText.setFont(font);
        livesText.setCharacterSize(32);
        livesText.setFillColor(Color::Green);
        livesText.setPosition(screenWidth - 400, 10);
        hitEffect.setRadius(30.f);
        hitEffect.setFillColor(Color(255, 0, 0, 150));
        hitEffect.setOrigin(30.f, 30.f);
        if (!hitSoundBuffer.loadFromFile("Data/Jump.wav")) {
            cout << "Failed to load hit sound\n";
        }
        hitSound.setBuffer(hitSoundBuffer);

        gameOverText.setFont(font);
        gameOverText.setString("DEAD\nGAME OVER");
        gameOverText.setCharacterSize(90);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setPosition(screenWidth / 2 - 250, screenHeight / 2 - 100);

        restartText.setFont(font);
        restartText.setString("Press ESCAPE to return to menu");
        restartText.setCharacterSize(40);
        restartText.setFillColor(Color::White);
        restartText.setPosition(screenWidth / 2 - 300,  screenHeight / 2 - 150);
        levelText.setFont(font);
        levelText.setCharacterSize(32);
        levelText.setFillColor(Color::Cyan);
        levelText.setPosition(screenWidth / 2 - 50, 10);

        levelCompleteText.setFont(font);
        levelCompleteText.setString("LEVEL COMPLETE!");
        levelCompleteText.setCharacterSize(60);
        levelCompleteText.setFillColor(Color::Yellow);
        levelCompleteText.setPosition(screenWidth / 2 - 250,screenHeight / 2 - 50);
        if (!levelCompleteBgTex.loadFromFile("Data/levelcompletebg.jpeg")) {
            cout << "Failed to load level complete background\n";
            levelCompleteBgTex.create(800, 600);
            Image tempImg;
            tempImg.create(800, 600, Color(0, 0, 100, 200));
            levelCompleteBgTex.update(tempImg);
        }

        levelCompleteBg.setTexture(levelCompleteBgTex);
        levelCompleteBg.setPosition(screenWidth, screenHeight / 2 - 300);
        pressEnterText.setFont(font);
        pressEnterText.setString("Press ENTER to continue");
        pressEnterText.setCharacterSize(40);
        pressEnterText.setFillColor(Color::White);
        pressEnterText.setPosition(screenWidth / 2 - 250,screenHeight / 2 + 200);
        if (!blackBoxTex.loadFromFile("Data/blackbox.png")) {
            cout << "Failed to load black_box.png\n";
            blackBoxTex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color::Black);
            blackBoxTex.update(tempImg);
        }
        blackBoxSprite.setTexture(blackBoxTex);

        for (int i = 0; i < maxEnemies; i++) {
            enemies[i] = nullptr;
        }
        for (int i = 0; i < followBufferSize; i++) {
            followPositionsX[i] = 100;
            followPositionsY[i] = 100;
        }

    }

    // destructor destroys players and enemies
    ~Level() {
        for (int i = 0; i < height; i++) delete[] lvl[i];
        delete[] lvl;
        delete player;

        for (int i = 0; i < maxBats; i++) {
            if (bats[i] != nullptr) {
                delete bats[i];
            }
        }
        for (int i = 0; i < maxMoto; i++) {
            delete motoBugs[i];
        }
        for (int i = 0; i < 3; i++) {
            if (crabMeats[i] != nullptr) {
                delete crabMeats[i];
            }
        }
        for (int i = 0; i < maxBeebot; i++) {
            delete beeBots[i];
        }
        if (stinger) delete stinger;
    }

    void updateFollowPositions() {
        followPositionsX[followIndex] = player->getX();//player active rn
        followPositionsY[followIndex] = player->getY();
        followIndex = (followIndex + 1) % followBufferSize;//update buffer index

        for (int i = 0; i < 3; i++) {
            if (i != currentCharacterIndex) { //ignore active player
                int followDistance = (i == 0) ? 10 : ((i == 1) ? 20 : 40);
                int followi = (followIndex + followBufferSize - followDistance) % followBufferSize;
                characters[i]->setPosition(followPositionsX[followi], followPositionsY[followi]);
                if (player->getVelocityX() > 0.1f) {
                    characters[i]->setFacingRight(true);
                }
                else if (player->getVelocityX() < -0.1f) {
                    characters[i]->setFacingRight(false);
                }
            }
        }
    }
    void resizeLevel(int newWidth) {
        if (newWidth == width) {
            return;
        }
        int oldWidth = width;//save old w
        width = newWidth;
        char** newLvl = new char* [height];//new lev
        for (int i = 0; i < height; i++) {
            newLvl[i] = new char[width] {'\0'};
            int copyWidth = (oldWidth < width) ? oldWidth : width;//smaller w lev gets copied
            for (int j = 0; j < copyWidth; j++) {
                newLvl[i][j] = lvl[i][j];
            }
            for (int j = copyWidth; j < width; j++) {
                newLvl[i][j] = ' ';
            }
            delete[] lvl[i];
        }
        delete[] lvl;
        lvl = newLvl;

        cout << "Level resize width: " << width << endl;
    }

    Player* getPlayer() {
        return player;
    }
    // loading images and music
    void loadTextures() {
        if (!wallTex1.loadFromFile("Data/brick1.png")) cout << "Failed to load brick1.png\n";
        wallSprite1.setTexture(wallTex1);
        if (!wallTex2.loadFromFile("Data/brick2.png")) cout << "Failed to load brick2.png\n";
        wallSprite2.setTexture(wallTex2);
        if (!wallTex3.loadFromFile("Data/brick3.png")) cout << "Failed to load brick2.png\n";
        wallSprite3.setTexture(wallTex3);
        if (!ringTex.loadFromFile("Data/ring.png")) cout << "Failed to load ring.png\n";
        ringSprite.setTexture(ringTex);
        ringSprite.setScale(3.0f, 3.0f);
        if (!spikeTex.loadFromFile("Data/spike.png")) cout << "Failed to load spike.png\n";
        spikeSprite.setTexture(spikeTex);
        spikeSprite.setScale(1.5f, 1.5f);
        if (!crystalTex.loadFromFile("Data/crystal.png")) {
            cout << "Failed to load crystal.png\n";
            crystalTex.create(32, 32);
            Image tempImg;
            tempImg.create(32, 32, Color::Cyan);
            crystalTex.update(tempImg);
        }
        crystalSprite.setTexture(crystalTex);
        crystalSprite.setScale(0.5f, 0.5f);
        if (!font.loadFromFile("Data/OpenSans-ExtraBold.ttf")) cout << "Failed to load font\n";
        // baclgrounds
        if (!bgTex1.loadFromFile("Data/bg1.png")) {
            cout << "Failed to load bg1.png\n";
            bgTex1.create(screenWidth, screenHeight);
            Image temp; temp.create(screenWidth, screenHeight, Color::Blue);
            bgTex1.update(temp);
        }
        if (!bgTex3.loadFromFile("Data/bg2.png")) {
            cout << "Failed to load bg1.png\n";
            bgTex3.create(screenWidth, screenHeight);
            Image temp; temp.create(screenWidth, screenHeight, Color::Blue);
            bgTex3.update(temp);
        }
        if (!bgTex4.loadFromFile("Data/levelcompletebg.jpeg")) {
            cout << "Failed to load bg1.png\n";
            bgTex4.create(screenWidth, screenHeight);
            Image temp; temp.create(screenWidth, screenHeight, Color::Blue);
            bgTex4.update(temp);
        }
        if (!bgTex2.loadFromFile("Data/icebg.jpg")) {
            cout << "Failed to load bg2.png\n";
            bgTex2.create(screenWidth, screenHeight);
            Image temp; temp.create(screenWidth, screenHeight, Color::Green);
            bgTex2.update(temp);
        }
        bgSprite.setTexture(bgTex1);
        currentBg = 1;
        // iceblock 1 
        if (!iceBlockTex.loadFromFile("Data/iceblock.png")) {
            cout << "Failed to load iceblock.png\n";
            iceBlockTex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color(100, 200, 255, 200));
            iceBlockTex.update(tempImg);
        }
        iceBlockSprite.setTexture(iceBlockTex);
        iceBlockSprite.setScale(1.0f, 1.0f);
        // iceblock 2
        if (!iceBlock2Tex.loadFromFile("Data/iceblock2.png")) {
            cout << "Failed to load iceblock.png\n";
            iceBlock2Tex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color(100, 200, 255, 200));
            iceBlock2Tex.update(tempImg);
        }
        iceBlock2Sprite.setTexture(iceBlock2Tex);
        iceBlock2Sprite.setScale(1.0f, 1.0f);
        // iceblock 3 
        if (!iceBlock3Tex.loadFromFile("Data/iceblock3.png")) {
            cout << "Failed to load iceblock.png\n";
            iceBlock3Tex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color(100, 200, 255, 200));
            iceBlock3Tex.update(tempImg);
        }
        iceBlock3Sprite.setTexture(iceBlock3Tex);
        iceBlock3Sprite.setScale(1.0f, 1.0f);
        // green 3 
        if (!greenblock1Tex.loadFromFile("Data/greenblock1.jpg")) {
            cout << "Failed to load iceblock.png\n";
            greenblock1Tex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color(100, 200, 255, 200));
            greenblock1Tex.update(tempImg);
        }
        greenblock1Sprite.setTexture(greenblock1Tex);
        greenblock1Sprite.setScale(1.0f, 1.0f);
        // mudblock
        if (!greenblock2Tex.loadFromFile("Data/mudblock1.jpg")) {
            cout << "Failed to load iceblock.png\n";
            greenblock2Tex.create(cellSize, cellSize);
            Image tempImg;
            tempImg.create(cellSize, cellSize, Color(100, 200, 255, 200));
            greenblock2Tex.update(tempImg);
        }
       
        greenblock2Sprite.setTexture(greenblock2Tex);
        greenblock2Sprite.setScale(1.0f, 1.0f);
        if (!stingerTexture.loadFromFile("Data/stinger.png")) {
            cout << "Failed to load stinger texture\n";
            // Create fallback texture
            stingerTexture.create(64, 64);
            Image tempImg;
            tempImg.create(64, 64, Color::Magenta);
            stingerTexture.update(tempImg);
        }
        float scaleX = (float)screenWidth / bgTex1.getSize().x;
        float scaleY = (float)screenHeight / bgTex1.getSize().y;
        bgSprite.setScale(scaleX, scaleY);
        scoreText.setFont(font);
        scoreText.setCharacterSize(32);
        scoreText.setFillColor(Color::Yellow);
        scoreText.setPosition(30, 10);

        if (!levelMusic.openFromFile("Data/labrynth.ogg")) cout << "Failed to load music\n";
        levelMusic.setVolume(30);
        levelMusic.play();
        levelMusic.setLoop(true);
    }

    void setLevelBackground(int levelNumber) {
        switch (levelNumber) {
        case 1:
            bgSprite.setTexture(bgTex3);
            break;
        case 2:
            bgSprite.setTexture(bgTex2);
            break;
        case 3:
            bgSprite.setTexture(bgTex1);
            break;
        case 4:
            bgSprite.setTexture(bgTex4);
            break;
        default:
            bgSprite.setTexture(bgTex1);
            break;
        }
        const Texture* currentTex = bgSprite.getTexture();
        float scaleX = (float)screenWidth / currentTex->getSize().x;
        float scaleY = (float)screenHeight / currentTex->getSize().y;
        bgSprite.setScale(scaleX, scaleY);
    }

    void setCurrentLevel(int c) { currentLevel = c; }

    void generateLevel() {
        for (int row = 0; row < height; ++row) {
            for (int col = 0; col < width; ++col) {
                lvl[row][col] = ' ';
            }
        }
        ringsInLevel = 0;
        ringsCollected = 0;
        levelComplete = false;
        switch (currentLevel) {
        case 1:
            ringsInLevel = 105;
            break;
        case 2:
            ringsInLevel = 142;
            lives = 1;
            hp = 3;
            player->setFriction(0.5f);
            player->setGravity(1.0f);
            width = 250;
            break;
        case 3:
            lives = 1;
            hp = 3;
            ringsInLevel = 100;
            player->setFriction(0.1f);
            player->setGravity(0.5f);
            width = 300;
            break;
        case 4:
            lives = 1;
            hp = 3;
            ringsInLevel = 100;
            player->setFriction(0.1f);
            player->setGravity(1.0f);
            width = 200;
        }
        ringsCollected = 0;
        levelComplete = false;

        setLevelBackground(currentLevel);
        if (currentLevel == 4) {
            stinger = new Stinger(); // No position needed - uses internal start position
            stingerActive = true;
        }
        //grounf
        for (int col = 0; col < width; ++col) {
            lvl[height - 1][col] = 'h';
            lvl[height - 2][col] = 'w';
        }
        for (int col = 20; col < width - 5; col += 40) {
            for (int i = 0; i < 5; i++) {
                lvl[height - 1][col + i] = 'p';
                lvl[height - 2][col + i] = 'p';
            }
        }
        //walls
        for (int col = 10; col < width - 1; col += 20) {
            for (int row = height - 4; row < height - 1; ++row) {
                lvl[row - 1][col] = 'w';
            }
        }
        for (int col = 13; col < width - 5; col += 20) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 6][col + i] = 'w';
            }
        }
        for (int col = 25; col < width - 5; col += 30) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 9][col + i] = 'w';
            }
        }
        //left wall
        for (int i = 0; i < height; i++) {
            lvl[i][0] = 'w';
        }

        //right wall
        for (int i = 0; i < height; i++) {
            lvl[i][width - 1] = 'w';
        }

        //hardcoded positions h platform
        for (int col = 19; col < width - 5; col += 20) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 6][col + i] = 'w';
            }
        }
        // tails height
        for (int col = 25; col < width - 5; col += 30) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 9][col + i - 8] = 'w';
            }
        }

        //place rings
        for (int col = 5; col < width - 5; col += 10) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 3][col + i] = 'r';
            }
        }

        //rings above horizontal platforms
        for (int col = 12; col < width - 5; col += 20) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 7][col + 1 + i] = 'r';
            }
        }
        for (int col = 18; col < width - 5; col += 20) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 7][col + i + 1] = 'r';
            }
        }
        for (int col = 24; col < width - 5; col += 30) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 10][col + 1 + i] = 'r';
            }
        }

        //spikes
        for (int col = 13; col < width - 10; col += 10) {
            lvl[height - 3][col + 5] = 's';
        }

        // golden bricks
        for (int col = 13; col < width - 5; col += 20) {
            for (int i = 0; i < 3; ++i) {
                lvl[height - 5][col + i] = 'b';
            }
        }
        for (int col = 12; col < width - 5; col += 20) {
            for (int i = 0; i < 5; ++i) {
                lvl[height - 4][col + i] = 'b';
            }
        }
        for (int col = 11; col < width - 5; col += 20) {
            for (int i = 0; i < 7; ++i) {
                lvl[height - 3][col + i] = 'b';
            }
        }
        // crystal 
        lvl[height - 6][25] = crystal;
        lvl[height - 10][width - 30] = crystal;
        lvl[height - 6][width - 70] = crystal;
        bats[0] = new BatBrain(200, 400);
        bats[1] = new BatBrain(1800, 350);
        bats[2] = new BatBrain(2600, 300);
        activeBats = 3;
    }

    void update(float deltaTime) {
        if (player == nullptr) {
            cerr << "Player is null!" << endl;
            return;
        }
        if (isGameOver) {
            return;
        }
        if (showingLevelComplete) {
            if (Keyboard::isKeyPressed(Keyboard::Enter)) {
                advanceToNextLevel();
                showingLevelComplete = false;
            }
            return;
        }
        if (levelComplete) {
            showingLevelComplete = true;
            levelCompleteTimer.restart();
            return;
        }
        // stinger
        if (stingerActive && stinger) {
            stinger->update(player->getX(), player->getY(), offsetX);

            // Check player jump attacks
            if (player->getVelocityY() < 0 && // Moving upward
                player->getisjumping() &&
                stinger->checkHit(player->getX(), player->getY(),
                    player->getWidth(), player->getHeight())) {
                score += 100;
                // Play hit sound if available
            }

            // Check stinger damage to player
            if (stinger->checkCollision(player->getX(), player->getY(),
                player->getWidth(), player->getHeight()) &&
                !invulnerable) {
                takeDamage();
            }
        }
        // bat brain
        for (int i = 0; i < activeBats; i++) {
            if (bats[i] && bats[i]->getIsActive()) {
                bats[i]->update(player->getX(), player->getY(), offsetX);

                if (bats[i]->checkSpecialCollision(
                    player->getX(),
                    player->getY(),
                    player->getWidth(),
                    player->getHeight(),
                    player->getisjumping()))
                {
                    takeDamage();
                }
            }
        }
        // bee bots 
        for (int i = 0; i < activeBeeBots; i++) {
            if (beeBots[i]->getIsActive()) {
                beeBots[i]->update(player->getX(), player->getY(), offsetX);

                //check stomp
                if (beeBots[i]->checkStomp(
                    player->getX(),
                    player->getY(),
                    player->getWidth(),
                    player->getHeight(),
                    player->getVelocityY()))
                {
                    player->setVelocityY(-15.0f); //bounce
                    score += 100;
                    continue;
                }
                //check projectile collision
                if (beeBots[i]->checkProjectileCollision(
                    player->getX(),
                    player->getY(),
                    player->getWidth(),
                    player->getHeight()) &&
                    !invulnerable)
                {
                    takeDamage();
                }
            }
        }
        for (int i = 0; i < maxMoto; i++) {
            motoBugs[i]->update(player->getX(), player->getY(), offsetX);
        }

        checkMotoBugCollisions();
        // crabmeat
        for (int i = 0; i < 3; i++) {
            crabMeats[i]->update(player->getX(), player->getY(), offsetX);

            //check projectile collisions
            if (crabMeats[i]->checkProjectileCollision(
                player->getX(), player->getY(),
                player->getWidth(), player->getHeight())) {
                player->takeDamage(1);
            }
        }
        checkCrabStomping();
        checkProjectileDamage();
        handlePlayerInput();
        player->updateJumpAnimation(deltaTime);
        player->update(lvl, width, height, cellSize);
        updateWindowOffset();
        updateFollowPositions(); // zayna

        if (!player->isPlayerAlive()) {
            handlePlayerDeath();
        }
        checkSpikeCollisions();
        // animate rings
        ringAnimationTimer += ringClock.restart().asSeconds();
        if (ringAnimationTimer >= 0.15f) {
            currentRingFrame = (currentRingFrame + 1) % 4;
            ringAnimationTimer = 0.0f;
            ringSprite.setTextureRect(IntRect(currentRingFrame * 16, 0, 16, 16));
        }
        //handle invulnerability timer
        if (invulnerable) {
            invulnTimer += deltaTime;
            if (invulnTimer >= invulnDuration) {
                invulnerable = false;
                invulnTimer = 0.1f;
            }
        }
        //check spike coll
        if (!invulnerable) {
            checkSpikeCollision();
        }
        if (isHit) {
            hitAnimationTimer += deltaTime;
            if (hitAnimationTimer >= hitAnimationDuration) {
                isHit = false;
            }
            float progress = hitAnimationTimer / hitAnimationDuration;
            float scale = 1.0f + sin(progress * 3.14f) * 0.5f;
            hitEffect.setScale(scale, scale);
            hitEffect.setFillColor(Color(255, 0, 0, 150 * (1.0f - progress)));
        }
        player->updateJumpAnimation(deltaTime);
        if (player->getOnGround() && player->getisjumping()) {
            player->endJump();
        }
        if (levelComplete) {
            if (levelCompleteTimer.getElapsedTime().asSeconds() > levelCompleteDelay) {
                advanceToNextLevel();
            }
            return;
        }
    }
    void advanceToNextLevel() {
        cleanupLevel();
        if (currentLevel < totalLevels) {
            currentLevel++;
            cout << "Loading Level " << currentLevel << endl;
            generateLevel();
            resetPlayerPosition();
            offsetX = 0;
        }
        else {
            m_requestMenuReturn = true;
        }
    }

    void cleanupLevel() {
        for (int i = 0; i < maxEnemies; i++) {
            if (enemies[i] != nullptr) {
                delete enemies[i];
                enemies[i] = nullptr;
            }
        }
        activeEnemies = 0;
        showingLevelComplete = false;
        levelComplete = false;
    }
    void checkSpikeCollision() {
        FloatRect playerBounds(player->getX(), player->getY(),
            player->getWidth(), player->getHeight());

        if (player->getVelocityY() > 0) {
            int feetRow = static_cast<int>((player->getY() + player->getHeight()) / cellSize);
            int leftCol = static_cast<int>(player->getX() / cellSize);
            int rightCol = static_cast<int>((player->getX() + player->getWidth()) / cellSize);

            for (int col = leftCol; col <= rightCol; col++) {
                if (col >= 0 && col < width && feetRow >= 0 && feetRow < height) {
                    if (lvl[feetRow][col] == 's') {
                        takeDamage();
                        break;
                    }
                }
            }
        }
    }
    void takeDamage() {
        if (invulnerable || isGameOver) return;
        hp--;
        invulnerable = true;
        isHit = true;
        hitAnimationTimer = 0.0f;
        hitSound.play();
        hitEffect.setPosition(
            player->getX() + player->getWidth() / 2,
            player->getY() + player->getHeight() / 2
        );

        if (hp <= 0) {
            lives--;
            hp = 3;

            if (lives <= 0) {
                gameOver();
            }
        }
        player->getVelocityY() = -10.f;
        player->getX() += (rand() % 2 == 0 ? -30.f : 30.f);
    }
    void draw(RenderWindow& window) {
        window.draw(bgSprite);
        displayLevel(window);
        //inactice players
        for (int i = 0; i < 3; i++) {
            if (i != currentCharacterIndex) {
                characters[i]->draw(window, offsetX);
            }
        }
        player->draw(window, offsetX);//active last
        levelText.setString("LEVEL " + to_string(currentLevel));
        window.draw(levelText);
        scoreText.setString("SCORE: " + to_string(score));
        hpText.setString("HP: " + to_string(hp));
        livesText.setString("LIVES: " + to_string(lives));
        window.draw(scoreText);
        window.draw(hpText);
        window.draw(livesText);


        if (showingLevelComplete) {
            RectangleShape overlay;
            overlay.setSize(Vector2f(screenWidth, screenHeight));
            overlay.setFillColor(Color(0, 0, 0, 150));
            window.draw(overlay);
            window.draw(levelCompleteBg);
            window.draw(levelCompleteText);
            window.draw(pressEnterText);
        }
        if (isGameOver) {
            window.draw(gameOverText);
            if (gameOverClock.getElapsedTime().asSeconds() > gameOverDelay) {
                window.draw(restartText);
            }
        }
        if (invulnerable && fmod(invulnTimer, 0.2f) < 0.1f) {
            player->draw(window, offsetX);
        }
        if (isHit) {
            hitEffect.setPosition(
                player->getX() + player->getWidth() / 2 - offsetX,
                player->getY() + player->getHeight() / 2
            );
            window.draw(hitEffect);
        }
        // crabmeat
        for (int i = 0; i < 3; i++) {
            crabMeats[i]->draw(window);
        }
        // batbrain
        for (int i = 0; i < activeBats; i++) {
            if (bats[i] && bats[i]->getIsActive()) {
                bats[i]->draw(window);
            }
        }
        // motobug
        for (int i = 0; i < maxMoto; i++) {
            motoBugs[i]->draw(window);
        }
        // bee bot 
        for (int i = 0; i < activeBeeBots; i++) {
            if (beeBots[i]->getIsActive()) {
                beeBots[i]->draw(window);
            }
        }
        // stinger
        if (currentLevel == 4 && stingerActive && stinger) {
            stinger->draw(window);
        }

    }
    void handlePlayerInput() {
        if (isGameOver) {
            if (gameOverClock.getElapsedTime().asSeconds() > gameOverDelay) {
                if (Keyboard::isKeyPressed(Keyboard::Enter)) {
                    m_requestMenuReturn = true;
                }
            }
            return;
        }
        if (!canSwitchCharacter && switchCooldownClock.getElapsedTime().asSeconds() >= switchCooldownTime) {
            canSwitchCharacter = true;
        }
        //player switch
        static bool zKeyPressed = false;
        bool zKeyIsPressed = Keyboard::isKeyPressed(Keyboard::Z);

        if (zKeyIsPressed && !zKeyPressed && canSwitchCharacter) {
            switchCharacter();
        }
        zKeyPressed = zKeyIsPressed;

        if (player) {
            player->handleInput();
        }
    }
    void switchCharacter() {
        if (!canSwitchCharacter) {//cooldown 
            return;
        }
        //pres state of actice player
        float prevX = player->getX();
        float prevY = player->getY();
        bool wasOnGround = player->getOnGround();
        float prevVelocityX = player->getVelocityX();
        float prevVelocityY = player->getVelocityY();
        bool prevFacingRight = player->getFacingRight();
        int prevCharacterIndex = currentCharacterIndex;

        currentCharacterIndex = (currentCharacterIndex + 1) % 3;//next
        player = characters[currentCharacterIndex];
        //restore svaed pos of old player
        player->setPosition(prevX, prevY);
        player->setOnGround(wasOnGround);
        player->setVelocityX(prevVelocityX);
        player->setVelocityY(prevVelocityY);
        player->setFacingRight(prevFacingRight);
        updateFollowPositions();
        canSwitchCharacter = false;
        switchCooldownClock.restart();
        string characterNames[3] = { "Sonic", "Tails", "Knuckles" };
        cout << "Switched to " << characterNames[currentCharacterIndex] << endl;
    }
    void checkCrabStomping() {
        if (!player || player->getVelocityY() <= 0) return;
        FloatRect playerBounds(
            player->getX(),
            player->getY(),
            player->getWidth(),
            player->getHeight()
        );
        for (int i = 0; i < 3; i++) {
            if (!crabMeats[i]->getIsActive()) continue;

            FloatRect crabBounds(
                crabMeats[i]->getMinX(),
                crabMeats[i]->getY(),
                crabMeats[i]->getMaxX(),
                crabMeats[i]->getSprite().getGlobalBounds().height
            );
            if (playerBounds.intersects(crabBounds) &&
                player->getY() + player->getHeight() < crabBounds.top + crabBounds.height * 0.3f) {

                crabMeats[i]->takeDamage(10);
                player->setVelocityY(-15.0f);

                if (hitSound.getStatus() != Sound::Playing) {
                    hitSound.play();
                }
                break;
            }
        }
    }

    void checkMotoBugCollisions() {
        if (!player) return;

        for (int i = 0; i < maxMoto; i++) {
            if (!motoBugs[i]->getIsActive()) continue;
            if (motoBugs[i]->checkStomp(
                player->getX(),
                player->getY(),
                player->getWidth(),
                player->getHeight(),
                player->getVelocityY()))
            {
                player->setVelocityY(-15.0f);
                score += 100;
                continue;
            }
            if (motoBugs[i]->checkSideCollision(
                player->getX(),
                player->getY(),
                player->getWidth(),
                player->getHeight()) &&
                !invulnerable)
            {
                takeDamage();
                cout << "Player hit by motobug!" << endl;
            }
        }
    }

    void checkProjectileDamage() {
        if (!player || invulnerable) return;

        for (int i = 0; i < 3; i++) {
            if (crabMeats[i]->checkProjectileCollision(
                player->getX(),
                player->getY(),
                player->getWidth(),
                player->getHeight()))
            {
                takeDamage();
                break;
            }
        }
    }

    int getScore() const {
        return score;
    }

    void gameOver() {
        if (isGameOver) return;

        lives--;
        if (lives <= 0) {
            isGameOver = true;
            gameOverClock.restart();
            levelMusic.stop();
            resetPlayerPosition();
        }
        else {
            hp = 3;
            invulnerable = true;
            invulnTimer = 0;
            resetPlayerPosition();
        }
    }
    bool shouldReturnToMenu() const {
        return m_requestMenuReturn;
    }
    void updateWindowOffset() {
        if (player) {
            float playerX = player->getX();
            float screenCenter = screenWidth / 2.0f;
            float maxOffset = (width * cellSize) - screenWidth;

            if (playerX > screenCenter) {
                offsetX = playerX - screenCenter;
            }

            if (offsetX < 0) offsetX = 0;
            if (offsetX > maxOffset) offsetX = maxOffset;
        }
    }
    void resetPlayerPosition() {
        player->setPosition(100, 100);
        player->getVelocityY() = 0;
        player->getOnGround() = false;
        offsetX = 0;
    }

private:
    void displayLevel(RenderWindow& window) {
        FloatRect playerBounds(player->getX(), player->getY(),
            player->getWidth(), player->getHeight());

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                float x = j * cellSize;
                float y = i * cellSize;
                float drawX = x - offsetX;

                if (lvl[i][j] == 'w') {
                    if (currentLevel == 2) {
                        iceBlock2Sprite.setPosition(drawX, y);
                        window.draw(iceBlock2Sprite);
                    }
                    else if (currentLevel == 1) {
                        greenblock1Sprite.setPosition(drawX, y);
                        window.draw(greenblock1Sprite);
                    }
                    else {
                        wallSprite1.setPosition(drawX, y);
                        window.draw(wallSprite1);
                    }

                }
                if (lvl[i][j] == 'h') {
                    if (currentLevel == 2) {
                        iceBlockSprite.setPosition(drawX, y);
                        window.draw(iceBlockSprite);
                    }
                    else if (currentLevel == 1) {
                        greenblock2Sprite.setPosition(drawX, y);
                        window.draw(greenblock2Sprite);
                    }
                    else {
                        wallSprite2.setPosition(drawX, y);
                        window.draw(wallSprite2);
                    }
                }
                if (lvl[i][j] == 'b') {
                    if (currentLevel == 2) {
                        iceBlock3Sprite.setPosition(drawX, y);
                        window.draw(iceBlock3Sprite);
                    }
                    else {
                        wallSprite3.setPosition(drawX, y);
                        window.draw(wallSprite3);
                    }
                }
                if (lvl[i][j] == 's') {//dpikes 
                    spikeSprite.setPosition(drawX, y);
                    window.draw(spikeSprite);
                }
                if (lvl[i][j] == 'p') {
                    blackBoxSprite.setPosition(j * cellSize - offsetX, i * cellSize);
                    window.draw(blackBoxSprite);
                }
                if (lvl[i][j] == crystal) {
                    FloatRect crystalBounds(x, y, 32, 32);
                    if (playerBounds.intersects(crystalBounds)) {
                        lvl[i][j] = ' ';
                        hp = std::min(hp + 1, 3);

                    }
                    else {
                        crystalSprite.setPosition(drawX, y);
                        window.draw(crystalSprite);
                    }
                }
                if (lvl[i][j] == 'r') {
                    FloatRect ringBounds(x, y, 16 * 3, 16 * 3);
                    if (playerBounds.intersects(ringBounds)) {
                        lvl[i][j] = ' ';
                        score += 10;
                        ringsCollected++;
                        if (ringsCollected >= ringsInLevel) {
                            cout << "ALL RINGS COLLECTED! Level complete!" << endl;
                            levelComplete = true;
                            levelCompleteTimer.restart();
                        }
                    }
                    else {
                        ringSprite.setPosition(drawX, y);
                        window.draw(ringSprite);
                    }
                }
            }
        }
    }

    void handlePlayerDeath() {
        lives--;
        if (lives <= 0) {
            lives = 0;
            gameOver();
        }
        else {
            //resppawn
            player->respawn();
            hp = 3;
            invulnerable = true;
            invulnTimer = 0;
            hitSound.play();
            isHit = true;
            hitAnimationTimer = 0;
        }
    }

    void drawPlayer(RenderWindow& window) {
        if (player) {
            player->draw(window, offsetX);
        }
    }
    void checkSpikeCollisions() {
        if (!player->getOnGround()) return;

        float playerFeetY = player->getY() + player->getHeight();
        int row = static_cast<int>(playerFeetY / cellSize);
        //checs right ege
        if (player->getVelocityX() < -0.1f) {
            int col = static_cast<int>((player->getX() + player->getHitBoxX()) / cellSize);
            if (col >= 0 && lvl[row][col] == 's') {
                handleSpikeCollision(player->getVelocityX());
            }
        }
        // checks left edge
        else if (player->getVelocityX() > 0.1f) {
            int col = static_cast<int>((player->getX() + player->getHitBoxX() + player->getWidth()) / cellSize);
            if (col < width && lvl[row][col] == 's') {
                handleSpikeCollision(player->getVelocityX());
            }
        }
    }

    void handleSpikeCollision(float playerVelocityX) {
        float pushBack = -playerVelocityX * 0.2f;
        player->setX(player->getX() + pushBack);
        player->setVelocityX(pushBack);
        //player->setVelocityY(-7.0f);
        player->setOnGround(false);
    }
};



