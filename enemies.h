#pragma once
#include <SFML/Graphics.hpp>
using namespace std;
using namespace sf;

class Projectile {
private:
    Sprite sprite;
    Texture texture;
    float x, y;
    float speedX, speedY;
    int damage;
    float vx, vy;
    bool active = false;
    float gravity = 0.15f;
public:
    bool isActive;
    Projectile() : x(0), y(0), speedX(0), speedY(0), isActive(false), damage(1) {}
    void init(float startX, float startY, float velX, float velY) {
        x = startX;
        y = startY;
        vx = velX;
        vy = velY;
        active = true;
    }
    void update() {
        if (!active) return;
        //graviry brings it down
        vy += gravity;
        x += vx;
        y += vy;
        if (y > 800 || x < 0 || x > 1600) {// if offscreen
            active = false;
        }
    }
    void draw(RenderWindow& window, Sprite& sprite) {
        if (!active) return;

        sprite.setPosition(x, y);
        window.draw(sprite);
    }
    void deactivate() {
        isActive = false;
    }
    bool checkCollision(float px, float py, float pWidth, float pHeight) const {
        return isActive &&
            px < x + sprite.getGlobalBounds().width &&
            px + pWidth > x &&
            py < y + sprite.getGlobalBounds().height &&
            py + pHeight > y;
    }
    bool getIsActive() const { return isActive; }
};

class Enemy {
protected:
    Sprite sprite;
    Texture texture;
    float x, y;
    float speedX, speedY;
    int health;
    int damage;
    bool isActive;
    float collisionWidth = 32.0f;
    float collisionHeight = 32.0f;
    float collisionOffsetX = 0.0f;
    float collisionOffsetY = 0.0f;
public:
    Enemy() : x(0), y(0), speedX(0), speedY(0), health(1), damage(1), isActive(true) {
    }

    virtual void update(float playerX, float playerY, float cameraOffsetX = 0) = 0;
    virtual void draw(RenderWindow& window) {
        if (isActive) {
            sprite.setPosition(x, y);
            window.draw(sprite);
        }
    }
    float getX() const {
        return x;
    }
    float getY() const {
        return y;
    }
    int getDamage() const {
        return damage;
    }
    void takeDamage(int amount) {
        health -= amount;
        if (health <= 0) {
            isActive = false;
        }
    }

    bool checkCollision(float px, float py, float pWidth, float pHeight) {
        return isActive &&
            px < x + sprite.getGlobalBounds().width &&
            px + pWidth > x &&
            py < y + sprite.getGlobalBounds().height &&
            py + pHeight > y;
    }

    bool getIsActive() const { return isActive; }
};

class BatBrain : public Enemy {
private:
    float followSpeed;
    float worldX, worldY;
    int animationFrame;
    float animationTimer;
    Clock animationClock;
    bool facingRight;

    const int frameWidth = 32;
    const int frame_Height = 32;
    const int frameCount = 8;
    const float animationSpeed = 0.1f;

    // Movement properties
    const float activeRange = 500.0f;//till where it can be actice
    const float inactive_Range = 600.0f;
    bool isActive = true; // Ensure bats start active
    const float COLLISION_WIDTH = 30.0f;  //width of bat
    const float COLLISION_HEIGHT = 28.0f; //height of bat
    const float COLLISION_OFFSET_X = 2.0f; //x offset from sprite position
    const float COLLISION_OFFSET_Y = 2.0f; //y offset from sprite position
public:
    BatBrain(float startX, float startY) : worldX(startX), worldY(startY) {
        health = 1;
        damage = 1;
        followSpeed = 2.0f; //faster
        animationFrame = 0;
        animationTimer = 0;
        facingRight = true;
        if (!texture.loadFromFile("Data/bat.png")) {
            cout << "Failed to load bat.png texture" << endl;
            texture.create(frameWidth, frame_Height);
            Image tempImg;
            tempImg.create(frameWidth, frame_Height, Color::Magenta);
            texture.update(tempImg);
        }
        sprite.setTexture(texture);
        sprite.setTextureRect(IntRect(0, 0, frameWidth, frame_Height));
        sprite.setScale(2.0f, 2.0f);
        sprite.setOrigin(frameWidth / 2, frame_Height / 2);//centre
    }
    void update(float playerX, float playerY, float cameraOffsetX) override {
        if (!isActive) return;
        animationTimer += animationClock.restart().asSeconds();//u[dating anim
        if (animationTimer >= animationSpeed) {
            animationTimer = 0;
            animationFrame = (animationFrame + 1) % frameCount;
            sprite.setTextureRect(IntRect(animationFrame * frameWidth, 0, frameWidth, frame_Height));
        }
        x = worldX - cameraOffsetX;
        y = worldY;
        //following in x axis
        float targetX = playerX + cameraOffsetX;
        float direction = (targetX > worldX) ? 1.0f : -1.0f;
        worldX += direction * followSpeed;//toward player
        facingRight = (direction > 0);//direction changed
    }
    void draw(RenderWindow& window) override {
        if (!isActive) return;
        sprite.setPosition(x, y);
        sprite.setScale(facingRight ? 2.0f : -2.0f, 2.0f);
        window.draw(sprite);
    }
    bool checkSpecialCollision(float px, float py, float pWidth, float pHeight, bool playerIsJumping) {
        if (!isActive) return false;
        float batLeft = x + COLLISION_OFFSET_X;
        float batRight = batLeft + COLLISION_WIDTH;
        float batTop = y + COLLISION_OFFSET_Y;
        float batBottom = batTop + COLLISION_HEIGHT;
        float playerLeft = px;
        float playerRight = px + pWidth;
        float playerTop = py;
        float playerBottom = py + pHeight;
        bool colliding = playerRight > batLeft && playerLeft < batRight && playerBottom > batTop && playerTop < batBottom;

        if (colliding) {
            if (playerIsJumping) {
                isActive = false;
                return false;
            }
            else {
                return true;
            }
        }
        return false;
    }
    float getWorldX() const {
        return worldX;
    }
    float getWorldY() const {
        return worldY;
    }
};

class BeeBot : public Enemy {
private:
    float patternTimer;
    float shootTimer;
    float minX, maxX;
    float worldX, worldY;
    Projectile projectiles[2];
    Texture projectileTexture;
    Sprite projectileSprite;
    bool facingRight;
    const float collsionWidth = 30.0f;
    const float collsionHeight = 28.0f;
    const float collsionOffsetX = 1.0f;
    const float collsionOffsetY = 1.0f;
public:
    BeeBot(float startX, float startY, float areaWidth) :
        worldX(startX), worldY(startY), facingRight(true) {
        health = 1;
        damage = 1;
        minX = startX - areaWidth / 2;
        maxX = startX + areaWidth / 2;
        speedX = 1.5f;
        patternTimer = 0;
        shootTimer = 0;
        isActive = true;
        if (!texture.loadFromFile("Data/beebot.png")) {
            cout << "Failed to load BeeBot texture\n";
            texture.create(32, 32);
            Image temp;
            temp.create(32, 32, Color::Magenta);
            texture.update(temp);
        }
        if (!projectileTexture.loadFromFile("Data/projectile.png")) {
            cout << "Failed to load projectile texture\n";
            projectileTexture.create(16, 16);
            Image temp;
            temp.create(16, 16, Color::Red);
            projectileTexture.update(temp);
        }
        sprite.setTexture(texture);
        sprite.setScale(0.01f, 0.01f);
        projectileSprite.setTexture(projectileTexture);
        projectileSprite.setScale(0.1f, 0.1f);
    }

    void update(float playerX, float playerY, float cameraOffsetX) override {
        if (!isActive) return;
        x = worldX - cameraOffsetX;
        y = worldY;

        worldX += speedX;//zagzag movement
        worldY += sin(patternTimer) * 2.0f;
        patternTimer += 0.05f;
        if (worldX < minX || worldX > maxX) {
            speedX = -speedX;
            facingRight = speedX > 0;
        }
        shootTimer += 0.016f;
        if (shootTimer >= 5.0f) {//shots after 5 sec
            shootTimer = 0;
            shootProjectile();
        }
        for (int i = 0; i < 2; i++) {//updatw projectile
            projectiles[i].update();
        }
    }
    void draw(RenderWindow& window) override {
        if (!isActive) return;
        sprite.setScale(facingRight ? 2.0f : -2.0f, 2.0f);
        sprite.setPosition(x, y);
        window.draw(sprite);
        for (int i = 0; i < 2; i++) {
            projectiles[i].draw(window, projectileSprite);
        }
    }
    void shootProjectile() {
        const float projectileOffset = 32.0f;
        const float projectileSpeed = 4.0f;

        for (int i = 0; i < 2; i++) {
            if (!projectiles[i].getIsActive()) {
                float spawnX = facingRight ? x + projectileOffset : x;
                float spawnY = y + (sprite.getTexture()->getSize().y * sprite.getScale().y) / 2;
                projectiles[i].init(
                    spawnX,
                    spawnY,
                    facingRight ? projectileSpeed : -projectileSpeed, 0);
                break;
            }
        }
    }

    bool checkProjectileCollision(float px, float py, float pWidth, float pHeight) {
        for (int i = 0; i < 2; i++) {
            if (projectiles[i].checkCollision(px, py, pWidth, pHeight)) {
                projectiles[i].deactivate();
                return true;
            }
        }
        return false;
    }
    bool checkStomp(float px, float py, float pWidth, float pHeight, float pVelY) {
        if (!isActive || pVelY <= 0) {
            return false;
        }
        float beeLeft = x + collsionOffsetX;
        float beeRight = beeLeft + collsionWidth;
        float beeTop = y + collsionOffsetY;
        float beeBottom = beeTop + collsionHeight;
        float playerLeft = px;
        float playerRight = px + pWidth;
        float playerTop = py;
        float playerBottom = py + pHeight;

        bool colliding = playerRight > beeLeft &&
            playerLeft < beeRight &&
            playerBottom > beeTop &&
            playerTop < beeBottom;
        if (colliding && pVelY > 0 && playerBottom < beeTop + 15.0f) {
            takeDamage(10); //dies
            return true;
        }
        return false;
    }
};

class MotoBug : public Enemy {
private:
    float patrolSpeed;
    float minX, maxX;
    float worldX;
    int animationFrame;
    float animationTimer;
    Clock animationClock;
    bool facingRight;
    const float Scale = 3.0f;
    const int frameWidth = 40;
    const int frameHeight = 32;
    const int frameCount = 4;
    const float animSpeed = 0.15f;
    const float collsionWidth = 36.0f;
    const float collisionHeight = 28.0f;
    const float CollisonOffset = 2.0f;
    const float collisionOffsetX = 2.0f;

public:
    MotoBug(float startX, float startY, float areaWidth)
        : worldX(startX), minX(startX), maxX(startX + areaWidth) {

        x = startX;
        y = startY;
        health = 1;
        patrolSpeed = 1.5f;
        animationFrame = 0;
        animationTimer = 0;
        facingRight = true;
        isActive = true;

        if (!texture.loadFromFile("Data/motobug.png")) {
            cout << "Failed to load MotoBug texture\n";
            texture.create(frameWidth, frameHeight);
            Image tempImg;
            tempImg.create(frameWidth, frameHeight, Color::Magenta);
            texture.update(tempImg);
        }
        sprite.setTexture(texture);
        sprite.setTextureRect(IntRect(0, 0, frameWidth, frameHeight));
        sprite.setScale(facingRight ? Scale : -Scale, Scale);
    }
    void update(float playerX, float playerY, float cameraOffsetX) override {
        if (!isActive) return;

        animationTimer += animationClock.restart().asSeconds();
        if (animationTimer >= animSpeed) {
            animationTimer = 0;
            animationFrame = (animationFrame + 1) % frameCount;
            sprite.setTextureRect(IntRect(animationFrame * frameWidth, 0, frameWidth, frameHeight));
        }
        worldX += patrolSpeed;
        if (worldX <= minX || worldX >= maxX) {
            patrolSpeed = -patrolSpeed;
            facingRight = (patrolSpeed > 0);
        }

        x = worldX - cameraOffsetX;
        y = y;
        float playerWorldX = playerX + cameraOffsetX;
        if (fabs(playerWorldX - worldX) < 300.0f) {
            if (playerWorldX > worldX && worldX < maxX) {
                patrolSpeed = fabs(patrolSpeed); //mv right
                facingRight = true;
            }
            else if (playerWorldX < worldX && worldX > minX) {
                patrolSpeed = -fabs(patrolSpeed); //mv left
                facingRight = false;
            }
        }
    }

    void draw(RenderWindow& window) override {
        if (!isActive) return;
        sprite.setScale(facingRight ? Scale : -Scale, Scale);
        sprite.setPosition(x, y);
        window.draw(sprite);
    }

    bool checkStomp(float px, float py, float pWidth, float pHeight, float pVelY) {
        if (!isActive || pVelY <= 0) return false;
        float bugLeft = x + CollisonOffset;
        float bugRight = bugLeft + collsionWidth;
        float bugTop = y + collisionOffsetX;
        float bugBottom = bugTop + collisionHeight;

        float playerLeft = px;
        float playerRight = px + pWidth;
        float playerTop = py;
        float playerBottom = py + pHeight;
        bool colliding = playerRight > bugLeft &&
            playerLeft < bugRight &&
            playerBottom > bugTop &&
            playerTop < bugBottom;

        if (colliding && pVelY > 0 && playerBottom < bugTop + 15.0f) {
            takeDamage(10);
            return true;
        }
        return false;
    }

    bool checkSideCollision(float px, float py, float pWidth, float pHeight) {
        if (!isActive) return false;
        float bugLeft = x + CollisonOffset;
        float bugRight = bugLeft + collsionWidth;
        float bugTop = y + collisionOffsetX;
        float bugBottom = bugTop + collisionHeight;
        float playerLeft = px;
        float playerRight = px + pWidth;
        float playerTop = py;
        float playerBottom = py + pHeight;
        return (playerRight > bugLeft &&
            playerLeft < bugRight &&
            playerBottom > bugTop &&
            playerTop < bugBottom);
    }
    float getWorldX() const { return worldX; }
    float getMinX() const { return minX; }
    float getMaxX() const { return maxX; }
};

class CrabMeat : public Enemy {
private:
    float patrolSpeed;
    float minX, maxX;
    float shootTimer;
    int animationFrame;
    float animationTimer;
    Projectile projectiles[4];
    bool facingRight;
    Clock enemyClock;
    Texture projectileTexture;
    Sprite projectileSprite;
    float worldX;
public:
    CrabMeat(float startX, float startY, float areaWidth) {
        worldX = startX;
        x = startX;
        y = startY + 5;
        health = 4;
        patrolSpeed = 1.2f;
        minX = startX;
        maxX = startX + areaWidth;
        shootTimer = 0;
        animationFrame = 0;
        animationTimer = 0;
        facingRight = true;
        if (!texture.loadFromFile("Data/crabmeat.png")) {
            cout << "Failed to load CrabMeat texture\n";
        }
        sprite.setTexture(texture);
        sprite.setTextureRect(IntRect(0, 0, 32, 32));
        sprite.setScale(1.0f, 1.0f);

        if (!projectileTexture.loadFromFile("Data/projectile.png")) {
            cout << "Failed to load projectile texture!" << endl;
        }
        projectileSprite.setTexture(projectileTexture);
        projectileSprite.setScale(0.05f, 0.05f);
    }
    void update(float playerX, float playerY, float cameraOffsetX) override {
        if (!isActive) return;
        x = worldX - cameraOffsetX;
        worldX += patrolSpeed;
        if (worldX <= minX) {
            patrolSpeed = abs(patrolSpeed);
            facingRight = true;
        }
        else if (worldX >= maxX) {
            patrolSpeed = -abs(patrolSpeed);
            facingRight = false;
        }
        animationTimer += enemyClock.restart().asSeconds();
        if (animationTimer >= 0.5f) {
            animationTimer = 0;
            animationFrame = (animationFrame + 1) % 4;
            sprite.setTextureRect(IntRect(animationFrame * 40, 0, 40, 41));
        }
        shootTimer += 0.016f;
        if (shootTimer >= 5.0f) {
            shootTimer = 0;
            shootProjectiles(cameraOffsetX);
        }
        for (int i = 0; i < 4; i++) {
            projectiles[i].update();
        }
    }
    const Sprite& getSprite() const { return sprite; }
    float getWorldX() const { return worldX; }
    float getMinX() const { return minX; }
    float getMaxX() const { return maxX; }

    void draw(RenderWindow& window) override {
        if (!isActive) return;
        sprite.setScale(facingRight ? 2.0f : -2.0f, 2.0f);
        sprite.setPosition(x, y);
        window.draw(sprite);
        for (int i = 0; i < 4; i++) {
            projectiles[i].draw(window, projectileSprite);
        }
    }
    void shootProjectiles(float cameraOffsetX) {
        float screenX = worldX - cameraOffsetX;
        float crabWidth = 32.0f * sprite.getScale().x;
        float crabHeight = 32.0f * sprite.getScale().y;

        projectiles[0].init(screenX, y - 20, -2.0f, -7.0f);
        projectiles[1].init(screenX, y + 20, -2.0f, -6.0f);
        projectiles[2].init(screenX + crabWidth, y - 20, 2.0f, -7.0f);
        projectiles[3].init(screenX + crabWidth, y + 20, 2.0f, -6.0f);
    }
    bool checkProjectileCollision(float px, float py, float pWidth, float pHeight) {
        for (int i = 0; i < 4; i++) {
            if (projectiles[i].checkCollision(px, py, pWidth, pHeight)) {
                projectiles[i].isActive = false;
                return true;
            }
        }
        return false;
    }
};

class Stinger : public Enemy {
private:
    float worldX, worldY;
    float attackSpeed;
    float followSpeed;
    float detectionRange;
    int hitCount;
    bool isAttacking;
    bool isRetreating;
    float retreatHeight;
    Texture stingerTex;
    Clock attackCooldown;
    const float COOLDOWN_TIME = 3.0f;
    const float START_X = 400.0f; // Starting X position (left side)
    const float START_Y = 150.0f; // Starting height above player
    bool missedAttack;
    float repositionSpeed;
    float repositionDistance;

public:
    Stinger() :
        attackSpeed(6.0f),
        followSpeed(2.5f),
        detectionRange(1200.0f), // Can detect player anywhere in level
        hitCount(0),
        isAttacking(false),
        isRetreating(false),
        retreatHeight(START_Y), missedAttack(false),
        repositionSpeed(4.0f),
        repositionDistance(150.0f) {

        health = 20; // Needs 20 hits to die
        damage = 3;  // More damage than regular enemies

        if (!stingerTex.loadFromFile("Data/stinger.png")) {
            cout << "Failed to load Stinger texture\n";
            // Create fallback
            stingerTex.create(64, 64);
            Image tempImg;
            tempImg.create(64, 64, Color::Magenta);
            stingerTex.update(tempImg);
        }

        sprite.setTexture(stingerTex);
        sprite.setScale(1.5f, 1.5f);
        sprite.setOrigin(32, 32);

        // Start position (left side above player)
        worldX = START_X;
        worldY = START_Y;
    }

    void update(float playerX, float playerY, float cameraOffsetX) override {
        if (!isActive) return;

        x = worldX - cameraOffsetX;
        y = worldY;

        if (!isAttacking && !isRetreating && !missedAttack) {
            // Reposition horizontally above player
            float targetX = playerX + cameraOffsetX - 100;
            if (fabs(worldX - targetX) > 10) { // If not already aligned
                worldX += (targetX > worldX) ? repositionSpeed : -repositionSpeed;
            }
            
            // Initiate new attack when positioned
            if (fabs(worldX - targetX) <= 10 && 
                attackCooldown.getElapsedTime().asSeconds() >= COOLDOWN_TIME) {
                isAttacking = true;
            }
        }
        else if (isAttacking) {
            // Attack downward
            worldY += attackSpeed;
            
            // Check if attack missed (passed player without hit)
            if (worldY > playerY + 200) { // Increased from 50 to give more time
                isAttacking = false;
                missedAttack = true;
            }
        }
        else if (missedAttack) {
            // Return to retreat height
            worldY -= attackSpeed * 0.7f;
            
            if (worldY <= retreatHeight) {
                worldY = retreatHeight;
                missedAttack = false;
                attackCooldown.restart();
            }
        }
    }

    bool checkHit(float playerX, float playerY, float pWidth, float pHeight) {
        if (!isActive || !isAttacking) return false;

        // Properly define rectangles
        FloatRect playerRect(playerX, playerY, pWidth, pHeight);

        // Adjust these values based on your sprite size
        float stingerWidth = 64.0f * sprite.getScale().x; // Texture width * scale
        float stingerHeight = 64.0f * sprite.getScale().y;

        FloatRect stingerRect(
            x - stingerWidth / 2,  // Center X 
            y - stingerHeight / 2, // Center Y
            stingerWidth,
            stingerHeight
        );

        if (playerRect.intersects(stingerRect)) {
            hitCount++;
            if (hitCount >= health) {
                isActive = false; // Defeated!
            }
            isAttacking = false;
            isRetreating = true;
            missedAttack = false; // Reset miss flag on hit
            return true;
        }

        // Check if attack missed (passed player without hitting)
        if (worldY > playerY + 250) { // Miss threshold
            isAttacking = false;
            missedAttack = true;
        }

        return false;
    }
    void draw(RenderWindow& window) override {
        if (!isActive) return;

        // Flash red when recently hit
        if (hitCount > 0 && static_cast<int>(attackCooldown.getElapsedTime().asSeconds() * 10) % 2 == 0) {
            sprite.setColor(Color(255, 100, 100)); // Light red
        }
        else {
            sprite.setColor(Color::White);
        }

        // Add shadow effect below stinger
        CircleShape shadow(20, 8);
        shadow.setFillColor(Color(0, 0, 0, 100));
        shadow.setPosition(x - 20, y + 15);
        shadow.setScale(1.0f, 0.5f);
        window.draw(shadow);

        // Draw main sprite
        sprite.setPosition(x, y);
        window.draw(sprite);
    }

};
