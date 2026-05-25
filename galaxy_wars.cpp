#include "galaxy_wars.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// ============================================================================
// MENU SYSTEM IMPLEMENTATION
// ============================================================================

// Static function implementation - must use class scope
int MenuSystem::runMenu(sf::RenderWindow& window)
{
    // Initialize random seed for star positions
    srand(static_cast<unsigned int>(time(nullptr)));

    // Load the fonts for menu text with error checking
    sf::Font menuFont;  // Main font for titles
    if (!menuFont.openFromFile("assets/font.ttf"))
    {
        cerr << "ERROR: Could not load font from assets/font.ttf" << endl;
        cerr << "Menu text will not display correctly!" << endl;
    }
    
    sf::Font subtitleFont;  // Subtitle font for secondary text
    if (!subtitleFont.openFromFile("assets/font2.ttf"))
    {
        cerr << "ERROR: Could not load font from assets/font2.ttf" << endl;
        cerr << "Subtitle text will not display correctly!" << endl;
        // Fallback to main font if subtitle font fails
        subtitleFont = menuFont;
    }

    // ==================================================
    // PROCEDURAL STARFIELD - 100 stars using fixed array 
    // ==================================================
    const int NUM_STARS = 100;
    Star stars[NUM_STARS];

    // Initialize stars with random positions and properties
    for (int i = 0; i < NUM_STARS; i++)
    {
        stars[i].x = static_cast<float>(rand() % 1280);
        stars[i].y = static_cast<float>(rand() % 720);
        stars[i].brightness = static_cast<float>(rand() % 100) / 100.0f;  // 0.0 to 1.0
        stars[i].speed = 0.01f + (static_cast<float>(rand() % 50) / 1000.0f);  // 0.01 to 0.06
    }

    // ========================================================================
    // TEXT OBJECTS SETUP
    // ========================================================================
    // Main Title - "GALAXY WARS" (will use typewriter effect)
    // Uses main font (font.ttf), Large, Yellow
    sf::Text titleText(menuFont);
    titleText.setCharacterSize(80);
    titleText.setFillColor(sf::Color::Yellow);  // Changed to Yellow as specified
    string fullTitle = "GALAXY WARS";
    string displayedTitle = "";
    int titleCharIndex = 0;

    // Sub-Heading - "A OOP BASED GAME"
    // Uses subtitle font (font2.ttf), Medium, Cyan
    sf::Text subtitleText(subtitleFont);
    subtitleText.setString("AN OOP BASED GAME");
    subtitleText.setCharacterSize(30);
    subtitleText.setFillColor(sf::Color::Cyan);

    // Menu Options
    // Uses subtitle font (font2.ttf)
    const int NUM_OPTIONS = 3;
    sf::Text menuTexts[NUM_OPTIONS] = {
        sf::Text(subtitleFont),
        sf::Text(subtitleFont),
        sf::Text(subtitleFont)
    };

    // Initialize menu options
    menuTexts[MENU_START_GAME].setString("Start Game");
    menuTexts[MENU_START_GAME].setCharacterSize(50);
    menuTexts[MENU_START_GAME].setFillColor(sf::Color::Cyan);

    menuTexts[MENU_HIGH_SCORES].setString("High Score");
    menuTexts[MENU_HIGH_SCORES].setCharacterSize(50);
    menuTexts[MENU_HIGH_SCORES].setFillColor(sf::Color::Cyan);

    menuTexts[MENU_EXIT_GAME].setString("Exit Game");
    menuTexts[MENU_EXIT_GAME].setCharacterSize(50);
    menuTexts[MENU_EXIT_GAME].setFillColor(sf::Color::Cyan);

    // Credits text
    // Uses subtitle font (font2.ttf), Cyan
    sf::Text creditsText(subtitleFont);
    creditsText.setString("Roll No: 24i-0663 | 24i-3033");
    creditsText.setCharacterSize(20);
    creditsText.setFillColor(sf::Color::Cyan);

    // ========================================================================
    // MENU STATE VARIABLES
    // ========================================================================
    int selectedOption = MENU_START_GAME;
    bool upKeyPressed = false;
    bool downKeyPressed = false;
    bool enterKeyPressed = false;
    bool titleComplete = false;

    // Clock for typewriter effect
    sf::Clock typewriterClock;
    sf::Clock starAnimationClock;

    // ========================================================================
    // MAIN MENU LOOP
    // ========================================================================
    while (window.isOpen())
    {
        // Process window events
        while (auto menuEvent = window.pollEvent())
        {
            if (menuEvent->is<sf::Event::Closed>())
            {
                window.close();
                return MENU_EXIT_GAME;
            }
        }

        // ====================================================================
        // TYPEWRITER EFFECT - Add one character every 100ms
        // ====================================================================
        if (!titleComplete && typewriterClock.getElapsedTime().asMilliseconds() > 100)
        {
            if (titleCharIndex < static_cast<int>(fullTitle.length()))
            {
                displayedTitle += fullTitle[titleCharIndex];
                titleText.setString(displayedTitle);
                titleCharIndex++;
                typewriterClock.restart();
            }
            else
            {
                titleComplete = true;
            }
        }

        // ====================================================================
        // STARFIELD ANIMATION - Twinkle/pulse effect
        // ====================================================================
        for (int i = 0; i < NUM_STARS; i++)
        {
            // Update brightness (pulse effect)
            stars[i].brightness += stars[i].speed;

            // Reverse direction when hitting limits
            if (stars[i].brightness >= 1.0f)
            {
                stars[i].brightness = 1.0f;
                stars[i].speed = -stars[i].speed;  // Reverse direction
            }
            else if (stars[i].brightness <= 0.2f)
            {
                stars[i].brightness = 0.2f;
                stars[i].speed = -stars[i].speed;  // Reverse direction
            }
        }

        // ====================================================================
        // KEYBOARD INPUT HANDLING
        // ====================================================================
        // Only allow navigation after title is complete
        if (titleComplete)
        {
            // UP ARROW - move selection up
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            {
                if (!upKeyPressed)
                {
                    selectedOption--;
                    if (selectedOption < 0)
                    {
                        selectedOption = NUM_OPTIONS - 1;
                    }
                    upKeyPressed = true;
                }
            }
            else
            {
                upKeyPressed = false;
            }

            // DOWN ARROW - move selection down
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            {
                if (!downKeyPressed)
                {
                    selectedOption++;
                    if (selectedOption >= NUM_OPTIONS)
                    {
                        selectedOption = 0;
                    }
                    downKeyPressed = true;
                }
            }
            else
            {
                downKeyPressed = false;
            }

            // ENTER KEY - select the current option
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
            {
                if (!enterKeyPressed)
                {
                    enterKeyPressed = true;
                    return selectedOption;
                }
            }
            else
            {
                enterKeyPressed = false;
            }
        }

        // ====================================================================
        // UPDATE VISUAL FEEDBACK FOR MENU OPTIONS
        // ====================================================================
        if (titleComplete)
        {
            for (int i = 0; i < NUM_OPTIONS; i++)
            {
                if (i == selectedOption)
                {
                    // Selected option: Yellow, 1.2x scale
                    menuTexts[i].setFillColor(sf::Color::Yellow);
                    menuTexts[i].setCharacterSize(60);  // 50 * 1.2 = 60
                }
                else
                {
                    // Unselected option: Cyan, normal size
                    menuTexts[i].setFillColor(sf::Color::Cyan);
                    menuTexts[i].setCharacterSize(50);
                }

                // Re-center text after size change
                float textWidth = menuTexts[i].getLocalBounds().size.x;
                float centerX = (1280.0f - textWidth) / 2.0f;
                float currentY = menuTexts[i].getPosition().y;
                menuTexts[i].setPosition(sf::Vector2f(centerX, currentY));
            }
        }

        // ====================================================================
        // POSITION ALL TEXT ELEMENTS
        // ====================================================================
        // Center title horizontally
        float titleWidth = titleText.getLocalBounds().size.x;
        float titleX = (1280.0f - titleWidth) / 2.0f;
        titleText.setPosition(sf::Vector2f(titleX, 100.0f));

        // Center subtitle horizontally
        float subtitleWidth = subtitleText.getLocalBounds().size.x;
        float subtitleX = (1280.0f - subtitleWidth) / 2.0f;
        subtitleText.setPosition(sf::Vector2f(subtitleX, 200.0f));

        // Position menu options (centered, only show after title completes)
        if (titleComplete)
        {
            float baseY = 350.0f;
            float spacing = 80.0f;

            for (int i = 0; i < NUM_OPTIONS; i++)
            {
                float textWidth = menuTexts[i].getLocalBounds().size.x;
                float centerX = (1280.0f - textWidth) / 2.0f;
                menuTexts[i].setPosition(sf::Vector2f(centerX, baseY + (i * spacing)));
            }
        }

        // Position credits (bottom right)
        float creditsWidth = creditsText.getLocalBounds().size.x;
        float creditsX = 1280.0f - creditsWidth - 20.0f;
        creditsText.setPosition(sf::Vector2f(creditsX, 680.0f));

        // ====================================================================
        // DRAW EVERYTHING
        // ====================================================================
        window.clear(sf::Color::Black);

        // Draw starfield
        for (int i = 0; i < NUM_STARS; i++)
        {
            sf::CircleShape star(1.5f);  // Small star
            star.setPosition(sf::Vector2f(stars[i].x, stars[i].y));

            // Set brightness based on pulse value
            unsigned char brightnessValue = static_cast<unsigned char>(stars[i].brightness * 255);
            star.setFillColor(sf::Color(brightnessValue, brightnessValue, brightnessValue));

            window.draw(star);
        }

        // Draw title (typewriter effect)
        if (displayedTitle.length() > 0)
        {
            window.draw(titleText);
        }

        // Draw subtitle (only after title starts)
        if (titleCharIndex > 0)
        {
            window.draw(subtitleText);
        }

        // Draw menu options (only after title completes)
        if (titleComplete)
        {
            for (int i = 0; i < NUM_OPTIONS; i++)
            {
                window.draw(menuTexts[i]);
            }
        }

        // Draw credits
        window.draw(creditsText);

        window.display();
    }

    return MENU_EXIT_GAME;
}

// ============================================================================
// GAMEOBJECT IMPLEMENTATION
// ============================================================================

// Constructor implementation
GameObject::GameObject() : gameSprite(gameTexture), positionX(0.0f), positionY(0.0f)
{
    // Position initialized to origin
    // Sprite is initialized with gameTexture (even if empty initially)
    // Derived classes will load the texture and reassign the sprite
}

// Virtual destructor implementation
GameObject::~GameObject()
{
    // Base class destructor - virtual keyword ensures proper cleanup chain
}

// Getter function - returns X position
float GameObject::getPositionX() const
{
    return positionX;
}

// Getter function - returns Y position
float GameObject::getPositionY() const
{
    return positionY;
}

// Setter function - updates both X and Y position
void GameObject::setPosition(float newX, float newY)
{
    positionX = newX;
    positionY = newY;
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Function overloading - set position with single value
void GameObject::setPosition(float value)
{
    positionX = value;
    positionY = value;
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Get bounding rectangle for collision detection
// Returns the global bounds of the sprite (position + size + rotation)
// The intersects() function uses this to check if two rectangles overlap
sf::FloatRect GameObject::getBounds() const
{
    // getGlobalBounds() returns the bounding rectangle in world coordinates
    // This accounts for position, scale, and rotation of the sprite
    return gameSprite.getGlobalBounds();
}

// ============================================================================
// SPACESHIP IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Ensure texture is loaded into inherited gameTexture member (not a local variable)
// Then initialize sprite with the loaded texture to maintain proper lifetime
Spaceship::Spaceship() : movementSpeed(300.0f), screenWidth(1280.0f), screenHeight(720.0f), rotationSpeed(180.0f), currentTilt(0.0f), lives(3), isDoubleFireActive(false), isSpeedBoostActive(false), powerUpTimer(0.0f)
{
    // Load texture into the inherited gameTexture member variable (from GameObject)
    // This ensures the texture lifetime matches the object lifetime
    if (!gameTexture.loadFromFile("assets/player.png"))
    {
        cerr << "ERROR: Could not load player texture from assets/player.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
    }
    else
    {
        // Initialize sprite with the loaded texture (SFML 3 requires texture in constructor)
        // This ensures the sprite maintains a reference to gameTexture throughout object lifetime
        gameSprite = sf::Sprite(gameTexture);

        // BANKING EFFECT: Set origin to center of sprite for proper rotation
        // This is CRITICAL - without centered origin, rotation will look wrong
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));

        //Spawn at bottom middle instead of center
        positionX = screenWidth / 2.0f;
        positionY = screenHeight - 100.0f;  // Start at bottom middle

        //Scale down the spaceship sprite to make it smaller
        gameSprite.setScale(sf::Vector2f(0.5f, 0.5f));

        // Position is now the center of the sprite (since origin is centered)
        // Center horizontally on screen
        positionX = screenWidth / 2.0f;
        // Keep vertical position at bottom middle
        positionY = screenHeight - 100.0f;

        // Initialize rotation to 0 (upright)
        // currentTilt is already initialized to 0.0f in constructor initializer list
        gameSprite.setRotation(sf::degrees(currentTilt));

        gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    }
}

// Destructor implementation
Spaceship::~Spaceship()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Update function - called every frame
void Spaceship::update(float deltaTime)
{
    handleInput(deltaTime);
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    // Rotation is handled in handleInput() and applied here
    
    // ========================================================================
    // POWER-UP TIMER LOGIC: Decrease timer and deactivate effects when expired
    // ========================================================================
    if (powerUpTimer > 0.0f)
    {
        powerUpTimer -= deltaTime;
        
        // If timer expires, deactivate all power-up effects
        if (powerUpTimer <= 0.0f)
        {
            isDoubleFireActive = false;
            isSpeedBoostActive = false;
            powerUpTimer = 0.0f;
        }
    }
    
    // ========================================================================
    // VISUAL FEEDBACK: Change sprite color based on active power-ups
    // ========================================================================
    // VISUAL FEEDBACK: Change color if power-up is active
    if (isDoubleFireActive)
    {
        gameSprite.setColor(sf::Color::Cyan);
    }
    else if (isSpeedBoostActive)
    {
        gameSprite.setColor(sf::Color::Green);
    }
    else
    {
        gameSprite.setColor(sf::Color::White);
    }
}

// Draw function - renders the spaceship to the screen
void Spaceship::draw(sf::RenderWindow& window) const
{
    window.draw(gameSprite);
}

// Getter function - returns center X position (for bullet spawning)
float Spaceship::getCenterX() const
{
    return positionX;
}

// Getter function - returns center Y position (for bullet spawning)
float Spaceship::getCenterY() const
{
    return positionY;
}

// Getter function - returns current tilt angle (for directional shooting)
float Spaceship::getCurrentTilt() const
{
    return currentTilt;
}

// Getter function - returns current number of lives
int Spaceship::getLives() const
{
    return lives;
}

// Modifier function - decreases lives by 1
void Spaceship::loseLife()
{
    if (lives > 0)
    {
        lives--;
    }
}

// Reset function - sets lives back to 3 (for game restart)
void Spaceship::resetLives()
{
    lives = 3;
}

// Check function - returns true if player is dead (lives <= 0)
bool Spaceship::isDead() const
{
    return lives <= 0;
}

// Power-up activation function - activates double fire effect
void Spaceship::activateDoubleFire()
{
    isDoubleFireActive = true;
    powerUpTimer = 5.0f;  // Effect lasts 5 seconds
}

// Power-up activation function - activates bullet speed boost effect
void Spaceship::activateSpeedBoost()
{
    isSpeedBoostActive = true;
    powerUpTimer = 5.0f;  // Effect lasts 5 seconds
}

// Power-up activation function - restores life to maximum (3)
void Spaceship::restoreLife()
{
    if (lives < 3)
    {
        lives = 3;  // Restore to maximum lives
    }
}

// Getter function - returns whether double fire is active
bool Spaceship::getIsDoubleFireActive() const
{
    return isDoubleFireActive;
}

// Getter function - returns whether bullet speed boost is active
bool Spaceship::getIsSpeedBoostActive() const
{
    return isSpeedBoostActive;
}

// Operator overloading for resource combination
// Demonstrates: Operator Overloading
// Allows syntax: *player += *powerUp;
void Spaceship::operator+=(const PowerUp& powerUp)
{
    // Switch on power-up type to activate appropriate effect
    int powerUpType = powerUp.getType();
    
    if (powerUpType == PowerUp::TYPE_DOUBLE)
    {
        // Case DOUBLE: Activate double fire
        this->activateDoubleFire();
    }
    else if (powerUpType == PowerUp::TYPE_RESTORE)
    {
        // Case RESTORE: Restore life
        this->restoreLife();
    }
    else if (powerUpType == PowerUp::TYPE_SPEED)
    {
        // Case SPEED: Activate bullet speed boost
        this->activateSpeedBoost();
    }
}

// Reset function - resets position and rotation (for respawn after losing a life)
// If no parameters provided, uses default spawn position (bottom middle)
void Spaceship::resetPosition(float x, float y)
{
    // Reset position
    setPosition(x, y);
    
    // Reset rotation to upright (0 degrees)
    currentTilt = 0.0f;
    gameSprite.setRotation(sf::degrees(0.0f));
}

// ============================================================================
// PROJECTILE IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Takes spawn position, angle in degrees, and optional speed (default 500.0f)
// Calculates velocity components using trigonometry
Projectile::Projectile(float spawnX, float spawnY, float angleDegrees, float speed) : bulletSpeed(speed), velocityX(0.0f), velocityY(0.0f), isActive(true)
{
    // Load bullet texture with error checking
    if (!gameTexture.loadFromFile("assets/bullet.png"))
    {
        cerr << "ERROR: Could not load bullet texture from assets/bullet.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        isActive = false;  // Deactivate if texture fails to load
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);

        // Set origin to center for proper rotation
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));

        // Set initial position
        positionX = spawnX;
        positionY = spawnY;
        gameSprite.setPosition(sf::Vector2f(positionX, positionY));

        // ========================================================================
        // DIRECTIONAL SHOOTING: Calculate velocity components using trigonometry
        // ========================================================================
        // Convert angle from degrees to radians
        // Formula: radians = degrees * (PI / 180)
        float angleRadians = angleDegrees * 3.14159f / 180.0f;

        // Calculate velocity vector components using trigonometry:
        // In a unit circle, sin(angle) gives the X component and cos(angle) gives the Y component
        // 
        // SIN (sine) explanation:
        //   - sin(angle) = opposite / hypotenuse
        //   - For angle 0°: sin(0) = 0 (no horizontal movement)
        //   - For angle 90°: sin(90) = 1 (full speed to the right)
        //   - For angle -90°: sin(-90) = -1 (full speed to the left)
        //   - velocityX = speed * sin(angle) gives horizontal component
        //
        // COS (cosine) explanation:
        //   - cos(angle) = adjacent / hypotenuse
        //   - For angle 0°: cos(0) = 1 (full speed upward, since Y=0 is top)
        //   - For angle 90°: cos(90) = 0 (no vertical movement)
        //   - For angle 180°: cos(180) = -1 (full speed downward)
        //   - Note: We use NEGATIVE cos because in screen coordinates, Y increases downward
        //   - velocityY = -speed * cos(angle) gives vertical component (negative for upward)
        velocityX = bulletSpeed * sin(angleRadians);
        velocityY = -bulletSpeed * cos(angleRadians);  // Negative because Y=0 is top of screen

        // Set bullet sprite rotation to match the firing angle (visual alignment)
        gameSprite.setRotation(sf::degrees(angleDegrees));
    }
}

// Destructor implementation
Projectile::~Projectile()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Update function - called every frame
void Projectile::update(float deltaTime)
{
    // Only update if bullet is active
    if (!isActive)
    {
        return;
    }

    // DIRECTIONAL MOVEMENT: Move bullet using velocity components
    // Instead of moving only upward, move in the direction calculated from angle
    positionX += velocityX * deltaTime;
    positionY += velocityY * deltaTime;

    // Check if bullet has gone off any edge of the screen
    // Deactivate when bullet leaves the visible area (1280x720)
    if (positionX < 0.0f || positionX > 1280.0f || positionY < 0.0f || positionY > 720.0f)
    {
        isActive = false;  // Deactivate when off-screen
    }

    // Update sprite position
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Draw function - renders the bullet to the screen
void Projectile::draw(sf::RenderWindow& window) const
{
    // Only draw if bullet is active
    if (isActive)
    {
        window.draw(gameSprite);
    }
}

// Getter function - returns whether bullet is active
bool Projectile::getIsActive() const
{
    return isActive;
}

// Setter function - deactivate bullet
void Projectile::deactivate()
{
    isActive = false;
}

// Setter function - set bullet speed (for speed boost power-up)
// Recalculates velocity components when speed changes
void Projectile::setSpeed(float newSpeed)
{
    bulletSpeed = newSpeed;
    
    // Recalculate velocity components with new speed
    // Get current rotation angle from sprite
    float currentAngle = gameSprite.getRotation().asDegrees();
    float angleRadians = currentAngle * 3.14159f / 180.0f;
    
    // Recalculate velocity vector components
    velocityX = bulletSpeed * sin(angleRadians);
    velocityY = -bulletSpeed * cos(angleRadians);  // Negative because Y=0 is top of screen
}

// ============================================================================
// BULLET MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Allocates dynamic array of Projectile pointers
BulletManager::BulletManager(int maxBullets) : capacity(maxBullets), count(0)
{
    // Allocate dynamic array of pointers
    // Demonstrates: Dynamic Memory Management with new[]
    bullets = new Projectile * [capacity];

    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        bullets[i] = nullptr;
    }
}

// Destructor implementation
// Cleans up all bullets and the array itself
BulletManager::~BulletManager()
{
    cleanup();

    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] bullets;
    bullets = nullptr;
}

// Spawn a new bullet at specified position with angle and optional speed
// If speed is not provided, uses default bullet speed (500.0f)
void BulletManager::spawnBullet(float x, float y, float angleDegrees, float speed)
{
    // Check if we have space for a new bullet
    if (count >= capacity)
    {
        cerr << "WARNING: Bullet capacity reached! Cannot spawn more bullets." << endl;
        return;
    }

    // Create a new Projectile on the heap with position, angle, and speed
    // Demonstrates: Dynamic Memory Management with new
    bullets[count] = new Projectile(x, y, angleDegrees, speed);

    // Increment count
    count++;
}

// Update all active bullets
// Uses "Swap and Pop" logic to efficiently remove inactive bullets
void BulletManager::update(float deltaTime)
{
    // Loop through all bullets from back to front
    // This allows us to safely remove elements while iterating
    int i = 0;
    while (i < count)
    {
        // Update the bullet
        if (bullets[i] != nullptr)
        {
            bullets[i]->update(deltaTime);

            // Check if bullet is inactive
            if (!bullets[i]->getIsActive())
            {
                // SWAP AND POP LOGIC:
                // 1. Delete the inactive bullet
                delete bullets[i];
                bullets[i] = nullptr;

                // 2. Move the last bullet into this slot (swap)
                count--;  // Decrease count first
                if (count > 0 && i < count)
                {
                    bullets[i] = bullets[count];
                    bullets[count] = nullptr;
                }

                // 3. Don't increment i - check the same slot again
                // (because we just moved a bullet there)
                continue;
            }
        }

        // Move to next bullet
        i++;
    }
}

// Draw all active bullets
void BulletManager::draw(sf::RenderWindow& window) const
{
    // Loop through all active bullets and draw them
    for (int i = 0; i < count; i++)
    {
        if (bullets[i] != nullptr)
        {
            bullets[i]->draw(window);
        }
    }
}

// Cleanup function - removes all bullets
void BulletManager::cleanup()
{
    // Delete all bullets
    for (int i = 0; i < count; i++)
    {
        if (bullets[i] != nullptr)
        {
            delete bullets[i];
            bullets[i] = nullptr;
        }
    }

    // Reset count
    count = 0;
}

// Getter function - returns current bullet count
int BulletManager::getCount() const
{
    return count;
}

// Getter function - returns pointer to bullets array (for collision detection)
Projectile** BulletManager::getBullets() const
{
    return bullets;
}

// Reset function - clears all bullets (for game restart)
void BulletManager::reset()
{
    // Delete all bullets
    cleanup();
    // Count is already reset to 0 by cleanup()
}

// ============================================================================
// ENEMY IMPLEMENTATION
// ============================================================================

// Constructor implementation
Enemy::Enemy() : health(1), scoreValue(0)
{
    // Base enemy initialization
    // Derived classes will set specific health and score values
}

// Virtual destructor implementation
Enemy::~Enemy()
{
    // Base class destructor - virtual keyword ensures proper cleanup chain
}

// Virtual function - reduces health when enemy takes damage
void Enemy::takeDamage(int damage)
{
    health -= damage;
    if (health < 0)
    {
        health = 0;  // Ensure health doesn't go negative
    }
}

// Getter function - returns current health
int Enemy::getHealth() const
{
    return health;
}

// Getter function - returns score value
int Enemy::getScoreValue() const
{
    return scoreValue;
}

// Check if enemy is dead
bool Enemy::isDead() const
{
    return health <= 0;
}

// Virtual function to check if enemy should be removed
bool Enemy::shouldBeRemoved() const
{
    return isDead();
}

// ============================================================================
// ENEMY BULLET MANAGER IMPLEMENTATION
// ============================================================================

// Forward declaration helper - EnemyBullet is a simple downward-moving projectile
// We'll reuse Projectile class but spawn it with 180 degree angle (straight down)
// and color it RED in the draw function

// Constructor implementation
// Allocates dynamic array of Projectile pointers
EnemyBulletManager::EnemyBulletManager(int maxBullets) : capacity(maxBullets), count(0)
{
    // Allocate dynamic array of pointers
    // Demonstrates: Dynamic Memory Management with new[]
    enemyBullets = new Projectile*[capacity];
    
    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        enemyBullets[i] = nullptr;
    }
}

// Destructor implementation
// Cleans up all bullets and the array itself
EnemyBulletManager::~EnemyBulletManager()
{
    cleanup();
    
    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] enemyBullets;
    enemyBullets = nullptr;
}

// Spawn a new enemy bullet at specified position (moves DOWN)
// Uses Projectile class with 180 degree angle (straight down)
void EnemyBulletManager::spawnBullet(float x, float y)
{
    // Check if we have space for a new bullet
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy bullet capacity reached! Cannot spawn more bullets." << endl;
        return;
    }
    
    // Create a new Projectile on the heap with 180 degree angle (straight down)
    // Demonstrates: Dynamic Memory Management with new
    enemyBullets[count] = new Projectile(x, y, 180.0f);  // 180 degrees = straight down
    
    // Increment count
    count++;
}

// Update all active bullets (moves them downward)
// Uses "Swap and Pop" logic to efficiently remove inactive bullets
void EnemyBulletManager::update(float deltaTime)
{
    // Loop through all bullets from back to front
    // This allows us to safely remove elements while iterating
    int i = 0;
    while (i < count)
    {
        // Update the bullet
        if (enemyBullets[i] != nullptr)
        {
            enemyBullets[i]->update(deltaTime);
            
            // Check if bullet is inactive
            if (!enemyBullets[i]->getIsActive())
            {
                // SWAP AND POP LOGIC:
                // 1. Delete the inactive bullet
                delete enemyBullets[i];
                enemyBullets[i] = nullptr;
                
                // 2. Move the last bullet into this slot (swap)
                count--;  // Decrease count first
                if (count > 0 && i < count)
                {
                    enemyBullets[i] = enemyBullets[count];
                    enemyBullets[count] = nullptr;
                }
                
                // 3. Don't increment i - check the same slot again
                // (because we just moved a bullet there)
                continue;
            }
        }
        
        // Move to next bullet
        i++;
    }
}

// Draw all active bullets (colored RED)
void EnemyBulletManager::draw(sf::RenderWindow& window) const
{
    // Loop through all active bullets and draw them with RED color
    // Since we can't easily modify the sprite color (it's protected in GameObject),
    // we'll draw a simple red circle at each bullet's position
    for (int i = 0; i < count; i++)
    {
        if (enemyBullets[i] != nullptr && enemyBullets[i]->getIsActive())
        {
            // Get bullet position using getBounds (we know it's centered)
            sf::FloatRect bounds = enemyBullets[i]->getBounds();
            float bulletX = bounds.position.x + bounds.size.x / 2.0f;
            float bulletY = bounds.position.y + bounds.size.y / 2.0f;
            
            // Draw a red circle to represent enemy bullet
            sf::CircleShape redBullet(4.0f);  // Small red circle
            redBullet.setFillColor(sf::Color::Red);
            redBullet.setPosition(sf::Vector2f(bulletX - 4.0f, bulletY - 4.0f));
            window.draw(redBullet);
        }
    }
}

// Cleanup function - removes all bullets
void EnemyBulletManager::cleanup()
{
    // Delete all bullets
    for (int i = 0; i < count; i++)
    {
        if (enemyBullets[i] != nullptr)
        {
            delete enemyBullets[i];
            enemyBullets[i] = nullptr;
        }
    }
    
    // Reset count
    count = 0;
}

// Getter function - returns current bullet count
int EnemyBulletManager::getCount() const
{
    return count;
}

// Getter function - returns pointer to bullets array (for collision detection)
Projectile** EnemyBulletManager::getBullets() const
{
    return enemyBullets;
}

// Reset function - clears all bullets (for game restart)
void EnemyBulletManager::reset()
{
    // Delete all bullets
    cleanup();
    // Count is already reset to 0 by cleanup()
}

// ============================================================================
// BASIC ENEMY IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Spawns enemy at specified Y position with random X
// Takes fixedYPosition to keep enemy at specific height (horizontal patrol)
// Takes zigzag parameter to enable zigzag movement pattern
BasicEnemy::BasicEnemy(float fixedYPosition, bool zigzag) : speedX(200.0f), movingRight(true), isActive(true), shootTimer(0.0f), shootInterval(2.0f), fixedY(fixedYPosition), bulletManager(nullptr), speedMultiplier(1.0f), isZigZag(zigzag), initialY(fixedYPosition), timeAlive(0.0f)
{
    // Load enemy texture with error checking
    if (!gameTexture.loadFromFile("assets/enemy_simple.png"))
    {
        cerr << "ERROR: Could not load enemy texture from assets/enemy_simple.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        isActive = false;  // Deactivate if texture fails to load
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);
        
        // Set origin to center for proper rotation (if needed later)
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));
        
        //Scale enemy to match player size (0.5f scale factor)
        // This makes enemies appropriately sized relative to the player ship
        gameSprite.setScale(sf::Vector2f(0.5f, 0.5f));
        
        // Set random X position within screen width (0 to 1280)
        // Y position is fixed (passed in constructor) - enemies patrol horizontally
        positionX = static_cast<float>(rand() % 1280);
        positionY = fixedY;  // Use fixed Y position for horizontal patrol
        
        // Set enemy properties
        health = 1;          // Basic enemy has 1 health point
        scoreValue = 10;     // Worth 10 points when destroyed
        
        gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    }
}

// Destructor implementation
BasicEnemy::~BasicEnemy()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Set bullet manager pointer (called by EnemyManager)
void BasicEnemy::setBulletManager(EnemyBulletManager* mgr)
{
    bulletManager = mgr;
}

// Set speed multiplier (for difficulty scaling)
void BasicEnemy::setSpeedMultiplier(float multiplier)
{
    speedMultiplier = multiplier;
}

// Set shoot interval (for derived classes like AdvancedEnemy)
void BasicEnemy::setShootInterval(float interval)
{
    shootInterval = interval;
}

// Update function - called every frame
// Overrides pure virtual update from GameObject
void BasicEnemy::update(float deltaTime)
{
    // Only update if enemy is active
    if (!isActive)
    {
        return;
    }
    
    // ========================================================================
    // HORIZONTAL PATROL MOVEMENT: Left <-> Right bouncing off screen edges
    // ========================================================================
    // Get sprite width for boundary checking (accounting for scale)
    float spriteWidth = gameSprite.getLocalBounds().size.x * gameSprite.getScale().x;
    float halfWidth = spriteWidth / 2.0f;
    
    // Move horizontally based on direction (apply speed multiplier)
    if (movingRight)
    {
        positionX += speedX * speedMultiplier * deltaTime;
        
        // Boundary check: right edge
        // If enemy center + half width exceeds screen width, bounce left
        if (positionX + halfWidth > 1280.0f)
        {
            positionX = 1280.0f - halfWidth;  // Clamp to edge
            movingRight = false;  // Change direction
        }
    }
    else
    {
        positionX -= speedX * speedMultiplier * deltaTime;
        
        // Boundary check: left edge
        // If enemy center - half width is less than 0, bounce right
        if (positionX - halfWidth < 0.0f)
        {
            positionX = halfWidth;  // Clamp to edge
            movingRight = true;  // Change direction
        }
    }
    
    // ========================================================================
    // VERTICAL MOVEMENT: ZigZag or Linear
    // ========================================================================
    // Update time alive for sine wave calculation
    timeAlive += deltaTime;
    
    // Apply vertical movement based on zigzag mode
    if (isZigZag)
    {
        // ZigZag movement: Bob up and down using sine wave
        positionY = initialY + sin(timeAlive * 3.0f) * 50.0f;
    }
    else
    {
        // Linear movement: Keep Y position fixed
        positionY = fixedY;
    }
    
    // ========================================================================
    // SHOOTING SYSTEM: Fire bullets downward at intervals
    // ========================================================================
    // Update shoot timer
    shootTimer -= deltaTime;
    
    // When timer expires, fire a bullet downward
    if (shootTimer <= 0.0f && bulletManager != nullptr)
    {
        // Spawn bullet at enemy's center position
        bulletManager->spawnBullet(positionX, positionY);
        
        // Reset timer
        shootTimer = shootInterval;
    }
    
    // Update sprite position
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Draw function - renders the enemy to the screen
void BasicEnemy::draw(sf::RenderWindow& window) const
{
    // Only draw if enemy is active
    if (isActive)
    {
        window.draw(gameSprite);
    }
}

// Getter function - returns whether enemy is active
bool BasicEnemy::getIsActive() const
{
    return isActive;
}

// Override shouldBeRemoved to check both dead and inactive states
bool BasicEnemy::shouldBeRemoved() const
{
    return isDead() || !isActive;
}

// ============================================================================
// ADVANCED ENEMY IMPLEMENTATION
// Demonstrates: Multilevel Inheritance (AdvancedEnemy : BasicEnemy : Enemy : GameObject)
// ============================================================================

// Constructor implementation
// Calls BasicEnemy constructor with zigzag enabled for advanced movement
AdvancedEnemy::AdvancedEnemy(float fixedYPosition) : BasicEnemy(fixedYPosition, true), chargeTimer(0.0f), chargeInterval(3.0f), isCharging(false), chargeSpeed(2.0f)
{
    // Advanced enemy inherits all BasicEnemy functionality
    // Additional initialization for charge attack
    // Set higher health and score value for advanced enemy
    health = 2;          // Advanced enemy has 2 health points (takes 2 hits to kill)
    scoreValue = 25;     // Worth 25 points when destroyed (more than basic enemy)
    
    // Set faster shooting interval for advanced enemy using public setter
    // Demonstrates: Multilevel Inheritance - Using Parent Class Methods
    setShootInterval(1.5f);  // Shoots more frequently than basic enemy (1.5s vs 2.0s)
}

// Destructor implementation
AdvancedEnemy::~AdvancedEnemy()
{
    // Automatic cleanup - parent class destructor handles sprite and texture cleanup
}

// Override update function to add charge attack behavior
// Demonstrates: Multilevel Inheritance - Overriding Methods from Parent Class
void AdvancedEnemy::update(float deltaTime)
{
    // First call parent class update to handle basic movement and shooting
    // This demonstrates multilevel inheritance - calling parent's method
    BasicEnemy::update(deltaTime);
    
    // Only add advanced behavior if enemy is active
    // Use public getter method (isActive is private in parent class)
    if (!getIsActive())
    {
        return;
    }
    
    // ========================================================================
    // CHARGE ATTACK SYSTEM: Periodically charge at player
    // ========================================================================
    // Update charge timer
    chargeTimer -= deltaTime;
    
    // When timer expires, initiate charge attack
    if (chargeTimer <= 0.0f && !isCharging)
    {
        isCharging = true;
        chargeTimer = chargeInterval;  // Reset timer for next charge
        
        // During charge, temporarily increase speed by applying charge speed multiplier
        // Use setSpeedMultiplier with a higher value (parent's current multiplier * chargeSpeed)
        // Since we can't access parent's private speedMultiplier directly,
        // we'll use a fixed multiplier that represents the charge boost
        setSpeedMultiplier(chargeSpeed);
    }
    
    // End charge after 1 second
    if (isCharging && chargeTimer <= chargeInterval - 1.0f)
    {
        isCharging = false;
        // Reset speed multiplier to normal (1.0f base)
        setSpeedMultiplier(1.0f);
    }
}

// Override draw function to add visual effect during charge
// Demonstrates: Multilevel Inheritance - Overriding Methods from Parent Class
void AdvancedEnemy::draw(sf::RenderWindow& window) const
{
    // First call parent class draw to render the sprite
    // This demonstrates multilevel inheritance - calling parent's method
    BasicEnemy::draw(window);
    
    // Add visual effect during charge (red glow)
    // Use public getter method (isActive is private in parent class)
    if (getIsActive() && isCharging)
    {
        // Draw a red glow effect around the enemy during charge
        // This is a simple visual indicator
        sf::CircleShape chargeGlow(30.0f);
        // Use getPositionX() and getPositionY() from GameObject (parent's parent)
        chargeGlow.setPosition(sf::Vector2f(getPositionX() - 30.0f, getPositionY() - 30.0f));
        chargeGlow.setFillColor(sf::Color(255, 0, 0, 100));  // Red with transparency
        window.draw(chargeGlow);
    }
}

// Getter function - check if enemy is charging
bool AdvancedEnemy::getIsCharging() const
{
    return isCharging;
}

// ============================================================================
// BOSS ENEMY IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Spawns boss at top of screen
BossEnemy::BossEnemy() : shootTimer(1.0f), speedX(100.0f), movingRight(true), bulletManager(nullptr)
{
    // Set boss properties first
    health = 10;         // Boss has 10 health points (10 hits to kill)
    scoreValue = 1000;   // Worth 1000 points when destroyed
    
    // Set initial position at top center of screen
    positionX = 640.0f;  // Center of screen (1280 / 2)
    positionY = 100.0f;  // Top of screen
    
    // Load boss texture with error checking
    bool textureLoaded = gameTexture.loadFromFile("assets/boss.png");
    if (!textureLoaded)
    {
        cerr << "ERROR: Could not load boss texture from assets/boss.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        cerr << "Boss will still be created but may not display correctly." << endl;
    }
    
    // Initialize sprite with the loaded texture
    gameSprite = sf::Sprite(gameTexture);
    
    // Set origin to center for proper positioning (only if texture loaded successfully)
    if (textureLoaded)
    {
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));
        
        // Scale boss to make it BIG (1.5f as specified)
        gameSprite.setScale(sf::Vector2f(1.5f, 1.5f));
    }
    
    // Set sprite position
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Destructor implementation
BossEnemy::~BossEnemy()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Set bullet manager pointer (called by EnemyManager)
void BossEnemy::setBulletManager(EnemyBulletManager* mgr)
{
    bulletManager = mgr;
}

// Update function - called every frame
// Overrides pure virtual update from GameObject
void BossEnemy::update(float deltaTime)
{
    // ========================================================================
    // HORIZONTAL PATROL MOVEMENT: Left <-> Right bouncing off screen edges
    // ========================================================================
    // Get sprite width for boundary checking (accounting for scale)
    // Use a default width if texture failed to load
    sf::FloatRect bounds = gameSprite.getLocalBounds();
    float spriteWidth = bounds.size.x;
    if (spriteWidth <= 0.0f)
    {
        spriteWidth = 100.0f;  // Default width if texture not loaded
    }
    spriteWidth *= gameSprite.getScale().x;
    float halfWidth = spriteWidth / 2.0f;
    
    // Move horizontally based on direction (slow movement)
    if (movingRight)
    {
        positionX += speedX * deltaTime;
        
        // Boundary check: right edge
        if (positionX + halfWidth > 1280.0f)
        {
            positionX = 1280.0f - halfWidth;  // Clamp to edge
            movingRight = false;  // Change direction
        }
    }
    else
    {
        positionX -= speedX * deltaTime;
        
        // Boundary check: left edge
        if (positionX - halfWidth < 0.0f)
        {
            positionX = halfWidth;  // Clamp to edge
            movingRight = true;  // Change direction
        }
    }
    
    // Keep Y position fixed at top of screen (no zigzag for boss)
    positionY = 100.0f;
    
    // ========================================================================
    // SHOOTING SYSTEM: Double Fire (two bullets at x-40 and x+40)
    // ========================================================================
    // Update shoot timer
    shootTimer -= deltaTime;
    
    // When timer expires, fire two bullets
    if (shootTimer <= 0.0f && bulletManager != nullptr)
    {
        // Fire Bullet 1 at x - 40
        bulletManager->spawnBullet(positionX - 40.0f, positionY);
        
        // Fire Bullet 2 at x + 40
        bulletManager->spawnBullet(positionX + 40.0f, positionY);
        
        // Reset timer
        shootTimer = 1.0f;
    }
    
    // Update sprite position
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Draw function - renders the boss to the screen
void BossEnemy::draw(sf::RenderWindow& window) const
{
    // Always draw the boss (it doesn't have an isActive flag like BasicEnemy)
    window.draw(gameSprite);
}

// Override shouldBeRemoved to only check if dead (boss doesn't have isActive flag)
bool BossEnemy::shouldBeRemoved() const
{
    return isDead();
}

// ============================================================================
// ENEMY MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Allocates dynamic array of Enemy pointers
EnemyManager::EnemyManager(int maxEnemies) : capacity(maxEnemies), count(0), spawnTimer(0.0f), spawnInterval(2.0f)
{
    // Allocate dynamic array of pointers
    // Demonstrates: Dynamic Memory Management with new[]
    enemies = new Enemy*[capacity];
    
    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        enemies[i] = nullptr;
    }
    
    // Seed random number generator for enemy spawn positions
    srand(static_cast<unsigned int>(time(nullptr)));
}

// Destructor implementation
// Cleans up all enemies and the array itself
EnemyManager::~EnemyManager()
{
    cleanup();
    
    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] enemies;
    enemies = nullptr;
}

// Spawn a new enemy at random Y position (old method - kept for compatibility)
void EnemyManager::spawnEnemy(bool zigzag)
{
    // Check if we have space for a new enemy
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy capacity reached! Cannot spawn more enemies." << endl;
        return;
    }
    
    // Create a new BasicEnemy on the heap at random Y position
    // Demonstrates: Dynamic Memory Management with new
    float randomY = static_cast<float>(rand() % 300) + 50.0f;  // Y between 50 and 350
    enemies[count] = new BasicEnemy(randomY, zigzag);
    
    // Increment count
    count++;
}

// Spawn an advanced enemy (demonstrates multilevel inheritance)
void EnemyManager::spawnAdvancedEnemy(float fixedYPosition)
{
    // Check if we have space for a new enemy
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy capacity reached! Cannot spawn advanced enemy." << endl;
        return;
    }
    
    // Create a new AdvancedEnemy on the heap
    // Demonstrates: Dynamic Memory Management with new, Multilevel Inheritance
    enemies[count] = new AdvancedEnemy(fixedYPosition);
    
    // Increment count
    count++;
}

// Spawn a boss enemy
void EnemyManager::spawnBoss()
{
    // Check if we have space for a new enemy
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy capacity reached! Cannot spawn boss." << endl;
        return;
    }
    
    // Create a new BossEnemy on the heap
    // Demonstrates: Dynamic Memory Management with new
    enemies[count] = new BossEnemy();
    
    // Debug output to verify boss is being spawned
    if (enemies[count] != nullptr)
    {
        cerr << "BOSS SPAWNED: Boss enemy created successfully at position (" 
             << enemies[count]->getPositionX() << ", " << enemies[count]->getPositionY() << ")" << endl;
    }
    
    // Increment count
    count++;
}

// Spawn enemy at specific Y position (for Level 1 fixed rows)
void EnemyManager::spawnEnemyAtY(float yPosition)
{
    // Check if we have space for a new enemy
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy capacity reached! Cannot spawn more enemies." << endl;
        return;
    }
    
    // Create a new BasicEnemy on the heap at specified Y position
    // Demonstrates: Dynamic Memory Management with new
    enemies[count] = new BasicEnemy(yPosition);
    
    // Increment count
    count++;
}

// Spawn enemy at specific X and Y position (for Level 1 fixed positions)
void EnemyManager::spawnEnemyAtPosition(float xPosition, float yPosition, float speedMultiplier, bool zigzag)
{
    // Check if we have space for a new enemy
    if (count >= capacity)
    {
        cerr << "WARNING: Enemy capacity reached! Cannot spawn more enemies." << endl;
        return;
    }
    
    // Create a new BasicEnemy on the heap at specified Y position with zigzag option
    // Demonstrates: Dynamic Memory Management with new
    enemies[count] = new BasicEnemy(yPosition, zigzag);
    
    // Set the X position and speed multiplier after creation
    if (enemies[count] != nullptr)
    {
        enemies[count]->setPosition(xPosition, yPosition);
        
        // Set speed multiplier for difficulty scaling
        BasicEnemy* basicEnemy = dynamic_cast<BasicEnemy*>(enemies[count]);
        if (basicEnemy != nullptr)
        {
            basicEnemy->setSpeedMultiplier(speedMultiplier);
        }
    }
    
    // Increment count
    count++;
}

// Update all active enemies
// Takes EnemyBulletManager pointer to pass to enemies for shooting
// Uses "Swap and Pop" logic to efficiently remove inactive/dead enemies
void EnemyManager::update(float deltaTime, EnemyBulletManager* bulletMgr)
{
    // Note: We don't auto-spawn enemies in Level 1 - they're spawned manually at fixed positions
    // The spawn timer logic is disabled for Level 1 gameplay
    
    // Loop through all enemies
    // This allows us to safely remove elements while iterating
    int i = 0;
    while (i < count)
    {
        // Update the enemy
        if (enemies[i] != nullptr)
        {
            // Set bullet manager for BasicEnemy, AdvancedEnemy, or BossEnemy
            // Demonstrates: Polymorphism and Multilevel Inheritance
            BasicEnemy* basicEnemy = dynamic_cast<BasicEnemy*>(enemies[i]);
            if (basicEnemy != nullptr)
            {
                // This will work for both BasicEnemy and AdvancedEnemy (multilevel inheritance)
                basicEnemy->setBulletManager(bulletMgr);
            }
            else
            {
                // Try BossEnemy
                BossEnemy* bossEnemy = dynamic_cast<BossEnemy*>(enemies[i]);
                if (bossEnemy != nullptr)
                {
                    bossEnemy->setBulletManager(bulletMgr);
                }
            }
            
            // Update the enemy (polymorphic call - uses virtual function)
            enemies[i]->update(deltaTime);
            
            // Check if enemy should be removed (dead or inactive)
            // Uses virtual function shouldBeRemoved() for polymorphic behavior
            if (enemies[i]->shouldBeRemoved())
            {
                // SWAP AND POP LOGIC:
                // 1. Delete the inactive/dead enemy
                delete enemies[i];
                enemies[i] = nullptr;
                
                // 2. Move the last enemy into this slot (swap)
                count--;  // Decrease count first
                if (count > 0 && i < count)
                {
                    enemies[i] = enemies[count];
                    enemies[count] = nullptr;
                }
                
                // 3. Don't increment i - check the same slot again
                // (because we just moved an enemy there)
                continue;
            }
        }
        
        // Move to next enemy
        i++;
    }
}

// Draw all active enemies
void EnemyManager::draw(sf::RenderWindow& window) const
{
    // Loop through all active enemies and draw them
    for (int i = 0; i < count; i++)
    {
        if (enemies[i] != nullptr)
        {
            enemies[i]->draw(window);
        }
    }
}

// Cleanup function - removes all enemies
void EnemyManager::cleanup()
{
    // Delete all enemies
    for (int i = 0; i < count; i++)
    {
        if (enemies[i] != nullptr)
        {
            delete enemies[i];
            enemies[i] = nullptr;
        }
    }
    
    // Reset count
    count = 0;
}

// Getter function - returns current enemy count
int EnemyManager::getCount() const
{
    return count;
}

// Check collision with bullets (for future implementation)
Enemy* EnemyManager::checkCollision(float x, float y, float radius)
{
    // This will be used for bullet-enemy collision detection
    // Returns pointer to enemy if collision detected, nullptr otherwise
    for (int i = 0; i < count; i++)
    {
        if (enemies[i] != nullptr && !enemies[i]->isDead())
        {
            // Simple distance-based collision check
            float dx = enemies[i]->getPositionX() - x;
            float dy = enemies[i]->getPositionY() - y;
            float distance = sqrt(dx * dx + dy * dy);
            
            if (distance < radius)
            {
                return enemies[i];
            }
        }
    }
    return nullptr;
}

// Getter function - returns pointer to enemies array (for collision detection)
Enemy** EnemyManager::getEnemies() const
{
    return enemies;
}

// Reset function - clears all enemies and resets spawn timer (for game restart)
void EnemyManager::reset()
{
    // Delete all enemies
    cleanup();
    // Reset spawn timer
    spawnTimer = 0.0f;
    // Count is already reset to 0 by cleanup()
}

// ============================================================================
// ASTEROID IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Spawns asteroid at random X position, above the screen
Asteroid::Asteroid() : fallSpeed(150.0f), rotationSpeed(45.0f), currentRotation(0.0f), isActive(true), speedMultiplier(1.0f)
{
    // Load asteroid texture with error checking
    if (!gameTexture.loadFromFile("assets/asteroid.png"))
    {
        cerr << "ERROR: Could not load asteroid texture from assets/asteroid.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        isActive = false;  // Deactivate if texture fails to load
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);
        
        // Set origin to center for proper rotation
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));
        
        // Scale asteroid to appropriate size (smaller than player ship)
        gameSprite.setScale(sf::Vector2f(0.25f, 0.25f));
        
        // Set random X position within screen width (0 to 1280)
        // Y position is -100 (above the screen)
        positionX = static_cast<float>(rand() % 1280);
        positionY = -100.0f;
        
        // Initialize rotation to random angle
        currentRotation = static_cast<float>(rand() % 360);
        gameSprite.setRotation(sf::degrees(currentRotation));
        
        gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    }
}

// Destructor implementation
Asteroid::~Asteroid()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Update function - called every frame
void Asteroid::update(float deltaTime)
{
    // Only update if asteroid is active
    if (!isActive)
    {
        return;
    }
    
    // Move asteroid straight down (increase Y coordinate, apply speed multiplier)
    positionY += fallSpeed * speedMultiplier * deltaTime;
    
    // Rotate asteroid slowly
    currentRotation += rotationSpeed * deltaTime;
    
    // Wrap rotation to 0-360 range (optional, but keeps values manageable)
    if (currentRotation >= 360.0f)
    {
        currentRotation -= 360.0f;
    }
    
    // Check if asteroid has gone off the bottom of the screen
    if (positionY > 720.0f)
    {
        isActive = false;  // Deactivate when off-screen
    }
    
    // Update sprite position and rotation
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    gameSprite.setRotation(sf::degrees(currentRotation));
}

// Draw function - renders the asteroid to the screen
void Asteroid::draw(sf::RenderWindow& window) const
{
    // Only draw if asteroid is active
    if (isActive)
    {
        window.draw(gameSprite);
    }
}

// Getter function - returns whether asteroid is active
bool Asteroid::getIsActive() const
{
    return isActive;
}

// Deactivate asteroid (when destroyed or off-screen)
void Asteroid::deactivate()
{
    isActive = false;
}

// Set speed multiplier (for difficulty scaling)
void Asteroid::setSpeedMultiplier(float multiplier)
{
    speedMultiplier = multiplier;
}

// ============================================================================
// ASTEROID MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Allocates dynamic array of Asteroid pointers
AsteroidManager::AsteroidManager(int maxAsteroids) : capacity(maxAsteroids), count(0), spawnTimer(0.0f), spawnInterval(3.0f), currentSpeedMultiplier(1.0f)
{
    // Allocate dynamic array of pointers
    // Demonstrates: Dynamic Memory Management with new[]
    asteroids = new Asteroid*[capacity];
    
    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        asteroids[i] = nullptr;
    }
    
    // Seed random number generator for asteroid spawn positions
    srand(static_cast<unsigned int>(time(nullptr)));
}

// Destructor implementation
// Cleans up all asteroids and the array itself
AsteroidManager::~AsteroidManager()
{
    cleanup();
    
    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] asteroids;
    asteroids = nullptr;
}

// Spawn a new asteroid at random X position, above screen
void AsteroidManager::spawnAsteroid()
{
    // Check if we have space for a new asteroid
    if (count >= capacity)
    {
        cerr << "WARNING: Asteroid capacity reached! Cannot spawn more asteroids." << endl;
        return;
    }
    
    // Create a new Asteroid on the heap
    // Demonstrates: Dynamic Memory Management with new
    asteroids[count] = new Asteroid();
    
    // Apply current speed multiplier to newly spawned asteroid
    if (asteroids[count] != nullptr)
    {
        asteroids[count]->setSpeedMultiplier(currentSpeedMultiplier);
    }
    
    // Increment count
    count++;
}

// Update all active asteroids
// Uses "Swap and Pop" logic to efficiently remove inactive asteroids
void AsteroidManager::update(float deltaTime)
{
    // Update spawn timer
    spawnTimer -= deltaTime;
    
    // Spawn new asteroid if timer has elapsed
    if (spawnTimer <= 0.0f)
    {
        spawnAsteroid();
        spawnTimer = spawnInterval;  // Reset timer
    }
    
    // Loop through all asteroids
    // This allows us to safely remove elements while iterating
    int i = 0;
    while (i < count)
    {
        // Update the asteroid
        if (asteroids[i] != nullptr)
        {
            asteroids[i]->update(deltaTime);
            
            // Check if asteroid is inactive
            if (!asteroids[i]->getIsActive())
            {
                // SWAP AND POP LOGIC:
                // 1. Delete the inactive asteroid
                delete asteroids[i];
                asteroids[i] = nullptr;
                
                // 2. Move the last asteroid into this slot (swap)
                count--;  // Decrease count first
                if (count > 0 && i < count)
                {
                    asteroids[i] = asteroids[count];
                    asteroids[count] = nullptr;
                }
                
                // 3. Don't increment i - check the same slot again
                // (because we just moved an asteroid there)
                continue;
            }
        }
        
        // Move to next asteroid
        i++;
    }
}

// Draw all active asteroids
void AsteroidManager::draw(sf::RenderWindow& window) const
{
    // Loop through all active asteroids and draw them
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i] != nullptr)
        {
            asteroids[i]->draw(window);
        }
    }
}

// Cleanup function - removes all asteroids
void AsteroidManager::cleanup()
{
    // Delete all asteroids
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i] != nullptr)
        {
            delete asteroids[i];
            asteroids[i] = nullptr;
        }
    }
    
    // Reset count
    count = 0;
}

// Getter function - returns current asteroid count
int AsteroidManager::getCount() const
{
    return count;
}

// Getter function - returns pointer to asteroids array (for collision detection)
Asteroid** AsteroidManager::getAsteroids() const
{
    return asteroids;
}

// Reset function - clears all asteroids (for game restart)
void AsteroidManager::reset()
{
    // Delete all asteroids
    cleanup();
    // Reset spawn timer
    spawnTimer = 0.0f;
    // Count is already reset to 0 by cleanup()
}

// Set speed multiplier for all active asteroids (for difficulty scaling)
void AsteroidManager::setSpeedMultiplierForAll(float multiplier)
{
    currentSpeedMultiplier = multiplier;  // Store for future spawns
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i] != nullptr)
        {
            asteroids[i]->setSpeedMultiplier(multiplier);
        }
    }
}

// Set spawn interval (for difficulty scaling)
void AsteroidManager::setSpawnInterval(float interval)
{
    spawnInterval = interval;
}

// ============================================================================
// POWER-UP IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Spawns power-up at specified position with given type
PowerUp::PowerUp(float spawnX, float spawnY, int type) : powerUpType(type), fallSpeed(100.0f), isActive(true)
{
    // Determine texture path based on type
    // Type constants: 0 = DOUBLE, 1 = RESTORE, 2 = SPEED (Bullet Speed Boost)
    string texturePath;
    if (type == PowerUp::TYPE_DOUBLE)  // Type 0: Double bullets
    {
        texturePath = "assets/double.png";
    }
    else if (type == PowerUp::TYPE_RESTORE)  // Type 1: Life restore
    {
        texturePath = "assets/restore.png";
    }
    else if (type == PowerUp::TYPE_SPEED)  // Type 2: Bullet speed boost (renamed from Rapid Fire)
    {
        texturePath = "assets/speed.png";
    }
    else
    {
        // Invalid type - deactivate
        isActive = false;
        return;
    }
    
    // Load power-up texture with error checking
    if (!gameTexture.loadFromFile(texturePath))
    {
        cerr << "ERROR: Could not load power-up texture from " << texturePath << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        isActive = false;  // Deactivate if texture fails to load
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);
        
        // Set origin to center for proper positioning
        float textureWidth = static_cast<float>(gameTexture.getSize().x);
        float textureHeight = static_cast<float>(gameTexture.getSize().y);
        gameSprite.setOrigin(sf::Vector2f(textureWidth / 2.0f, textureHeight / 2.0f));
        
        // Scale power-up to increased size (0.4f for better visibility)
        // Increased by 25% from 0.3f to make them easier to catch
        gameSprite.setScale(sf::Vector2f(0.4f, 0.4f));
        
        // Set initial position
        positionX = spawnX;
        positionY = spawnY;
        gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    }
}

// Destructor implementation
PowerUp::~PowerUp()
{
    // Automatic cleanup - sf::Sprite and sf::Texture handle their own cleanup
}

// Update function - called every frame
void PowerUp::update(float deltaTime)
{
    // Only update if power-up is active
    if (!isActive)
    {
        return;
    }
    
    // Move power-up slowly downward
    positionY += fallSpeed * deltaTime;
    
    // Check if power-up has gone off the bottom of the screen
    if (positionY > 720.0f)
    {
        isActive = false;  // Deactivate when off-screen
    }
    
    // Update sprite position
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
}

// Draw function - renders the power-up to the screen
void PowerUp::draw(sf::RenderWindow& window) const
{
    // Only draw if power-up is active
    if (isActive)
    {
        window.draw(gameSprite);
    }
}

// Getter function - check if power-up is active
bool PowerUp::getIsActive() const
{
    return isActive;
}

// Getter function - returns power-up type
int PowerUp::getType() const
{
    return powerUpType;
}

// Deactivate power-up (when collected or off-screen)
void PowerUp::deactivate()
{
    isActive = false;
}

// ============================================================================
// POWER-UP MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
PowerUpManager::PowerUpManager(int maxPowerUps) : capacity(maxPowerUps), count(0)
{
    // Allocate dynamic array of PowerUp pointers
    // Demonstrates: Dynamic Memory Management with new[]
    powerUps = new PowerUp*[capacity];
    
    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        powerUps[i] = nullptr;
    }
}

// Destructor implementation
PowerUpManager::~PowerUpManager()
{
    // Clean up all power-ups
    cleanup();
    
    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] powerUps;
    powerUps = nullptr;
}

// Spawn a new power-up at specified position with random type
void PowerUpManager::spawnPowerUp(float x, float y)
{
    // Check if we have space for a new power-up
    if (count >= capacity)
    {
        cerr << "WARNING: Power-up capacity reached! Cannot spawn more power-ups." << endl;
        return;
    }
    
    // Pick a random type (0, 1, or 2)
    int randomType = rand() % 3;  // 0 = DOUBLE, 1 = RESTORE, 2 = RAPID
    
    // Create a new PowerUp on the heap
    // Demonstrates: Dynamic Memory Management with new
    powerUps[count] = new PowerUp(x, y, randomType);
    
    // Increment count
    count++;
}

// Update all active power-ups
// Uses "Swap and Pop" logic to efficiently remove inactive power-ups
void PowerUpManager::update(float deltaTime)
{
    // Loop through all power-ups
    // This allows us to safely remove elements while iterating
    int i = 0;
    while (i < count)
    {
        // Update the power-up
        if (powerUps[i] != nullptr)
        {
            powerUps[i]->update(deltaTime);
            
            // Check if power-up is inactive
            if (!powerUps[i]->getIsActive())
            {
                // SWAP AND POP LOGIC:
                // 1. Delete the inactive power-up
                delete powerUps[i];
                powerUps[i] = nullptr;
                
                // 2. Move the last power-up to this position (swap)
                powerUps[i] = powerUps[count - 1];
                powerUps[count - 1] = nullptr;
                
                // 3. Decrement count (pop)
                count--;
                
                // Don't increment i - check the same position again (it now has a new power-up)
            }
            else
            {
                // Power-up is still active, move to next
                i++;
            }
        }
        else
        {
            // Null pointer - remove it using swap and pop
            powerUps[i] = powerUps[count - 1];
            powerUps[count - 1] = nullptr;
            count--;
        }
    }
}

// Draw all active power-ups
void PowerUpManager::draw(sf::RenderWindow& window) const
{
    // Loop through all power-ups and draw them
    for (int i = 0; i < count; i++)
    {
        if (powerUps[i] != nullptr)
        {
            powerUps[i]->draw(window);
        }
    }
}

// Cleanup function - removes all power-ups
void PowerUpManager::cleanup()
{
    // Delete all power-ups
    for (int i = 0; i < count; i++)
    {
        if (powerUps[i] != nullptr)
        {
            delete powerUps[i];
            powerUps[i] = nullptr;
        }
    }
    
    // Reset count
    count = 0;
}

// Getter function - returns current power-up count
int PowerUpManager::getCount() const
{
    return count;
}

// Getter function - returns pointer to power-ups array (for collision detection)
PowerUp** PowerUpManager::getPowerUps() const
{
    return powerUps;
}

// Reset function - clears all power-ups (for game restart)
void PowerUpManager::reset()
{
    // Delete all power-ups
    cleanup();
    // Count is already reset to 0 by cleanup()
}

// ============================================================================
// SPACE GEM IMPLEMENTATION
// ============================================================================

// Constructor implementation - spawns gem at specified position with value
SpaceGem::SpaceGem(float spawnX, float spawnY, int gemValue) : value(gemValue), fallSpeed(100.0f), isActive(true)
{
    // Set initial position
    positionX = spawnX;
    positionY = spawnY;
    
    // Load gem texture
    if (!gameTexture.loadFromFile("assets/gem.png"))
    {
        cerr << "ERROR: Failed to load gem texture from assets/gem.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
        isActive = false;  // Deactivate if texture fails to load
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);
        gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    }
}

// Constructor for operator+ (creates gem with combined value)
SpaceGem::SpaceGem(int gemValue) : value(gemValue), fallSpeed(0.0f), isActive(false)
{
    // This constructor is used internally by operator+
    // The gem is not active (won't be drawn or updated)
    // Load texture for consistency
    if (!gameTexture.loadFromFile("assets/gem.png"))
    {
        cerr << "ERROR: Failed to load gem texture from assets/gem.png" << endl;
        cerr << "Make sure the file exists in the assets folder!" << endl;
    }
    else
    {
        // Initialize sprite with the loaded texture
        gameSprite = sf::Sprite(gameTexture);
    }
    positionX = 0.0f;
    positionY = 0.0f;
}

// Destructor implementation
SpaceGem::~SpaceGem()
{
    // Base class destructor handles sprite and texture cleanup
}

// Update function - called every frame
void SpaceGem::update(float deltaTime)
{
    // Only update if gem is active
    if (!isActive)
    {
        return;
    }
    
    // Move gem downward
    positionY += fallSpeed * deltaTime;
    gameSprite.setPosition(sf::Vector2f(positionX, positionY));
    
    // Deactivate if gem falls off screen
    if (positionY > 720.0f)
    {
        isActive = false;
    }
}

// Draw function - renders the gem to the screen
void SpaceGem::draw(sf::RenderWindow& window) const
{
    // Only draw if gem is active
    if (isActive)
    {
        window.draw(gameSprite);
    }
}

// Getter function - returns whether gem is active
bool SpaceGem::getIsActive() const
{
    return isActive;
}

// Getter function - returns gem value
int SpaceGem::getValue() const
{
    return value;
}

// Deactivate gem (when collected or off-screen)
void SpaceGem::deactivate()
{
    isActive = false;
}

// Operator overloading - add two gems together
// Demonstrates: Operator Overloading
// Returns a new SpaceGem with combined value
SpaceGem SpaceGem::operator+(const SpaceGem& other) const
{
    // Create a new gem with the sum of both values
    return SpaceGem(this->value + other.value);
}

// ============================================================================
// GEM MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Allocates dynamic array of SpaceGem pointers
GemManager::GemManager(int maxGems) : capacity(maxGems), count(0)
{
    // Allocate dynamic array of pointers
    // Demonstrates: Dynamic Memory Management with new[]
    gems = new SpaceGem*[capacity];
    
    // Initialize all pointers to nullptr
    for (int i = 0; i < capacity; i++)
    {
        gems[i] = nullptr;
    }
    
    // Seed random number generator for gem spawn positions
    srand(static_cast<unsigned int>(time(nullptr)));
}

// Destructor implementation
// Cleans up all gems and the array itself
GemManager::~GemManager()
{
    cleanup();
    
    // Delete the array of pointers
    // Demonstrates: Dynamic Memory Management with delete[]
    delete[] gems;
    gems = nullptr;
}

// Copy constructor implementation
// Creates a deep copy of another GemManager
// Demonstrates: Deep Copy Constructor
GemManager::GemManager(const GemManager& other) : capacity(other.capacity), count(other.count)
{
    // Allocate new array of pointers
    gems = new SpaceGem*[capacity];
    
    // Initialize all pointers to nullptr first
    for (int i = 0; i < capacity; i++)
    {
        gems[i] = nullptr;
    }
    
    // Deep copy each gem (create new SpaceGem objects)
    // Only copy up to count to avoid buffer overrun
    int copyCount = (count < capacity) ? count : capacity;
    for (int i = 0; i < copyCount; i++)
    {
        if (other.gems != nullptr && other.gems[i] != nullptr)
        {
            // Create a new SpaceGem with the same properties
            // We need to manually copy the SpaceGem data since we don't have a copy constructor for SpaceGem
            // For now, we'll create a new gem with the same value and position
            gems[i] = new SpaceGem(other.gems[i]->getValue());
            gems[i]->setPosition(other.gems[i]->getPositionX(), other.gems[i]->getPositionY());
            
            // Copy active state if SpaceGem has a way to set it
            // Since SpaceGem doesn't expose setActive, we'll just create active gems
        }
    }
}

// Spawn a new gem at specified position with random value
void GemManager::spawnGem(float x, float y)
{
    // Check if we have space for a new gem
    if (count >= capacity)
    {
        cerr << "WARNING: Gem capacity reached! Cannot spawn more gems." << endl;
        return;
    }
    
    // Random gem value between 50 and 150
    int randomValue = 50 + (rand() % 101);  // 50 to 150
    
    // Create a new SpaceGem on the heap
    // Demonstrates: Dynamic Memory Management with new
    gems[count] = new SpaceGem(x, y, randomValue);
    
    // Increment count
    count++;
}

// Update all active gems
// Uses "Swap and Pop" logic to efficiently remove inactive gems
void GemManager::update(float deltaTime)
{
    // Update all active gems
    for (int i = 0; i < count; i++)
    {
        if (gems[i] != nullptr)
        {
            gems[i]->update(deltaTime);
        }
    }
    
    // Remove inactive gems using "Swap and Pop" algorithm
    // This is more efficient than shifting all elements
    for (int i = count - 1; i >= 0; i--)
    {
        if (gems[i] != nullptr && !gems[i]->getIsActive())
        {
            // Delete the inactive gem
            delete gems[i];
            gems[i] = nullptr;
            
            // Swap with last element
            gems[i] = gems[count - 1];
            gems[count - 1] = nullptr;
            
            // Decrement count (pop)
            count--;
        }
    }
}

// Draw all active gems
void GemManager::draw(sf::RenderWindow& window) const
{
    for (int i = 0; i < count; i++)
    {
        if (gems[i] != nullptr)
        {
            gems[i]->draw(window);
        }
    }
}

// Cleanup function - removes all gems
void GemManager::cleanup()
{
    // Delete all gems
    for (int i = 0; i < count; i++)
    {
        if (gems[i] != nullptr)
        {
            delete gems[i];
            gems[i] = nullptr;
        }
    }
    
    // Reset count
    count = 0;
}

// Getter function - returns current gem count
int GemManager::getCount() const
{
    return count;
}

// Getter function - returns pointer to gems array (for collision detection)
SpaceGem** GemManager::getGems() const
{
    return gems;
}

// Reset function - clears all gems (for game restart)
void GemManager::reset()
{
    // Delete all gems
    cleanup();
    // Count is already reset to 0 by cleanup()
}

// ============================================================================
// SCORE MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Demonstrates: Exception Handling with try-catch
ScoreManager::ScoreManager() : FILE_NAME("assets/scores.txt"), numScores(0)
{
    // Initialize all score entries
    for (int i = 0; i < 51; i++)
    {
        topScores[i].name = "";
        topScores[i].score = 0;
        topScores[i].time = 0.0f;
    }
    
    // Load scores from file with exception handling
    // Demonstrates: Exception Handling - Catching and Handling Exceptions
    try
    {
        loadScores();
    }
    catch (const FileException& e)
    {
        // If loading fails, start with empty scores
        // Print error message but don't crash the game
        cerr << "WARNING: " << e.what() << endl;
        cerr << "Starting with empty score list." << endl;
        numScores = 0;
    }
    catch (const std::exception& e)
    {
        // Catch any other standard exceptions
        cerr << "WARNING: Unexpected error loading scores: " << e.what() << endl;
        cerr << "Starting with empty score list." << endl;
        numScores = 0;
    }
}

// Destructor implementation
// Demonstrates: Exception Handling with try-catch
ScoreManager::~ScoreManager()
{
    // Save scores to file when ScoreManager is destroyed
    // Demonstrates: Exception Handling - Catching and Handling Exceptions
    try
    {
        saveScores();
    }
    catch (const FileException& e)
    {
        // If save fails, print error but don't crash (destructor should not throw)
        cerr << "ERROR: Failed to save scores: " << e.what() << endl;
    }
    catch (const std::exception& e)
    {
        // Catch any other standard exceptions
        cerr << "ERROR: Unexpected error saving scores: " << e.what() << endl;
    }
}

// Load scores from file
// Demonstrates: Exception Handling with try-catch
void ScoreManager::loadScores()
{
    // Open file for reading
    ifstream file(FILE_NAME);
    
    // Check if file opened successfully
    if (!file.is_open())
    {
        // Throw FileException if file cannot be opened
        // Demonstrates: Exception Handling - Throwing Custom Exception
        throw FileException("Failed to open scores file for reading: " + FILE_NAME);
    }
    
    // Reset score count
    numScores = 0;
    
    // Read scores line by line
    string line;
    while (getline(file, line) && numScores < 50)
    {
        // Parse line: "Name Score Time" (original format)
        istringstream iss(line);
        string name;
        int score;
        float time;
        
        // Read name, score, and time from line
        if (iss >> name >> score >> time)
        {
            topScores[numScores].name = name;
            topScores[numScores].score = score;
            topScores[numScores].time = time;
            
            // Demonstrate friend function by printing to console (optional debug output)
            // cerr << "Loaded score: " << topScores[numScores] << endl;
            
            numScores++;
        }
    }
    
    // Close file
    file.close();
    
    // Check if file read operation failed
    if (file.bad())
    {
        throw FileException("Error reading from scores file: " + FILE_NAME);
    }
}

// Friend function implementation for ScoreEntry
// Demonstrates: Friend Functions
std::ostream& operator<<(std::ostream& os, const ScoreEntry& entry)
{
    os << entry.name << " : " << entry.score;
    return os;
}

// Save scores to file
// Demonstrates: Exception Handling with try-catch
void ScoreManager::saveScores()
{
    // Open file for writing (truncate existing content)
    ofstream file(FILE_NAME);
    
    // Check if file opened successfully
    if (!file.is_open())
    {
        // Throw FileException if file cannot be opened
        // Demonstrates: Exception Handling - Throwing Custom Exception
        throw FileException("Failed to open scores file for writing: " + FILE_NAME);
    }
    
    // Write all scores to file
    // Use original format for compatibility (name score time)
    // Friend function is demonstrated in loadScores when printing to console
    for (int i = 0; i < numScores; i++)
    {
        file << topScores[i].name << " " << topScores[i].score << " " << topScores[i].time << endl;
        
        // Check if write operation failed
        if (file.bad())
        {
            file.close();
            throw FileException("Error writing to scores file: " + FILE_NAME);
        }
    }
    
    // Close file
    file.close();
    
    // Check if file write operation failed
    if (file.bad())
    {
        throw FileException("Error closing scores file after writing: " + FILE_NAME);
    }
}

// Add a new score entry
void ScoreManager::addScore(const string& name, int score, float time)
{
    // Check if we have space (should always have space since we use size 51)
    if (numScores >= 51)
    {
        cerr << "WARNING: Score array is full!" << endl;
        return;
    }
    
    // Add new score to end of array
    topScores[numScores].name = name;
    topScores[numScores].score = score;
    topScores[numScores].time = time;
    numScores++;
    
    // Sort scores in descending order
    sortScores();
    
    // If we have more than 50 scores, keep only top 50
    if (numScores > 50)
    {
        numScores = 50;
    }
}

// Private method to sort scores in descending order using Bubble Sort
void ScoreManager::sortScores()
{
    // BUBBLE SORT ALGORITHM - Sort by score in descending order (highest first)
    // Demonstrates: Manual Sorting Algorithm (No std::sort)
    
    // Outer loop: number of passes
    for (int i = 0; i < numScores - 1; i++)
    {
        // Inner loop: compare adjacent elements
        for (int j = 0; j < numScores - 1 - i; j++)
        {
            // If current score is less than next score, swap them
            // This moves smaller scores to the right
            if (topScores[j].score < topScores[j + 1].score)
            {
                // Swap the two score entries
                ScoreEntry temp = topScores[j];
                topScores[j] = topScores[j + 1];
                topScores[j + 1] = temp;
            }
        }
    }
}

// Handle input function - processes arrow key presses
void Spaceship::handleInput(float deltaTime)
{
    // Frame-rate independent movement
    if (deltaTime <= 0.0f)
    {
        deltaTime = 1.0f / 60.0f;
    }
    float moveDistance = movementSpeed * deltaTime;

    // Calculate sprite dimensions (accounting for scale)
    // Since origin is centered, position represents the center of the sprite
    float spriteWidth = gameSprite.getLocalBounds().size.x * 0.5f;
    float spriteHeight = gameSprite.getLocalBounds().size.y * 0.5f;
    float halfWidth = spriteWidth / 2.0f;
    float halfHeight = spriteHeight / 2.0f;

    // ========================================================================
    // BANKING EFFECT: Determine target tilt based on input
    // ========================================================================
    // Use our own currentTilt variable (not getRotation()) to avoid SFML angle wrapping issues
    float targetTilt = 0.0f;  // Default: upright (0 degrees)

    // Left movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        positionX -= moveDistance;
        // Boundary check: left edge (positionX is center, so check center - halfWidth)
        if (positionX - halfWidth < 0.0f)
        {
            positionX = halfWidth;
        }
        // BANKING EFFECT: Rotate towards -45 degrees (counter-clockwise)
        targetTilt = -45.0f;
    }

    // Right movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        positionX += moveDistance;
        // Boundary check: right edge (positionX is center, so check center + halfWidth)
        if (positionX + halfWidth > screenWidth)
        {
            positionX = screenWidth - halfWidth;
        }
        // BANKING EFFECT: Rotate towards +45 degrees (clockwise)
        targetTilt = 45.0f;
    }

    // Up movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        positionY -= moveDistance;
        // Boundary check: top edge (positionY is center, so check center - halfHeight)
        if (positionY - halfHeight < 0.0f)
        {
            positionY = halfHeight;
        }
    }

    // Down movement
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        positionY += moveDistance;
        // Boundary check: bottom edge (positionY is center, so check center + halfHeight)
        if (positionY + halfHeight > screenHeight)
        {
            positionY = screenHeight - halfHeight;
        }
    }

    // ========================================================================
    // BANKING EFFECT: Smooth rotation transition using currentTilt
    // ========================================================================
    // Calculate rotation change per frame (frame-rate independent)
    float rotationChange = rotationSpeed * deltaTime;

    // Smoothly rotate towards target angle
    // Use our own currentTilt variable - this avoids SFML angle wrapping issues
    // -45 stays -45, never wraps to 315, so comparisons work correctly
    if (currentTilt < targetTilt)
    {
        // Rotate clockwise (increase angle towards target)
        currentTilt += rotationChange;
        // Don't overshoot the target
        if (currentTilt > targetTilt)
        {
            currentTilt = targetTilt;
        }
    }
    else if (currentTilt > targetTilt)
    {
        // Rotate counter-clockwise (decrease angle towards target)
        currentTilt -= rotationChange;
        // Don't overshoot the target
        if (currentTilt < targetTilt)
        {
            currentTilt = targetTilt;
        }
    }

    // Optional polish: Snap to target if difference is very small (prevents jittering)
    float tiltDifference = (currentTilt > targetTilt) ? (currentTilt - targetTilt) : (targetTilt - currentTilt);
    if (tiltDifference < 1.0f)
    {
        currentTilt = targetTilt;
    }

    // Final safety clamp: ensure rotation stays within -45 to +45 degrees
    if (currentTilt > 45.0f)
    {
        currentTilt = 45.0f;
    }
    else if (currentTilt < -45.0f)
    {
        currentTilt = -45.0f;
    }

    // Apply the rotation to the sprite
    // SFML 3 requires sf::Angle, convert from degrees
    // We only use getRotation() for the final assignment, not for calculations
    gameSprite.setRotation(sf::degrees(currentTilt));
}

// ============================================================================
// SOUND MANAGER IMPLEMENTATION
// ============================================================================

// Constructor implementation
// Loads all audio files with error checking
// Note: SFML 3.x requires sf::Sound to be initialized with a buffer in constructor
SoundManager::SoundManager() : laserSound(laserBuffer), lifeLoseSound(lifeLoseBuffer),
                               playerDieSound(playerDieBuffer), collectSound(collectBuffer),
                               enemyDieSound(enemyDieBuffer),
                               menuMusicLoaded(false), level1MusicLoaded(false),
                               level2MusicLoaded(false), level3MusicLoaded(false)
{
    // Load music files
    if (!menuMusic.openFromFile("assets/menu.song.ogg"))
    {
        cerr << "ERROR: Could not load menu music from assets/menu.song.ogg" << endl;
        menuMusicLoaded = false;
    }
    else
    {
        menuMusic.setLooping(true);
        menuMusic.setVolume(50.0f);
        menuMusicLoaded = true;
    }
    
    if (!level1Music.openFromFile("assets/lvl1.sound.ogg"))
    {
        cerr << "ERROR: Could not load level 1 music from assets/lvl1.sound.ogg" << endl;
        level1MusicLoaded = false;
    }
    else
    {
        level1Music.setLooping(true);
        level1Music.setVolume(50.0f);
        level1MusicLoaded = true;
    }
    
    if (!level2Music.openFromFile("assets/lvl2.sound.ogg"))
    {
        cerr << "ERROR: Could not load level 2 music from assets/lvl2.sound.ogg" << endl;
        level2MusicLoaded = false;
    }
    else
    {
        level2Music.setLooping(true);
        level2Music.setVolume(50.0f);
        level2MusicLoaded = true;
    }
    
    if (!level3Music.openFromFile("assets/lvl3.sound.ogg"))
    {
        cerr << "ERROR: Could not load level 3 music from assets/lvl3.sound.ogg" << endl;
        level3MusicLoaded = false;
    }
    else
    {
        level3Music.setLooping(true);
        level3Music.setVolume(50.0f);
        level3MusicLoaded = true;
    }
    
    // Load sound effect buffers
    if (!laserBuffer.loadFromFile("assets/player_laser.ogg"))
    {
        cerr << "ERROR: Could not load player_laser.ogg" << endl;
    }
    
    if (!lifeLoseBuffer.loadFromFile("assets/life_lose.ogg"))
    {
        cerr << "ERROR: Could not load life_lose.ogg" << endl;
    }
    
    if (!playerDieBuffer.loadFromFile("assets/player_dies.wav"))
    {
        cerr << "ERROR: Could not load player_dies.wav" << endl;
    }
    
    if (!collectBuffer.loadFromFile("assets/item_collected.wav"))
    {
        cerr << "ERROR: Could not load item_collected.wav" << endl;
    }
    
    if (!enemyDieBuffer.loadFromFile("assets/enemy_dead.wav"))
    {
        cerr << "ERROR: Could not load enemy_dead.wav" << endl;
    }
}

// Destructor implementation
SoundManager::~SoundManager()
{
    stopAllMusic();
}

// Play shoot sound effect (player_laser.ogg) with random pitch for variety
void SoundManager::playShoot()
{
    // Set random pitch between 0.9 and 1.1 for variety
    float pitch = 0.9f + (static_cast<float>(rand() % 21) / 100.0f); // 0.9 to 1.1
    laserSound.setPitch(pitch);
    laserSound.play();
}

// Play life lost sound effect (life_lose.ogg)
void SoundManager::playLifeLost()
{
    lifeLoseSound.play();
}

// Play player death sound effect (player_dies.wav)
void SoundManager::playPlayerDeath()
{
    playerDieSound.play();
}

// Play collect sound effect (item_collected.wav)
void SoundManager::playCollect()
{
    collectSound.play();
}

// Play enemy death sound effect (enemy_dead.wav) with random pitch for variety
void SoundManager::playEnemyDeath()
{
    // Set random pitch between 0.8 and 1.2 for variety
    float pitch = 0.8f + (static_cast<float>(rand() % 41) / 100.0f); // 0.8 to 1.2
    enemyDieSound.setPitch(pitch);
    enemyDieSound.play();
}

// Stop all music tracks
void SoundManager::stopAllMusic()
{
    // Only stop music that loaded successfully
    if (menuMusicLoaded)
    {
        menuMusic.stop();
    }
    if (level1MusicLoaded)
    {
        level1Music.stop();
    }
    if (level2MusicLoaded)
    {
        level2Music.stop();
    }
    if (level3MusicLoaded)
    {
        level3Music.stop();
    }
}

// Update music based on game state and level
// Handles transitions between different music tracks
void SoundManager::updateMusic(int gameState, int currentLevel)
{
    // Determine which track should be playing
    sf::Music* targetMusic = nullptr;
    bool targetMusicLoaded = false;
    
    // State-based music selection
    if (gameState == 0)  // STATE_MENU
    {
        targetMusic = &menuMusic;
        targetMusicLoaded = menuMusicLoaded;
    }
    else if (gameState == 1)  // STATE_PLAYING
    {
        // Level-based music selection during gameplay
        if (currentLevel == 1)
        {
            targetMusic = &level1Music;
            targetMusicLoaded = level1MusicLoaded;
        }
        else if (currentLevel == 2)
        {
            targetMusic = &level2Music;
            targetMusicLoaded = level2MusicLoaded;
        }
        else if (currentLevel == 3)
        {
            targetMusic = &level3Music;
            targetMusicLoaded = level3MusicLoaded;
        }
        else
        {
            // Default to level 1 music if level is unexpected
            targetMusic = &level1Music;
            targetMusicLoaded = level1MusicLoaded;
        }
    }
    else if (gameState == 2)  // STATE_GAME_OVER
    {
        targetMusic = &menuMusic;
        targetMusicLoaded = menuMusicLoaded;
    }
    else if (gameState == 3)  // STATE_ENTER_NAME
    {
        targetMusic = &menuMusic;
        targetMusicLoaded = menuMusicLoaded;
    }
    else if (gameState == 4)  // STATE_HIGH_SCORES
    {
        targetMusic = &menuMusic;
        targetMusicLoaded = menuMusicLoaded;
    }
    else if (gameState == 5)  // STATE_PAUSE
    {
        // When paused, switch to menu music
        targetMusic = &menuMusic;
        targetMusicLoaded = menuMusicLoaded;
    }
    
    // Check if target music is already playing
    // Only access music if it loaded successfully
    if (targetMusic != nullptr && targetMusicLoaded)
    {
        // SFML 3.x: getStatus() returns sf::Sound::Status enum
        sf::Sound::Status currentStatus = targetMusic->getStatus();
        if (currentStatus != sf::Sound::Status::Playing)
        {
            // Stop all music and start the target track
            stopAllMusic();
            targetMusic->play();
        }
    }
    else if (targetMusic != nullptr && !targetMusicLoaded && gameState == 1)
    {
        // If level music failed to load during gameplay, fall back to menu music
        // This ensures some music plays even if level music files are missing
        if (menuMusicLoaded)
        {
            if (menuMusic.getStatus() != sf::Sound::Status::Playing)
            {
                stopAllMusic();
                menuMusic.play();
            }
        }
    }
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================

// Suppress stack usage warning - large arrays are necessary for game state
// This is a common warning in game development and doesn't affect functionality
#pragma warning(push)
#pragma warning(disable: 6262)  // Function uses large amount of stack space

int main()
{
    // ========================================================================
    // GAME STATE CONSTANTS
    // ========================================================================
    const int STATE_MENU = 0;
    const int STATE_PLAYING = 1;
    const int STATE_GAME_OVER = 2;
    const int STATE_ENTER_NAME = 3;   // New state for entering player name
    const int STATE_HIGH_SCORES = 4;  // New state for displaying high scores
    const int STATE_PAUSE = 5;        // New state for pause menu
    
    // ========================================================================
    // GAME STATE AND SCORE VARIABLES
    // ========================================================================
    int gameState = STATE_MENU;  // Start at menu
    int score = 0;                // Player's current score
    float gameTime = 0.0f;        // Game time in seconds
    string playerName = "";        // Player name for high scores
    
    // ========================================================================
    // GEM SYSTEM VARIABLES
    // ========================================================================
    SpaceGem playerWallet(0);     // Player's wallet to store total gem value (using operator+)
    int gemsCollected = 0;         // Counter for collected gems
    
    // ========================================================================
    // SCORE MANAGER - Handles high score file I/O
    // ========================================================================
    ScoreManager* scoreMgr = new ScoreManager();
    // If file loading failed, ScoreManager constructor already handles it
    // by starting with empty scores (numScores = 0)
    
    // ========================================================================
    // SOUND MANAGER - Handles music and sound effects
    // ========================================================================
    SoundManager* soundMgr = new SoundManager();
    
    // Start menu music immediately since we start in menu state
    soundMgr->updateMusic(STATE_MENU, 1);
    
    // Create the main game window (1280x720)
    sf::RenderWindow gameWindow(sf::VideoMode({ 1280, 720 }), "Galaxy Wars - Phase 1");

    // BUG FIX #3: Set framerate limit to prevent jerky/uncontrollable movement
    // This ensures smooth, consistent frame timing for frame-rate independent movement
    gameWindow.setFramerateLimit(60);

    // ========================================================================
    // LOAD FONTS FOR UI (Score and Game Over text)
    // ========================================================================
    sf::Font gameFont;  // Main font for titles
    if (!gameFont.openFromFile("assets/font.ttf"))
    {
        cerr << "ERROR: Could not load font from assets/font.ttf" << endl;
        cerr << "UI text will not display correctly!" << endl;
    }
    
    sf::Font gameSubtitleFont;  // Subtitle font for secondary text
    if (!gameSubtitleFont.openFromFile("assets/font2.ttf"))
    {
        cerr << "ERROR: Could not load font from assets/font2.ttf" << endl;
        cerr << "Subtitle text will not display correctly!" << endl;
        // Fallback to main font if subtitle font fails
        gameSubtitleFont = gameFont;
    }
    
    // ========================================================================
    // SETUP UI TEXT OBJECTS
    // ========================================================================
    // Score text - displayed in top left corner during gameplay
    sf::Text scoreText(gameFont);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(sf::Vector2f(20.0f, 20.0f));
    scoreText.setString("Score: 0");
    
    // Gem text - displayed below score during gameplay
    sf::Text gemText(gameFont);
    gemText.setCharacterSize(30);
    gemText.setFillColor(sf::Color::White);
    gemText.setPosition(sf::Vector2f(20.0f, 60.0f));
    gemText.setString("Gems: 0");
    
    // Achievement text - hidden victory message
    sf::Text achievementText(gameFont);
    achievementText.setCharacterSize(60);
    achievementText.setFillColor(sf::Color::Yellow);
    achievementText.setString("YOU ARE RICH!\nCONQUEROR OF GALAXY WARS");
    // Center the text on screen (using proper origin-based centering)
    sf::FloatRect textRect = achievementText.getLocalBounds();
    achievementText.setOrigin(sf::Vector2f(textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f));
    achievementText.setPosition(sf::Vector2f(1280.0f / 2.0f, 720.0f / 2.0f));
    float achievementTimer = 0.0f;  // Timer to control achievement display duration
    
    // Game Over title - "GAME OVER" (Large, Red/Yellow, uses main font)
    sf::Text gameOverTitle(gameFont);
    gameOverTitle.setCharacterSize(80);
    gameOverTitle.setFillColor(sf::Color::Yellow);  // Yellow as specified
    gameOverTitle.setString("GAME OVER");
    
    // Game Over subtitle - "Final Score: X" (uses subtitle font)
    sf::Text gameOverScore(gameSubtitleFont);
    gameOverScore.setCharacterSize(40);
    gameOverScore.setFillColor(sf::Color::Cyan);
    gameOverScore.setString("Final Score: 0");
    
    // Game Over restart instruction - "Press R to Restart" (uses subtitle font)
    sf::Text gameOverRestart(gameSubtitleFont);
    gameOverRestart.setCharacterSize(30);
    gameOverRestart.setFillColor(sf::Color::Cyan);
    gameOverRestart.setString("Press R to Restart");
    
    // Game Over quit instruction - "Press Q to Quit" (uses subtitle font)
    sf::Text gameOverQuit(gameSubtitleFont);
    gameOverQuit.setCharacterSize(30);
    gameOverQuit.setFillColor(sf::Color::Cyan);
    gameOverQuit.setString("Press Q to Quit");
    
    // Name input text - "Enter Name:" (uses subtitle font)
    sf::Text nameInputPrompt(gameSubtitleFont);
    nameInputPrompt.setCharacterSize(40);
    nameInputPrompt.setFillColor(sf::Color::Cyan);
    nameInputPrompt.setString("Enter Name:");
    nameInputPrompt.setPosition(sf::Vector2f(400.0f, 300.0f));
    
    // Player name text - displays the entered name (uses subtitle font)
    sf::Text playerNameText(gameSubtitleFont);
    playerNameText.setCharacterSize(40);
    playerNameText.setFillColor(sf::Color::Yellow);
    playerNameText.setString("");
    playerNameText.setPosition(sf::Vector2f(400.0f, 350.0f));
    
    // Victory/Game Over title for name entry screen
    sf::Text victoryTitle(gameFont);
    victoryTitle.setCharacterSize(80);
    victoryTitle.setFillColor(sf::Color::Green);
    victoryTitle.setString("MISSION\nACCOMPLISHED!");
    
    // Victory subtitle
    sf::Text victorySubtitle(gameSubtitleFont);
    victorySubtitle.setCharacterSize(35);
    victorySubtitle.setFillColor(sf::Color::White);
    victorySubtitle.setString("Galaxy Saved. Final Score: 0");
    
    // Game Over title for name entry screen
    sf::Text gameOverTitleNameEntry(gameFont);
    gameOverTitleNameEntry.setCharacterSize(80);
    gameOverTitleNameEntry.setFillColor(sf::Color::Red);
    gameOverTitleNameEntry.setString("GAME OVER");
    
    // Game Over subtitle for name entry screen
    sf::Text gameOverSubtitleNameEntry(gameSubtitleFont);
    gameOverSubtitleNameEntry.setCharacterSize(35);
    gameOverSubtitleNameEntry.setFillColor(sf::Color::White);
    gameOverSubtitleNameEntry.setString("Final Score: 0");
    
    // High scores title - "TOP SCORES" (uses main font)
    sf::Text highScoresTitle(gameFont);
    highScoresTitle.setCharacterSize(60);
    highScoresTitle.setFillColor(sf::Color::Yellow);
    highScoresTitle.setString("TOP SCORES");
    
    // High scores list text objects (for displaying up to 20 scores)
    // Initialize each text object with font (SFML 3.x requires font in constructor)
    sf::Text highScoreTexts[20] = {
        sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont),
        sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont),
        sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont),
        sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont), sf::Text(gameSubtitleFont)
    };
    for (int i = 0; i < 20; i++)
    {
        highScoreTexts[i].setCharacterSize(25);
        highScoreTexts[i].setFillColor(sf::Color::Cyan);
        highScoreTexts[i].setString("");
        highScoreTexts[i].setPosition(sf::Vector2f(200.0f, 150.0f + i * 30.0f));
    }
    
    // Level 2 text overlay
    sf::Text level2Text(gameFont);
    level2Text.setCharacterSize(100);
    level2Text.setFillColor(sf::Color::Yellow);
    level2Text.setString("LEVEL 2");
    
    // Level 3 text overlay - split into two lines
    sf::Text level3Text(gameFont);
    level3Text.setCharacterSize(70);  // Smaller font size to fit on screen
    level3Text.setFillColor(sf::Color::Yellow);
    level3Text.setString("LEVEL 3\nFINAL LEVEL");
    
    // Level 3 subtitle text (for "FINAL LEVEL" on separate line)
    sf::Text level3SubtitleText(gameFont);
    level3SubtitleText.setCharacterSize(70);
    level3SubtitleText.setFillColor(sf::Color::Yellow);
    level3SubtitleText.setString("FINAL LEVEL");
    
    // ========================================================================
    // PAUSE MENU UI ELEMENTS
    // ========================================================================
    // Pause overlay - dimmed black rectangle covering the whole screen
    sf::RectangleShape pauseOverlay(sf::Vector2f(1280.0f, 720.0f));
    pauseOverlay.setFillColor(sf::Color(0, 0, 0, 150));  // Black with alpha 150/255
    
    // Pause title - "GAME PAUSED" (centered top, uses main font)
    sf::Text pauseTitle(gameFont);
    pauseTitle.setCharacterSize(80);
    pauseTitle.setFillColor(sf::Color::Yellow);
    pauseTitle.setString("GAME PAUSED");
    
    // Pause resume instruction - "Press R to Resume" (uses subtitle font)
    sf::Text pauseResume(gameSubtitleFont);
    pauseResume.setCharacterSize(35);
    pauseResume.setFillColor(sf::Color::Cyan);
    pauseResume.setString("Press R to Resume");
    
    // Pause restart instruction - "Press T to Restart Level" (uses subtitle font)
    sf::Text pauseRestart(gameSubtitleFont);
    pauseRestart.setCharacterSize(35);
    pauseRestart.setFillColor(sf::Color::Cyan);
    pauseRestart.setString("Press T to Restart Level");
    
    // Pause quit instruction - "Press Q to Quit to Menu" (uses subtitle font)
    sf::Text pauseQuit(gameSubtitleFont);
    pauseQuit.setCharacterSize(35);
    pauseQuit.setFillColor(sf::Color::Cyan);
    pauseQuit.setString("Press Q to Quit to Menu");
    
    // ========================================================================
    // MENU STATE UI ELEMENTS (for when returning to menu from high scores)
    // ========================================================================
    sf::Text menuTitle(gameFont);
    menuTitle.setCharacterSize(80);
    menuTitle.setFillColor(sf::Color::Yellow);
    menuTitle.setString("GALAXY WARS");
    
    sf::Text menuSubtitle(gameSubtitleFont);
    menuSubtitle.setCharacterSize(30);
    menuSubtitle.setFillColor(sf::Color::Cyan);
    menuSubtitle.setString("R OOP BASED GAME");
    
    sf::Text menuOption1(gameSubtitleFont);  // Start Game
    menuOption1.setCharacterSize(50);
    menuOption1.setFillColor(sf::Color::Yellow);
    menuOption1.setString("Start Game");
    
    sf::Text menuOption2(gameSubtitleFont);  // High Scores
    menuOption2.setCharacterSize(50);
    menuOption2.setFillColor(sf::Color::Cyan);
    menuOption2.setString("High Score");
    
    sf::Text menuOption3(gameSubtitleFont);  // Exit
    menuOption3.setCharacterSize(50);
    menuOption3.setFillColor(sf::Color::Cyan);
    menuOption3.setString("Exit Game");
    
    // Roll number text (bottom right, like starting menu)
    sf::Text menuRollNumber(gameSubtitleFont);
    menuRollNumber.setCharacterSize(20);
    menuRollNumber.setFillColor(sf::Color::Cyan);
    menuRollNumber.setString("Roll No: 241-06631241-3033");
    
    int menuSelectedOption = 0;  // 0 = Start Game, 1 = High Scores, 2 = Exit
    static bool menuUpPressed = false;
    static bool menuDownPressed = false;
    static bool menuEnterPressed = false;

    // Show the main menu first
    int userChoice = MenuSystem::runMenu(gameWindow);

    // Check what the user selected
    if (userChoice == MenuSystem::MENU_EXIT_GAME)
    {
        gameWindow.close();
        return 0;
    }
    
    // Handle High Scores menu selection
    if (userChoice == MenuSystem::MENU_HIGH_SCORES)
    {
        gameState = STATE_HIGH_SCORES;
    }

    // Create player spaceship using dynamic memory allocation
    // Demonstrates: Dynamic Memory Management with new/delete
    GameObject* heroShip = nullptr;
    Spaceship* playerShip = nullptr;  // Need Spaceship pointer to access getCenterX/Y
    
    // Store initial player position for reset
    float initialPlayerX = 640.0f;  // Center of screen (1280 / 2)
    float initialPlayerY = 620.0f;  // Bottom middle (720 - 100)

    if (userChoice == MenuSystem::MENU_START_GAME)
    {
        // Allocate memory on the heap using 'new'
        // Demonstrates: Dynamic Memory & Pointers
        playerShip = new Spaceship();
        heroShip = playerShip;  // Also store as GameObject* for polymorphism

        if (heroShip == nullptr)
        {
            cerr << "ERROR: Failed to create player spaceship!" << endl;
            gameWindow.close();
            return 1;
        }
        
        // Store initial position for reset
        initialPlayerX = playerShip->getCenterX();
        initialPlayerY = playerShip->getCenterY();
        
        // Set game state to playing
        gameState = STATE_PLAYING;
    }

    // Create bullet manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    BulletManager* bulletMgr = new BulletManager(100);  // Capacity of 100 bullets
    
    // Create enemy bullet manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    EnemyBulletManager* enemyBulletMgr = new EnemyBulletManager(100);  // Capacity of 100 enemy bullets
    
    // Create enemy manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    EnemyManager* enemyMgr = new EnemyManager(50);  // Capacity of 50 enemies
    
    // Create asteroid manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    AsteroidManager* asteroidMgr = new AsteroidManager(20);  // Capacity of 20 asteroids
    
    // Create power-up manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    PowerUpManager* powerUpMgr = new PowerUpManager(20);  // Capacity of 20 power-ups
    
    // Create gem manager using dynamic memory allocation
    // Demonstrates: Composition, Dynamic Memory Management
    GemManager* gemMgr = new GemManager(20);  // Capacity of 20 gems
    
    // ========================================================================
    // LEVEL 1: Spawn exactly 5 enemies, spaced horizontally
    // ========================================================================
    // Spawn 5 enemies at fixed Y position (150), spaced out horizontally
    // Formula: x = 100 + i * 200 (ensures they don't overlap)
    if (gameState == STATE_PLAYING)
    {
        const float ENEMY_Y_POSITION = 150.0f;  // All enemies at same Y height
        const int NUM_ENEMIES = 5;                // Exactly 5 enemies
        
        // Use for-loop to spawn exactly 5 enemies, spaced horizontally
        for (int i = 0; i < NUM_ENEMIES; i++)
        {
            // Calculate X position: 100 + i * 200
            // This spaces enemies evenly: 100, 300, 500, 700, 900
            float enemyX = 100.0f + static_cast<float>(i) * 200.0f;
            
            // Spawn enemy at calculated position
            enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION);
        }
    }
    
    // ========================================================================
    // TASK 2: PURPLE STARFIELD - Initialize game background stars
    // ========================================================================
    const int NUM_GAME_STARS = 100;
    Star gameStars[NUM_GAME_STARS];
    
    // Initialize stars with random positions and properties
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < NUM_GAME_STARS; i++)
    {
        gameStars[i].x = static_cast<float>(rand() % 1280);
        gameStars[i].y = static_cast<float>(rand() % 720);
        gameStars[i].brightness = static_cast<float>(rand() % 100) / 100.0f;  // 0.0 to 1.0
        gameStars[i].speed = 0.01f + (static_cast<float>(rand() % 50) / 1000.0f);  // 0.01 to 0.06
    }
    
    // Starfield animation timer
    float starfieldTimer = 0.0f;
    float starfieldPulseSpeed = 2.0f;  // Speed of brightness pulsing
    
    // ========================================================================
    // LEVEL SYSTEM VARIABLES
    // ========================================================================
    int currentLevel = 1;
    float enemySpeedMult = 1.0f;
    float asteroidSpeedMult = 1.0f;
    float asteroidSpawnTimer = 2.0f;
    
    // Level 2 text overlay timer
    float level2TextTimer = 0.0f;
    bool showLevel2Text = false;
    
    // Level 3 text overlay timer
    float level3TextTimer = 0.0f;
    bool showLevel3Text = false;
    
    // Victory condition flag
    bool isVictory = false;
    
    // Firing cooldown system
    sf::Clock fireCooldownClock;
    float fireCooldownTime = 0.2f;  // 0.2 seconds between shots
    bool spaceKeyPressed = false;   // Track spacebar state to prevent holding
    
    // Track R key state for restart (prevent holding)
    bool rKeyPressed = false;
    
    // Track P key state for pause toggle (prevent holding)
    bool pauseKeyPressed = false;
    
    // Track T key state for restart level (prevent holding)
    bool tKeyPressed = false;
    
    // Track Q key state for quit to menu (prevent holding)
    bool qKeyPressed = false;

    // Main game loop
    sf::Clock gameClock;

    while (gameWindow.isOpen())
    {
        // Update music based on game state and level
        soundMgr->updateMusic(gameState, currentLevel);
        
        // Calculate delta time for frame-rate independent movement
        float deltaTime = gameClock.restart().asSeconds();

        // Process window events
        // SFML 3's pollEvent returns optional - we use it without including <optional> header
        // SFML includes optional internally, so we can use the return value
        while (auto gameEvent = gameWindow.pollEvent())
        {
            if (gameEvent->is<sf::Event::Closed>())
            {
                gameWindow.close();
            }
            
            // Handle text input for name entry state
            if (gameState == STATE_ENTER_NAME && gameEvent->is<sf::Event::TextEntered>())
            {
                // Get the Unicode character
                unsigned int unicode = gameEvent->getIf<sf::Event::TextEntered>()->unicode;
                
                // Handle backspace
                if (unicode == 8)  // Backspace character
                {
                    if (playerName.length() > 0)
                    {
                        playerName.pop_back();
                    }
                }
                // Handle Enter key
                else if (unicode == 13 || unicode == 10)  // Enter or Return
                {
                    // Add score to score manager
                    if (scoreMgr != nullptr && playerName.length() > 0)
                    {
                        scoreMgr->addScore(playerName, score, gameTime);
                        // Save scores (no exception handling - errors handled internally)
                        scoreMgr->saveScores();
                    }
                    
                    // Transition to high scores screen
                    gameState = STATE_HIGH_SCORES;
                }
                // Handle regular characters (limit to 20 characters)
                else if (unicode >= 32 && unicode < 127 && playerName.length() < 20)
                {
                    playerName += static_cast<char>(unicode);
                }
            }
        }
        
        // ========================================================================
        // PAUSE TOGGLE LOGIC - Check P key to toggle pause
        // ========================================================================
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
        {
            if (!pauseKeyPressed)
            {
                // Toggle between PLAYING and PAUSE states
                if (gameState == STATE_PLAYING)
                {
                    gameState = STATE_PAUSE;
                }
                else if (gameState == STATE_PAUSE)
                {
                    gameState = STATE_PLAYING;
                }
                pauseKeyPressed = true;
            }
        }
        else
        {
            // Reset pause key state when key is released
            pauseKeyPressed = false;
        }
        
        // ========================================================================
        // GAME STATE: STATE_MENU - Handle menu input and navigation
        // ========================================================================
        if (gameState == STATE_MENU)
        {
            // Handle menu navigation with arrow keys
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            {
                if (!menuUpPressed)
                {
                    menuSelectedOption = (menuSelectedOption - 1 + 3) % 3;  // Wrap around
                    menuUpPressed = true;
                }
            }
            else
            {
                menuUpPressed = false;
            }
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            {
                if (!menuDownPressed)
                {
                    menuSelectedOption = (menuSelectedOption + 1) % 3;  // Wrap around
                    menuDownPressed = true;
                }
            }
            else
            {
                menuDownPressed = false;
            }
            
            // Handle Enter key to select menu option
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
            {
                if (!menuEnterPressed)
                {
                    if (menuSelectedOption == 0)  // Start Game
                    {
                        // Create player spaceship if not already created
                        if (playerShip == nullptr)
                        {
                            playerShip = new Spaceship();
                            heroShip = playerShip;
                            if (heroShip == nullptr)
                            {
                                cerr << "ERROR: Failed to create player spaceship!" << endl;
                                gameWindow.close();
                                return 1;
                            }
                            initialPlayerX = playerShip->getCenterX();
                            initialPlayerY = playerShip->getCenterY();
                        }
                        
                        // Reset game state
                        score = 0;
                        gameTime = 0.0f;
                        currentLevel = 1;
                        enemySpeedMult = 1.0f;
                        asteroidSpeedMult = 1.0f;
                        asteroidSpawnTimer = 2.0f;
                        playerWallet = SpaceGem(0);
                        gemsCollected = 0;
                        achievementTimer = 0.0f;
                        isVictory = false;
                        
                        // Reset player
                        if (playerShip != nullptr)
                        {
                            playerShip->resetPosition(initialPlayerX, initialPlayerY);
                            playerShip->resetLives();
                        }
                        
                        // Reset all managers
                        if (enemyMgr != nullptr) enemyMgr->reset();
                        if (bulletMgr != nullptr) bulletMgr->reset();
                        if (enemyBulletMgr != nullptr) enemyBulletMgr->reset();
                        if (asteroidMgr != nullptr) asteroidMgr->reset();
                        if (powerUpMgr != nullptr) powerUpMgr->reset();
                        if (gemMgr != nullptr) gemMgr->reset();
                        
                        // Spawn initial enemies for Level 1
                        const float ENEMY_Y_POSITION = 150.0f;
                        const int NUM_ENEMIES = 5;
                        for (int i = 0; i < NUM_ENEMIES; i++)
                        {
                            float enemyX = 100.0f + static_cast<float>(i) * 200.0f;
                            enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION);
                        }
                        
                        gameState = STATE_PLAYING;
                    }
                    else if (menuSelectedOption == 1)  // High Scores
                    {
                        gameState = STATE_HIGH_SCORES;
                    }
                    else if (menuSelectedOption == 2)  // Exit
                    {
                        gameWindow.close();
                    }
                    menuEnterPressed = true;
                }
            }
            else
            {
                menuEnterPressed = false;
            }
            
            // Update menu option colors based on selection
            if (menuSelectedOption == 0)
            {
                menuOption1.setFillColor(sf::Color::Yellow);
                menuOption2.setFillColor(sf::Color::Cyan);
                menuOption3.setFillColor(sf::Color::Cyan);
            }
            else if (menuSelectedOption == 1)
            {
                menuOption1.setFillColor(sf::Color::Cyan);
                menuOption2.setFillColor(sf::Color::Yellow);
                menuOption3.setFillColor(sf::Color::Cyan);
            }
            else
            {
                menuOption1.setFillColor(sf::Color::Cyan);
                menuOption2.setFillColor(sf::Color::Cyan);
                menuOption3.setFillColor(sf::Color::Yellow);
            }
            
            // Update starfield animation
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;
            }
        }
        
        // ========================================================================
        // GAME STATE: STATE_PLAYING - Update game logic
        // ========================================================================
        if (gameState == STATE_PLAYING)
        {
            // Update game time
            gameTime += deltaTime;
            // ========================================================================
            // FIRING SYSTEM: Spacebar input with cooldown and directional shooting
            // ========================================================================
            if (playerShip != nullptr)
            {
                // ========================================================================
                // TASK 2: UPDATED FIRING LOGIC - Bullet Speed Boost and Double Fire
                // ========================================================================
                // Determine bullet speed based on speed boost power-up
                float bulletSpeed = 400.0f;  // Standard bullet speed
                if (playerShip->getIsSpeedBoostActive())
                {
                    bulletSpeed = 800.0f;  // 2x speed when speed boost is active
                }
                
                // Check for spacebar press
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                {
                    // Only fire if cooldown has elapsed and key wasn't already pressed
                    if (!spaceKeyPressed && fireCooldownClock.getElapsedTime().asSeconds() >= fireCooldownTime)
                    {
                        // Get spaceship center position for bullet spawn
                        float bulletX = playerShip->getCenterX();
                        float bulletY = playerShip->getCenterY();

                        // Get spaceship's current rotation angle for directional shooting
                        // This makes bullets fire in the direction the ship is facing
                        float shipRotation = playerShip->getCurrentTilt();

                        // ========================================================================
                        // DOUBLE FIRE LOGIC: Spawn 2 bullets if double fire is active
                        // ========================================================================
                        if (playerShip->getIsDoubleFireActive())
                        {
                            // Spawn bullet 1 at x - 15 with calculated speed
                            bulletMgr->spawnBullet(bulletX - 15.0f, bulletY, shipRotation, bulletSpeed);
                            
                            // Spawn bullet 2 at x + 15 with calculated speed
                            bulletMgr->spawnBullet(bulletX + 15.0f, bulletY, shipRotation, bulletSpeed);
                        }
                        else
                        {
                            // Normal fire: Spawn single bullet at center with calculated speed
                            bulletMgr->spawnBullet(bulletX, bulletY, shipRotation, bulletSpeed);
                        }
                        
                        // Play shoot sound effect
                        soundMgr->playShoot();

                        // Reset cooldown timer
                        fireCooldownClock.restart();
                        spaceKeyPressed = true;
                    }
                }
                else
                {
                    // Reset spacebar state when key is released
                    spaceKeyPressed = false;
                }
            }
            
            // Update achievement timer
            if (achievementTimer > 0.0f)
            {
                achievementTimer -= deltaTime;
            }
            
            // Update game time
            gameTime += deltaTime;

            // Update game logic
            // Demonstrates: Polymorphism (dynamic binding through virtual functions)
            if (heroShip != nullptr)
            {
                heroShip->update(deltaTime);
            }

            // Update bullet manager (handles all bullets and cleanup)
            bulletMgr->update(deltaTime);
            
            // Update enemy bullet manager (handles all enemy bullets and cleanup)
            enemyBulletMgr->update(deltaTime);
            
            // Update enemy manager (handles all enemies, spawning, and cleanup)
            // Pass EnemyBulletManager so enemies can shoot
            enemyMgr->update(deltaTime, enemyBulletMgr);
            
            // ========================================================================
            // LEVEL 2 TRANSITION - Check if all enemies in Level 1 are destroyed
            // ========================================================================
            if (enemyMgr->getActiveCount() == 0 && currentLevel == 1)
            {
                // Transition to Level 2
                currentLevel = 2;
                enemySpeedMult = 1.5f;  // 50% faster
                asteroidSpeedMult = 1.4f;  // 40% faster
                asteroidSpawnTimer = 1.0f;  // Spawns twice as often
                
                // Update asteroid manager spawn interval and speed multipliers
                asteroidMgr->setSpawnInterval(asteroidSpawnTimer);
                asteroidMgr->setSpeedMultiplierForAll(asteroidSpeedMult);
                
                // Spawn Wave 2: 6 basic enemies + 2 advanced enemies (demonstrates multilevel inheritance)
                const float ENEMY_Y_POSITION = 150.0f;
                const int NUM_BASIC_ENEMIES_LEVEL2 = 6;
                const int NUM_ADVANCED_ENEMIES_LEVEL2 = 2;
                
                // Spawn 6 basic enemies
                for (int i = 0; i < NUM_BASIC_ENEMIES_LEVEL2; i++)
                {
                    // Spacing calculation: x = 100 + i * (1080 / 8)
                    float enemyX = 100.0f + static_cast<float>(i) * (1080.0f / 8.0f);
                    enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION, enemySpeedMult);
                }
                
                // Spawn 2 advanced enemies (demonstrates multilevel inheritance)
                // Demonstrates: Multilevel Inheritance - AdvancedEnemy : BasicEnemy : Enemy : GameObject
                for (int i = 0; i < NUM_ADVANCED_ENEMIES_LEVEL2; i++)
                {
                    // Position advanced enemies at the end
                    float enemyX = 100.0f + static_cast<float>(NUM_BASIC_ENEMIES_LEVEL2 + i) * (1080.0f / 8.0f);
                    enemyMgr->spawnAdvancedEnemy(ENEMY_Y_POSITION);
                    // Set position after spawning
                    if (enemyMgr->getCount() > 0)
                    {
                        Enemy** enemies = enemyMgr->getEnemies();
                        int lastIndex = enemyMgr->getCount() - 1;
                        if (enemies[lastIndex] != nullptr)
                        {
                            enemies[lastIndex]->setPosition(enemyX, ENEMY_Y_POSITION);
                        }
                    }
                }
                
                // Activate Level 2 text overlay for 2 seconds
                showLevel2Text = true;
                level2TextTimer = 2.0f;
            }
            
            // Update Level 2 text timer
            if (showLevel2Text)
            {
                level2TextTimer -= deltaTime;
                if (level2TextTimer <= 0.0f)
                {
                    showLevel2Text = false;
                }
            }
            
            // ========================================================================
            // LEVEL 3 TRANSITION - Check if all enemies in Level 2 are destroyed
            // ========================================================================
            if (enemyMgr->getActiveCount() == 0 && currentLevel == 2)
            {
                // Transition to Level 3
                currentLevel = 3;
                
                // Spawn Wave 3: 10 zigzag enemies + 1 boss
                const float ENEMY_Y_POSITION = 150.0f;
                const int NUM_ENEMIES_LEVEL3 = 10;
                
                // Spawn 10 zigzag enemies (with zigzag = true)
                for (int i = 0; i < NUM_ENEMIES_LEVEL3; i++)
                {
                    // Spacing calculation: x = 100 + i * (1080 / 10)
                    float enemyX = 100.0f + static_cast<float>(i) * (1080.0f / 10.0f);
                    // Spawn with zigzag = true
                    enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION, enemySpeedMult, true);
                }
                
                // Spawn boss enemy
                enemyMgr->spawnBoss();
                
                // Activate Level 3 text overlay for 2 seconds
                showLevel3Text = true;
                level3TextTimer = 2.0f;
            }
            
            // Update Level 3 text timer
            if (showLevel3Text)
            {
                level3TextTimer -= deltaTime;
                if (level3TextTimer <= 0.0f)
                {
                    showLevel3Text = false;
                }
            }
            
            // ========================================================================
            // VICTORY CONDITION - Check if all enemies in Level 3 are destroyed
            // ========================================================================
            if (currentLevel == 3 && enemyMgr->getActiveCount() == 0)
            {
                // Victory achieved!
                isVictory = true;
                gameState = STATE_ENTER_NAME;  // Go directly to name entry
                playerName = "";  // Reset player name for entry
            }
            
            // Update asteroid manager (handles all asteroids, spawning, and cleanup)
            asteroidMgr->update(deltaTime);
            
            // Update power-up manager (handles all power-ups, movement, and cleanup)
            powerUpMgr->update(deltaTime);
            
            // Update gem manager (handles all gems, movement, and cleanup)
            gemMgr->update(deltaTime);
            
            // ========================================================================
            // TASK 2: PURPLE STARFIELD - Update starfield animation
            // ========================================================================
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            
            // Update star brightness for twinkling effect
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                // Create a pulsing brightness effect using sine wave
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;  // Range: 0.3 to 1.0
            }
            
            // ========================================================================
            // TASK 3: COLLISION DETECTION SYSTEM
            // ========================================================================
            // Logic A: Bullet vs Enemy Collision
            // Nested loop: Check each bullet against each enemy
            Projectile** bullets = bulletMgr->getBullets();
            Enemy** enemies = enemyMgr->getEnemies();
            int bulletCount = bulletMgr->getCount();
            int enemyCount = enemyMgr->getCount();
            
            // Iterate through all bullets
            for (int i = 0; i < bulletCount; i++)
            {
                if (bullets[i] != nullptr && bullets[i]->getIsActive())
                {
                    // Get bullet's bounding rectangle
                    sf::FloatRect bulletBounds = bullets[i]->getBounds();
                    
                    // Check against all enemies
                    for (int j = 0; j < enemyCount; j++)
                    {
                        if (enemies[j] != nullptr && !enemies[j]->isDead())
                        {
                            // Get enemy's bounding rectangle
                            sf::FloatRect enemyBounds = enemies[j]->getBounds();
                            
                            // COLLISION CHECK: Manual rectangle intersection check for SFML 3.x
                            // In SFML 3.x, FloatRect uses position (Vector2f) and size (Vector2f) instead of left/top/width/height
                            // Two rectangles intersect if they overlap in both X and Y axes
                            float bulletLeft = bulletBounds.position.x;
                            float bulletRight = bulletBounds.position.x + bulletBounds.size.x;
                            float bulletTop = bulletBounds.position.y;
                            float bulletBottom = bulletBounds.position.y + bulletBounds.size.y;
                            
                            float enemyLeft = enemyBounds.position.x;
                            float enemyRight = enemyBounds.position.x + enemyBounds.size.x;
                            float enemyTop = enemyBounds.position.y;
                            float enemyBottom = enemyBounds.position.y + enemyBounds.size.y;
                            
                            bool rectanglesOverlap = 
                                (bulletLeft < enemyRight) &&
                                (bulletRight > enemyLeft) &&
                                (bulletTop < enemyBottom) &&
                                (bulletBottom > enemyTop);
                            
                            if (rectanglesOverlap)
                            {
                                // COLLISION DETECTED!
                                // Mark bullet as inactive (will be removed by BulletManager's update)
                                bullets[i]->deactivate();
                                
                                // SCORING: Add points when enemy is destroyed
                                // Get the score value from the enemy before damaging it
                                int pointsEarned = enemies[j]->getScoreValue();
                                
                                // Damage the enemy
                                enemies[j]->takeDamage(1);
                                
                                // If enemy is now dead, add to score
                                if (enemies[j]->isDead())
                                {
                                    score += pointsEarned;
                                    // Update score text
                                    scoreText.setString("Score: " + to_string(score));
                                    
                                    // Play enemy death sound effect
                                    soundMgr->playEnemyDeath();
                                    
                                    // ========================================================================
                                    // TASK 3: POWER-UP SPAWNING - 20% chance when enemy dies
                                    // ========================================================================
                                    // Spawn power-up at enemy position with 20% chance (rand() % 5 == 0)
                                    if (rand() % 5 == 0)
                                    {
                                        float enemyX = enemies[j]->getPositionX();
                                        float enemyY = enemies[j]->getPositionY();
                                        powerUpMgr->spawnPowerUp(enemyX, enemyY);
                                    }
                                    
                                    // ========================================================================
                                    // GEM SPAWNING - 30% chance when enemy dies
                                    // ========================================================================
                                    // Spawn gem at enemy position with 30% chance (rand() % 10 < 3)
                                    if (rand() % 10 < 3)
                                    {
                                        float enemyX = enemies[j]->getPositionX();
                                        float enemyY = enemies[j]->getPositionY();
                                        gemMgr->spawnGem(enemyX, enemyY);
                                    }
                                }
                                
                                // Break out of enemy loop (bullet can only hit one enemy)
                                break;
                            }
                        }
                    }
                }
            }
            
            // Logic B: Player Bullet vs Asteroid Collision
            Projectile** playerBullets = bulletMgr->getBullets();
            Asteroid** asteroids = asteroidMgr->getAsteroids();
            int asteroidCount = asteroidMgr->getCount();
            
            // Check player bullets against asteroids
            for (int i = 0; i < bulletCount; i++)
            {
                if (playerBullets[i] != nullptr && playerBullets[i]->getIsActive())
                {
                    sf::FloatRect bulletBounds = playerBullets[i]->getBounds();
                    
                    for (int j = 0; j < asteroidCount; j++)
                    {
                        if (asteroids[j] != nullptr && asteroids[j]->getIsActive())
                        {
                            sf::FloatRect asteroidBounds = asteroids[j]->getBounds();
                            
                            // Manual rectangle intersection check
                            float bulletLeft = bulletBounds.position.x;
                            float bulletRight = bulletBounds.position.x + bulletBounds.size.x;
                            float bulletTop = bulletBounds.position.y;
                            float bulletBottom = bulletBounds.position.y + bulletBounds.size.y;
                            
                            float asteroidLeft = asteroidBounds.position.x;
                            float asteroidRight = asteroidBounds.position.x + asteroidBounds.size.x;
                            float asteroidTop = asteroidBounds.position.y;
                            float asteroidBottom = asteroidBounds.position.y + asteroidBounds.size.y;
                            
                            bool rectanglesOverlap = 
                                (bulletLeft < asteroidRight) &&
                                (bulletRight > asteroidLeft) &&
                                (bulletTop < asteroidBottom) &&
                                (bulletBottom > asteroidTop);
                            
                            if (rectanglesOverlap)
                            {
                                // COLLISION DETECTED - Player bullet hits asteroid!
                                // Mark bullet as inactive (will be removed by BulletManager's update)
                                playerBullets[i]->deactivate();
                                
                                // Mark asteroid as inactive (will be removed by AsteroidManager's update)
                                asteroids[j]->deactivate();
                                
                                // SCORING: Add 20 points when asteroid is destroyed
                                score += 20;
                                
                                // Update score text
                                scoreText.setString("Score: " + to_string(score));
                                
                                // Play enemy death sound effect (asteroid destroyed)
                                soundMgr->playEnemyDeath();
                                
                                // Break out of asteroid loop (bullet can only hit one asteroid)
                                break;
                            }
                        }
                    }
                }
            }
            
            // Logic B: Player vs Enemy Collision (LIVES SYSTEM)
            if (playerShip != nullptr && heroShip != nullptr)
            {
                sf::FloatRect playerBounds = heroShip->getBounds();
                
                for (int j = 0; j < enemyCount; j++)
                {
                    if (enemies[j] != nullptr && !enemies[j]->isDead())
                    {
                        sf::FloatRect enemyBounds = enemies[j]->getBounds();
                        
                        // Manual rectangle intersection check
                        float playerLeft = playerBounds.position.x;
                        float playerRight = playerBounds.position.x + playerBounds.size.x;
                        float playerTop = playerBounds.position.y;
                        float playerBottom = playerBounds.position.y + playerBounds.size.y;
                        
                        float enemyLeft = enemyBounds.position.x;
                        float enemyRight = enemyBounds.position.x + enemyBounds.size.x;
                        float enemyTop = enemyBounds.position.y;
                        float enemyBottom = enemyBounds.position.y + enemyBounds.size.y;
                        
                        bool rectanglesOverlap = 
                            (playerLeft < enemyRight) &&
                            (playerRight > enemyLeft) &&
                            (playerTop < enemyBottom) &&
                            (playerBottom > enemyTop);
                        
                        if (rectanglesOverlap)
                        {
                            // COLLISION DETECTED - Player hit by enemy!
                            // Step 1: Lose a life
                            playerShip->loseLife();
                            
                            // Play life lost sound effect
                            soundMgr->playLifeLost();
                            
                            // Destroy the enemy
                            enemies[j]->takeDamage(999);  // Massive damage to kill enemy
                            
                            // Step 2: Check if player is dead
                            if (playerShip->isDead())
                            {
                                // Player has no lives left - GAME OVER
                                // Play player death sound effect
                                soundMgr->playPlayerDeath();
                                
                                // Check if score qualifies for high scores
                                if (score > 0)
                                {
                                    // Transition to name input state
                                    gameState = STATE_ENTER_NAME;
                                    playerName = "";  // Reset player name
                                }
                                else
                                {
                                    // Score is 0, go directly to game over screen
                                    gameState = STATE_GAME_OVER;
                                    
                                    // Update game over text with final score
                                    gameOverScore.setString("Final Score: " + to_string(score));
                                    
                                    // Center all game over text elements with proper padding
                                    float titleWidth = gameOverTitle.getLocalBounds().size.x;
                                    gameOverTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 150.0f));
                                    
                                    float scoreWidth = gameOverScore.getLocalBounds().size.x;
                                    gameOverScore.setPosition(sf::Vector2f((1280.0f - scoreWidth) / 2.0f, 250.0f));  // 100px padding below title
                                    
                                    float restartWidth = gameOverRestart.getLocalBounds().size.x;
                                    gameOverRestart.setPosition(sf::Vector2f((1280.0f - restartWidth) / 2.0f, 320.0f));  // 70px padding below score
                                    
                                    float quitWidth = gameOverQuit.getLocalBounds().size.x;
                                    gameOverQuit.setPosition(sf::Vector2f((1280.0f - quitWidth) / 2.0f, 370.0f));  // 50px padding below restart
                                }
                            }
                            else
                            {
                                // Player still has lives - respawn
                                // Reset player position to spawn point
                                playerShip->resetPosition(initialPlayerX, initialPlayerY);
                                
                                // CRITICAL: Clear all active enemy bullets to prevent instant death on respawn
                                enemyBulletMgr->reset();
                            }
                            
                            // Break out of loop (only process one collision per frame)
                            break;
                        }
                    }
                }
            }
            
            // Logic C: Player vs Enemy Bullet Collision (LIVES SYSTEM)
            Projectile** enemyBullets = enemyBulletMgr->getBullets();
            int enemyBulletCount = enemyBulletMgr->getCount();
            
            if (playerShip != nullptr && heroShip != nullptr)
            {
                sf::FloatRect playerBounds = heroShip->getBounds();
                
                for (int i = 0; i < enemyBulletCount; i++)
                {
                    if (enemyBullets[i] != nullptr && enemyBullets[i]->getIsActive())
                    {
                        sf::FloatRect bulletBounds = enemyBullets[i]->getBounds();
                        
                        // Manual rectangle intersection check
                        float playerLeft = playerBounds.position.x;
                        float playerRight = playerBounds.position.x + playerBounds.size.x;
                        float playerTop = playerBounds.position.y;
                        float playerBottom = playerBounds.position.y + playerBounds.size.y;
                        
                        float bulletLeft = bulletBounds.position.x;
                        float bulletRight = bulletBounds.position.x + bulletBounds.size.x;
                        float bulletTop = bulletBounds.position.y;
                        float bulletBottom = bulletBounds.position.y + bulletBounds.size.y;
                        
                        bool rectanglesOverlap = 
                            (playerLeft < bulletRight) &&
                            (playerRight > bulletLeft) &&
                            (playerTop < bulletBottom) &&
                            (playerBottom > bulletTop);
                        
                        if (rectanglesOverlap)
                        {
                            // COLLISION DETECTED - Player hit by enemy bullet!
                            // Step 1: Lose a life
                            playerShip->loseLife();
                            
                            // Play life lost sound effect
                            soundMgr->playLifeLost();
                            
                            // Deactivate the bullet
                            enemyBullets[i]->deactivate();
                            
                            // Step 2: Check if player is dead
                            if (playerShip->isDead())
                            {
                                // Player has no lives left - GAME OVER
                                // Play player death sound effect
                                soundMgr->playPlayerDeath();
                                
                                // Check if score qualifies for high scores
                                if (score > 0)
                                {
                                    // Transition to name input state
                                    gameState = STATE_ENTER_NAME;
                                    playerName = "";  // Reset player name
                                }
                                else
                                {
                                    // Score is 0, go directly to game over screen
                                    gameState = STATE_GAME_OVER;
                                    
                                    // Update game over text with final score
                                    gameOverScore.setString("Final Score: " + to_string(score));
                                    
                                    // Center all game over text elements with proper padding
                                    float titleWidth = gameOverTitle.getLocalBounds().size.x;
                                    gameOverTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 150.0f));
                                    
                                    float scoreWidth = gameOverScore.getLocalBounds().size.x;
                                    gameOverScore.setPosition(sf::Vector2f((1280.0f - scoreWidth) / 2.0f, 250.0f));  // 100px padding below title
                                    
                                    float restartWidth = gameOverRestart.getLocalBounds().size.x;
                                    gameOverRestart.setPosition(sf::Vector2f((1280.0f - restartWidth) / 2.0f, 320.0f));  // 70px padding below score
                                    
                                    float quitWidth = gameOverQuit.getLocalBounds().size.x;
                                    gameOverQuit.setPosition(sf::Vector2f((1280.0f - quitWidth) / 2.0f, 370.0f));  // 50px padding below restart
                                }
                            }
                            else
                            {
                                // Player still has lives - respawn
                                // Reset player position to spawn point
                                playerShip->resetPosition(initialPlayerX, initialPlayerY);
                                
                                // CRITICAL: Clear all active enemy bullets to prevent instant death on respawn
                                enemyBulletMgr->reset();
                            }
                            
                            // Break out of loop (only process one collision per frame)
                            break;
                        }
                    }
                }
            }
            
            // Logic E: Player vs Gem Collision (GEM COLLECTION SYSTEM)
            if (playerShip != nullptr && heroShip != nullptr)
            {
                sf::FloatRect playerBounds = heroShip->getBounds();
                SpaceGem** gemArr = gemMgr->getGems();
                int gemCount = gemMgr->getCount();
                
                for (int i = 0; i < gemCount; i++)
                {
                    if (gemArr[i] != nullptr && gemArr[i]->getIsActive())
                    {
                        sf::FloatRect gemBounds = gemArr[i]->getBounds();
                        
                        // Manual rectangle intersection check
                        float playerLeft = playerBounds.position.x;
                        float playerRight = playerBounds.position.x + playerBounds.size.x;
                        float playerTop = playerBounds.position.y;
                        float playerBottom = playerBounds.position.y + playerBounds.size.y;
                        
                        float gemLeft = gemBounds.position.x;
                        float gemRight = gemBounds.position.x + gemBounds.size.x;
                        float gemTop = gemBounds.position.y;
                        float gemBottom = gemBounds.position.y + gemBounds.size.y;
                        
                        bool rectanglesOverlap = 
                            (playerLeft < gemRight) &&
                            (playerRight > gemLeft) &&
                            (playerTop < gemBottom) &&
                            (playerBottom > gemTop);
                        
                        if (rectanglesOverlap)
                        {
                            // COLLISION DETECTED - Player collected gem!
                            // ========================================================================
                            // RUBRIC REQUIREMENT: Operator Overloading - Add gem value using operator+
                            // ========================================================================
                            // Use overloaded operator+ to add gem value to player wallet
                            playerWallet = playerWallet + *gemArr[i];
                            
                            // Add gem value to score
                            score += gemArr[i]->getValue();
                            
                            // Increment gem counter
                            gemsCollected++;
                            
                            // Update gem text display
                            gemText.setString("Gems: " + to_string(gemsCollected));
                            
                            // Update score text
                            scoreText.setString("Score: " + to_string(score));
                            
                            // Play collect sound effect
                            soundMgr->playCollect();
                            
                            // ========================================================================
                            // ACHIEVEMENT CHECK: Activate achievement when 3 gems are collected
                            // ========================================================================
                            if (gemsCollected == 3)
                            {
                                achievementTimer = 3.0f;  // Show for 3 seconds
                            }
                            
                            // Deactivate the gem (will be removed by GemManager's update)
                            gemArr[i]->deactivate();
                            
                            // Break out of loop (only process one collision per frame)
                            break;
                        }
                    }
                }
            }
            
            // Logic D: Player vs Asteroid Collision (INSTANT GAME OVER)
            if (playerShip != nullptr && heroShip != nullptr)
            {
                sf::FloatRect playerBounds = heroShip->getBounds();
                
                for (int i = 0; i < asteroidCount; i++)
                {
                    if (asteroids[i] != nullptr && asteroids[i]->getIsActive())
                    {
                        sf::FloatRect asteroidBounds = asteroids[i]->getBounds();
                        
                        // Manual rectangle intersection check
                        float playerLeft = playerBounds.position.x;
                        float playerRight = playerBounds.position.x + playerBounds.size.x;
                        float playerTop = playerBounds.position.y;
                        float playerBottom = playerBounds.position.y + playerBounds.size.y;
                        
                        float asteroidLeft = asteroidBounds.position.x;
                        float asteroidRight = asteroidBounds.position.x + asteroidBounds.size.x;
                        float asteroidTop = asteroidBounds.position.y;
                        float asteroidBottom = asteroidBounds.position.y + asteroidBounds.size.y;
                        
                        bool rectanglesOverlap = 
                            (playerLeft < asteroidRight) &&
                            (playerRight > asteroidLeft) &&
                            (playerTop < asteroidBottom) &&
                            (playerBottom > asteroidTop);
                        
                        if (rectanglesOverlap)
                        {
                            // COLLISION DETECTED - Player hit by asteroid!
                            // Step 1: Lose a life
                            playerShip->loseLife();
                            
                            // Play life lost sound effect
                            soundMgr->playLifeLost();
                            
                            // Deactivate the asteroid
                            asteroids[i]->deactivate();
                            
                            // Step 2: Check if player is dead
                            if (playerShip->isDead())
                            {
                                // Player has no lives left - GAME OVER
                                // Play player death sound effect
                                soundMgr->playPlayerDeath();
                                
                                // Check if score qualifies for high scores
                                if (score > 0)
                                {
                                    // Transition to name input state
                                    gameState = STATE_ENTER_NAME;
                                    playerName = "";  // Reset player name
                                }
                                else
                                {
                                    // Score is 0, go directly to game over screen
                                    gameState = STATE_GAME_OVER;
                                    
                                    // Update game over text with final score
                                    gameOverScore.setString("Final Score: " + to_string(score));
                                    
                                    // Center all game over text elements with proper padding
                                    float titleWidth = gameOverTitle.getLocalBounds().size.x;
                                    gameOverTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 150.0f));
                                    
                                    float scoreWidth = gameOverScore.getLocalBounds().size.x;
                                    gameOverScore.setPosition(sf::Vector2f((1280.0f - scoreWidth) / 2.0f, 250.0f));  // 100px padding below title
                                    
                                    float restartWidth = gameOverRestart.getLocalBounds().size.x;
                                    gameOverRestart.setPosition(sf::Vector2f((1280.0f - restartWidth) / 2.0f, 320.0f));  // 70px padding below score
                                    
                                    float quitWidth = gameOverQuit.getLocalBounds().size.x;
                                    gameOverQuit.setPosition(sf::Vector2f((1280.0f - quitWidth) / 2.0f, 370.0f));  // 50px padding below restart
                                }
                            }
                            else
                            {
                                // Player still has lives - respawn
                                // Reset player position to spawn point
                                playerShip->resetPosition(initialPlayerX, initialPlayerY);
                                
                                // CRITICAL: Clear all active enemy bullets to prevent instant death on respawn
                                enemyBulletMgr->reset();
                            }
                            
                            // Break out of loop (only process one collision per frame)
                            break;
                        }
                    }
                }
            }
            
            // ========================================================================
            // TASK 5: PLAYER VS POWER-UP COLLISION DETECTION
            // ========================================================================
            if (playerShip != nullptr && heroShip != nullptr)
            {
                sf::FloatRect playerBounds = heroShip->getBounds();
                PowerUp** powerUps = powerUpMgr->getPowerUps();
                int powerUpCount = powerUpMgr->getCount();
                
                for (int i = 0; i < powerUpCount; i++)
                {
                    if (powerUps[i] != nullptr && powerUps[i]->getIsActive())
                    {
                        sf::FloatRect powerUpBounds = powerUps[i]->getBounds();
                        
                        // Manual rectangle intersection check
                        float playerLeft = playerBounds.position.x;
                        float playerRight = playerBounds.position.x + playerBounds.size.x;
                        float playerTop = playerBounds.position.y;
                        float playerBottom = playerBounds.position.y + playerBounds.size.y;
                        
                        float powerUpLeft = powerUpBounds.position.x;
                        float powerUpRight = powerUpBounds.position.x + powerUpBounds.size.x;
                        float powerUpTop = powerUpBounds.position.y;
                        float powerUpBottom = powerUpBounds.position.y + powerUpBounds.size.y;
                        
                        bool rectanglesOverlap = 
                            (playerLeft < powerUpRight) &&
                            (playerRight > powerUpLeft) &&
                            (playerTop < powerUpBottom) &&
                            (playerBottom > powerUpTop);
                        
                        if (rectanglesOverlap)
                        {
                            // COLLISION DETECTED - Player collected power-up!
                            // Demonstrates Operator Overloading for Resource Combination
                            // Uses operator+= to combine power-up with player
                            *playerShip += *powerUps[i];
                            
                            // Play collect sound effect
                            soundMgr->playCollect();
                            
                            // Destroy the power-up
                            powerUps[i]->deactivate();
                            
                            // Break out of loop (only process one collision per frame)
                            break;
                        }
                    }
                }
            }
        }
        
        // ========================================================================
        // GAME STATE: STATE_PAUSE - Handle pause menu input
        // ========================================================================
        if (gameState == STATE_PAUSE)
        {
            // Handle R or P key to resume
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
            {
                if (!pauseKeyPressed)
                {
                    gameState = STATE_PLAYING;
                    pauseKeyPressed = true;
                }
            }
            else
            {
                pauseKeyPressed = false;
            }
            
            // Handle T key to restart level
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::T))
            {
                if (!tKeyPressed)
                {
                    // Reset player position
                    if (playerShip != nullptr)
                    {
                        playerShip->resetPosition(initialPlayerX, initialPlayerY);
                    }
                    
                    // Clear enemies and bullets
                    enemyMgr->reset();
                    bulletMgr->reset();
                    enemyBulletMgr->reset();
                    asteroidMgr->reset();
                    powerUpMgr->reset();
                    gemMgr->reset();
                    
                    // Reset score and game time
                    score = 0;
                    gameTime = 0.0f;
                    scoreText.setString("Score: 0");
                    
                    // Reset gem system
                    playerWallet = SpaceGem(0);
                    gemsCollected = 0;
                    gemText.setString("Gems: 0");
                    achievementTimer = 0.0f;  // Reset achievement timer
                    
                    // Reset player lives
                    if (playerShip != nullptr)
                    {
                        playerShip->resetLives();
                    }
                    
                    // Respawn initial enemies for Level 1
                    const float ENEMY_Y_POSITION = 150.0f;
                    const int NUM_ENEMIES = 5;
                    for (int i = 0; i < NUM_ENEMIES; i++)
                    {
                        float enemyX = 100.0f + static_cast<float>(i) * 200.0f;
                        enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION);
                    }
                    
                    // Return to playing state
                    gameState = STATE_PLAYING;
                    tKeyPressed = true;
                }
            }
            else
            {
                tKeyPressed = false;
            }
            
            // Handle Q key to quit to menu
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
            {
                if (!qKeyPressed)
                {
                    // Reset everything
                    if (playerShip != nullptr)
                    {
                        playerShip->resetPosition(initialPlayerX, initialPlayerY);
                        playerShip->resetLives();
                    }
                    
                    // Clear all game objects
                    enemyMgr->reset();
                    bulletMgr->reset();
                    enemyBulletMgr->reset();
                    asteroidMgr->reset();
                    powerUpMgr->reset();
                    gemMgr->reset();
                    
                    // Reset score and game time
                    score = 0;
                    gameTime = 0.0f;
                    scoreText.setString("Score: 0");
                    
                    // Reset gem system
                    playerWallet = SpaceGem(0);
                    gemsCollected = 0;
                    gemText.setString("Gems: 0");
                    achievementTimer = 0.0f;  // Reset achievement timer
                    
                    // Return to menu
                    gameState = STATE_MENU;
                    qKeyPressed = true;
                }
            }
            else
            {
                qKeyPressed = false;
            }
            
            // Update pause menu text positions (center them)
            float titleWidth = pauseTitle.getLocalBounds().size.x;
            pauseTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 200.0f));
            
            float resumeWidth = pauseResume.getLocalBounds().size.x;
            pauseResume.setPosition(sf::Vector2f((1280.0f - resumeWidth) / 2.0f, 320.0f));
            
            float restartWidth = pauseRestart.getLocalBounds().size.x;
            pauseRestart.setPosition(sf::Vector2f((1280.0f - restartWidth) / 2.0f, 370.0f));
            
            float quitWidth = pauseQuit.getLocalBounds().size.x;
            pauseQuit.setPosition(sf::Vector2f((1280.0f - quitWidth) / 2.0f, 420.0f));
        }
        
        // ========================================================================
        // GAME STATE: STATE_GAME_OVER - Handle restart and quit input
        // ========================================================================
        if (gameState == STATE_GAME_OVER)
        {
            // Still update starfield animation (white stars like menu)
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;
            }
            
            // Check for Q key press to quit
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
            {
                gameWindow.close();
            }
            
            // Check for R key press to restart
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            {
                if (!rKeyPressed)
                {
                    // RESET GAME:
                    // 1. Reset score and game time
                    score = 0;
                    gameTime = 0.0f;
                    scoreText.setString("Score: 0");
                    
                    // 2. Reset gem system
                    playerWallet = SpaceGem(0);  // Reset wallet
                    gemsCollected = 0;
                    gemText.setString("Gems: 0");
                    achievementTimer = 0.0f;  // Reset achievement timer
                    
                    // 3. Reset player lives, position and rotation
                    if (playerShip != nullptr)
                    {
                        playerShip->resetLives();  // Reset lives to 3
                        playerShip->resetPosition(initialPlayerX, initialPlayerY);
                    }
                    
                    // 4. Reset victory flag
                    isVictory = false;
                    
                    // 5. Reset level to 1
                    currentLevel = 1;
                    enemySpeedMult = 1.0f;
                    asteroidSpeedMult = 1.0f;
                    asteroidSpawnTimer = 2.0f;
                    
                    // 6. Clear all enemies, bullets, asteroids, power-ups, gems
                    bulletMgr->reset();
                    enemyBulletMgr->reset();
                    enemyMgr->reset();
                    asteroidMgr->reset();
                    powerUpMgr->reset();
                    gemMgr->reset();
                    
                    // 7. Respawn exactly 5 enemies, spaced horizontally (Level 1 setup)
                    const float ENEMY_Y_POSITION = 150.0f;  // All enemies at same Y height
                    const int NUM_ENEMIES = 5;                // Exactly 5 enemies
                    
                    // Use for-loop to spawn exactly 5 enemies, spaced horizontally
                    for (int i = 0; i < NUM_ENEMIES; i++)
                    {
                        // Calculate X position: 100 + i * 200
                        // This spaces enemies evenly: 100, 300, 500, 700, 900
                        float enemyX = 100.0f + static_cast<float>(i) * 200.0f;
                        
                        // Spawn enemy at calculated position
                        enemyMgr->spawnEnemyAtPosition(enemyX, ENEMY_Y_POSITION);
                    }
                    
                    // 4. Set game state back to playing
                    gameState = STATE_PLAYING;
                    
                    rKeyPressed = true;
                }
            }
            else
            {
                // Reset R key state when key is released
                rKeyPressed = false;
            }
            
            // Still update starfield animation (visual effect continues)
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;
            }
        }
        
        // ========================================================================
        // GAME STATE: STATE_ENTER_NAME - Handle name input
        // ========================================================================
        if (gameState == STATE_ENTER_NAME)
        {
            // Update player name text (with cursor)
            playerNameText.setString(playerName + "_");
            
            // Update victory/game over text based on isVictory flag
            if (isVictory)
            {
                // Victory message
                victorySubtitle.setString("Galaxy Saved. Final Score: " + to_string(score));
                
                // Center victory title (MISSION on first line, ACCOMPLISHED! on second line)
                sf::FloatRect titleBounds = victoryTitle.getLocalBounds();
                victoryTitle.setOrigin(sf::Vector2f(titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f));
                victoryTitle.setPosition(sf::Vector2f(1280.0f / 2.0f, 150.0f));
                
                // Center victory subtitle with padding below title (120px padding)
                float subtitleWidth = victorySubtitle.getLocalBounds().size.x;
                victorySubtitle.setPosition(sf::Vector2f((1280.0f - subtitleWidth) / 2.0f, 300.0f));
                
                // Position name input prompt with padding below subtitle (100px padding)
                nameInputPrompt.setPosition(sf::Vector2f((1280.0f - nameInputPrompt.getLocalBounds().size.x) / 2.0f, 400.0f));
                
                // Position player name text below prompt (50px padding)
                playerNameText.setPosition(sf::Vector2f((1280.0f - playerNameText.getLocalBounds().size.x) / 2.0f, 450.0f));
            }
            else
            {
                // Game Over message
                gameOverSubtitleNameEntry.setString("Final Score: " + to_string(score));
                
                // Center game over title
                float titleWidth = gameOverTitleNameEntry.getLocalBounds().size.x;
                gameOverTitleNameEntry.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 150.0f));
                
                // Center game over subtitle with padding (100px below title)
                float subtitleWidth = gameOverSubtitleNameEntry.getLocalBounds().size.x;
                gameOverSubtitleNameEntry.setPosition(sf::Vector2f((1280.0f - subtitleWidth) / 2.0f, 250.0f));
                
                // Position name input prompt with padding below subtitle (100px padding)
                nameInputPrompt.setPosition(sf::Vector2f((1280.0f - nameInputPrompt.getLocalBounds().size.x) / 2.0f, 350.0f));
                
                // Position player name text below prompt (50px padding)
                playerNameText.setPosition(sf::Vector2f((1280.0f - playerNameText.getLocalBounds().size.x) / 2.0f, 400.0f));
            }
            
            // Still update starfield animation (white starfield for menu theme)
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;
            }
        }
        
        // ========================================================================
        // GAME STATE: STATE_HIGH_SCORES - Display high scores
        // ========================================================================
        if (gameState == STATE_HIGH_SCORES)
        {
            // Check for Escape key to return to menu
            static bool escapeKeyPressed = false;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
            {
                if (!escapeKeyPressed)
                {
                    // Return to menu instead of closing window
                    gameState = STATE_MENU;
                    escapeKeyPressed = true;
                }
            }
            else
            {
                escapeKeyPressed = false;
            }
            
            // Update high scores display
            if (scoreMgr != nullptr)
            {
                ScoreEntry* scores = scoreMgr->getScores();
                int numScores = scoreMgr->getNumScores();
                
                // Display up to 20 scores
                int displayCount = (numScores < 20) ? numScores : 20;
                for (int i = 0; i < displayCount; i++)
                {
                    // Format: "1. Name ..... 1000 (Time: 60s)"
                    string scoreLine = to_string(i + 1) + ". " + scores[i].name;
                    scoreLine += " ..... " + to_string(scores[i].score);
                    scoreLine += " (Time: " + to_string(static_cast<int>(scores[i].time)) + "s)";
                    highScoreTexts[i].setString(scoreLine);
                }
                
                // Clear remaining text slots
                for (int i = displayCount; i < 20; i++)
                {
                    highScoreTexts[i].setString("");
                }
            }
            
            // Center high scores title
            float titleWidth = highScoresTitle.getLocalBounds().size.x;
            highScoresTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 50.0f));
            
            // Still update starfield animation
            starfieldTimer += deltaTime * starfieldPulseSpeed;
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                float pulseValue = sin(starfieldTimer + gameStars[i].x * 0.01f) * 0.5f + 0.5f;
                gameStars[i].brightness = pulseValue * 0.7f + 0.3f;
            }
        }

        // ========================================================================
        // DRAW LOOP - Always draw background, then state-specific content
        // ========================================================================
        gameWindow.clear(sf::Color::Black);
        
        // ========================================================================
        // TASK 2: STARFIELD - Draw starfield background (always visible)
        // Color changes based on game state: Purple for PLAYING, White for GAME_OVER
        // ========================================================================
        for (int i = 0; i < NUM_GAME_STARS; i++)
        {
            sf::CircleShape star(1.5f);  // Small star
            star.setPosition(sf::Vector2f(gameStars[i].x, gameStars[i].y));
            
            unsigned char brightnessValue = static_cast<unsigned char>(gameStars[i].brightness * 255);
            
            // Color logic based on game state and level
            if (gameState == STATE_PLAYING || gameState == STATE_PAUSE)
            {
                // Level-based star colors
                if (currentLevel == 1)
                {
                    // PURPLE COLOR LOGIC: Use shades of purple for Level 1
                    // Formula: sf::Color(red, green, blue, alpha)
                    // Purple = high red, low green, high blue
                    // Purple shades: (150, 50, 250) base color, scaled by brightness
                    unsigned char redValue = static_cast<unsigned char>(150 * gameStars[i].brightness);
                    unsigned char greenValue = static_cast<unsigned char>(50 * gameStars[i].brightness);
                    unsigned char blueValue = static_cast<unsigned char>(250 * gameStars[i].brightness);
                    star.setFillColor(sf::Color(redValue, greenValue, blueValue, brightnessValue));
                }
                else if (currentLevel == 2)
                {
                    // YELLOW COLOR LOGIC: Use shades of yellow for Level 2
                    // Yellow = high red, high green, low blue
                    // Yellow shades: (255, 255, 0) base color, scaled by brightness
                    unsigned char redValue = static_cast<unsigned char>(255 * gameStars[i].brightness);
                    unsigned char greenValue = static_cast<unsigned char>(255 * gameStars[i].brightness);
                    unsigned char blueValue = static_cast<unsigned char>(50 * gameStars[i].brightness);
                    star.setFillColor(sf::Color(redValue, greenValue, blueValue, brightnessValue));
                }
                else if (currentLevel == 3)
                {
                    // RED COLOR LOGIC: Use shades of red for Level 3
                    // Red = high red, low green, low blue
                    // Red shades: (255, 50, 50) base color, scaled by brightness
                    unsigned char redValue = static_cast<unsigned char>(255 * gameStars[i].brightness);
                    unsigned char greenValue = static_cast<unsigned char>(50 * gameStars[i].brightness);
                    unsigned char blueValue = static_cast<unsigned char>(50 * gameStars[i].brightness);
                    star.setFillColor(sf::Color(redValue, greenValue, blueValue, brightnessValue));
                }
                else
                {
                    // Default to purple if level is unexpected
                    unsigned char redValue = static_cast<unsigned char>(150 * gameStars[i].brightness);
                    unsigned char greenValue = static_cast<unsigned char>(50 * gameStars[i].brightness);
                    unsigned char blueValue = static_cast<unsigned char>(250 * gameStars[i].brightness);
                    star.setFillColor(sf::Color(redValue, greenValue, blueValue, brightnessValue));
                }
            }
            else
            {
                // WHITE COLOR LOGIC: Use white stars in Game Over state (like menu)
                star.setFillColor(sf::Color(brightnessValue, brightnessValue, brightnessValue, brightnessValue));
            }
            
            gameWindow.draw(star);
        }
        
        // ========================================================================
        // TASK 4: VISUAL LIVES HUD - Draw player sprite icons in top right corner
        // ========================================================================
        // Only draw lives HUD if player exists and game is playing, paused, or game over (show remaining lives)
        if (playerShip != nullptr && (gameState == STATE_PLAYING || gameState == STATE_PAUSE || gameState == STATE_GAME_OVER))
        {
            // Load player texture for life icons (static to avoid reloading every frame)
            static sf::Texture lifeIconTexture;
            static bool textureLoaded = false;
            
            // Load texture once (static to avoid reloading every frame)
            if (!textureLoaded)
            {
                if (lifeIconTexture.loadFromFile("assets/player.png"))
                {
                    textureLoaded = true;
                }
            }
            
            // Draw life icons for each remaining life
            int currentLives = playerShip->getLives();
            for (int i = 0; i < currentLives; i++)
            {
                // Create a temporary sprite for the life icon
                sf::Sprite lifeIcon(lifeIconTexture);
                
                // Scale it down significantly (0.2f as specified)
                lifeIcon.setScale(sf::Vector2f(0.2f, 0.2f));
                
                // Set origin to center for proper positioning
                float iconWidth = static_cast<float>(lifeIconTexture.getSize().x) * 0.2f;
                float iconHeight = static_cast<float>(lifeIconTexture.getSize().y) * 0.2f;
                lifeIcon.setOrigin(sf::Vector2f(iconWidth / 2.0f, iconHeight / 2.0f));
                
                // Position in top right corner: x = 1200 - (i * 40), y = 20
                float iconX = 1200.0f - (static_cast<float>(i) * 40.0f);
                float iconY = 20.0f;
                lifeIcon.setPosition(sf::Vector2f(iconX, iconY));
                
                // Draw the life icon
                gameWindow.draw(lifeIcon);
            }
        }
        
        // ========================================================================
        // DRAW STATE-SPECIFIC CONTENT
        // ========================================================================
        if (gameState == STATE_PLAYING || gameState == STATE_PAUSE)
        {
            // Draw game objects during gameplay
            // Demonstrates: Polymorphism (virtual function ensures correct draw() is called)
            if (heroShip != nullptr)
            {
                heroShip->draw(gameWindow);
            }
            
            // Draw all player bullets
            bulletMgr->draw(gameWindow);
            
            // Draw all enemy bullets (colored RED)
            enemyBulletMgr->draw(gameWindow);
            
            // Draw all enemies
            enemyMgr->draw(gameWindow);
            
            // Draw all asteroids
            asteroidMgr->draw(gameWindow);
            
            // Draw all power-ups
            powerUpMgr->draw(gameWindow);
            
            // Draw all gems
            gemMgr->draw(gameWindow);
            
            // Draw score text (top left corner)
            gameWindow.draw(scoreText);
            
            // Draw gem text (below score)
            gameWindow.draw(gemText);
            
            // Draw achievement text if timer is active
            if (achievementTimer > 0.0f)
            {
                gameWindow.draw(achievementText);
            }
            
            // Draw Level 2 text overlay if active
            if (showLevel2Text)
            {
                // Center the text
                float textWidth = level2Text.getLocalBounds().size.x;
                float textHeight = level2Text.getLocalBounds().size.y;
                level2Text.setPosition(sf::Vector2f((1280.0f - textWidth) / 2.0f, (720.0f - textHeight) / 2.0f));
                gameWindow.draw(level2Text);
            }
            
            // Draw Level 3 text overlay if active
            if (showLevel3Text)
            {
                // Center "LEVEL 3" text
                level3Text.setString("LEVEL 3");
                float textWidth = level3Text.getLocalBounds().size.x;
                float textHeight = level3Text.getLocalBounds().size.y;
                level3Text.setPosition(sf::Vector2f((1280.0f - textWidth) / 2.0f, (720.0f - textHeight) / 2.0f - 50.0f));
                gameWindow.draw(level3Text);
                
                // Center "FINAL LEVEL" text below
                float subtitleWidth = level3SubtitleText.getLocalBounds().size.x;
                float subtitleHeight = level3SubtitleText.getLocalBounds().size.y;
                level3SubtitleText.setPosition(sf::Vector2f((1280.0f - subtitleWidth) / 2.0f, (720.0f - subtitleHeight) / 2.0f + 50.0f));
                gameWindow.draw(level3SubtitleText);
            }
        }
        else if (gameState == STATE_GAME_OVER)
        {
            // Draw starfield background (white stars like menu)
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                sf::CircleShape star(2.0f);
                star.setPosition(sf::Vector2f(gameStars[i].x, gameStars[i].y));
                
                unsigned char brightnessValue = static_cast<unsigned char>(gameStars[i].brightness * 255);
                star.setFillColor(sf::Color(brightnessValue, brightnessValue, brightnessValue, brightnessValue));
                gameWindow.draw(star);
            }
            
            // Draw game over text elements (using dual fonts)
            gameWindow.draw(gameOverTitle);   // "GAME OVER" - Large, Yellow
            gameWindow.draw(gameOverScore);   // "Final Score: X" - Subtitle font
            gameWindow.draw(gameOverRestart); // "Press R to Restart" - Subtitle font
            gameWindow.draw(gameOverQuit);    // "Press Q to Quit" - Subtitle font
        }
        else if (gameState == STATE_ENTER_NAME)
        {
            // Draw name input screen with victory or game over message
            if (isVictory)
            {
                // Draw victory message
                gameWindow.draw(victoryTitle);      // "MISSION ACCOMPLISHED!"
                gameWindow.draw(victorySubtitle);   // "Galaxy Saved. Final Score: X"
            }
            else
            {
                // Draw game over message
                gameWindow.draw(gameOverTitleNameEntry);      // "GAME OVER"
                gameWindow.draw(gameOverSubtitleNameEntry);    // "Final Score: X"
            }
            
            // Draw name input prompt and player name
            gameWindow.draw(nameInputPrompt);  // "Enter Name:"
            gameWindow.draw(playerNameText);    // Player name with cursor
        }
        else if (gameState == STATE_HIGH_SCORES)
        {
            // Draw high scores screen
            gameWindow.draw(highScoresTitle);  // "TOP SCORES"
            
            // Draw all high score entries
            for (int i = 0; i < 20; i++)
            {
                if (highScoreTexts[i].getString().getSize() > 0)
                {
                    gameWindow.draw(highScoreTexts[i]);
                }
            }
            
            // Draw instruction to return to menu
            sf::Text returnText(gameSubtitleFont);
            returnText.setCharacterSize(25);
            returnText.setFillColor(sf::Color::Cyan);
            returnText.setString("Press ESC to return to Menu");
            float returnWidth = returnText.getLocalBounds().size.x;
            returnText.setPosition(sf::Vector2f((1280.0f - returnWidth) / 2.0f, 680.0f));
            gameWindow.draw(returnText);
        }
        else if (gameState == STATE_MENU)
        {
            // Draw starfield background (white stars like menu)
            for (int i = 0; i < NUM_GAME_STARS; i++)
            {
                sf::CircleShape star(2.0f);
                star.setPosition(sf::Vector2f(gameStars[i].x, gameStars[i].y));
                
                unsigned char brightnessValue = static_cast<unsigned char>(gameStars[i].brightness * 255);
                star.setFillColor(sf::Color(brightnessValue, brightnessValue, brightnessValue, brightnessValue));
                gameWindow.draw(star);
            }
            
            // Center and draw menu title
            float titleWidth = menuTitle.getLocalBounds().size.x;
            menuTitle.setPosition(sf::Vector2f((1280.0f - titleWidth) / 2.0f, 100.0f));
            gameWindow.draw(menuTitle);
            
            // Center and draw menu subtitle
            float subtitleWidth = menuSubtitle.getLocalBounds().size.x;
            menuSubtitle.setPosition(sf::Vector2f((1280.0f - subtitleWidth) / 2.0f, 200.0f));
            gameWindow.draw(menuSubtitle);
            
            // Position and draw menu options
            float baseY = 350.0f;
            float spacing = 80.0f;
            
            float opt1Width = menuOption1.getLocalBounds().size.x;
            menuOption1.setPosition(sf::Vector2f((1280.0f - opt1Width) / 2.0f, baseY));
            gameWindow.draw(menuOption1);
            
            float opt2Width = menuOption2.getLocalBounds().size.x;
            menuOption2.setPosition(sf::Vector2f((1280.0f - opt2Width) / 2.0f, baseY + spacing));
            gameWindow.draw(menuOption2);
            
            float opt3Width = menuOption3.getLocalBounds().size.x;
            menuOption3.setPosition(sf::Vector2f((1280.0f - opt3Width) / 2.0f, baseY + spacing * 2));
            gameWindow.draw(menuOption3);
            
            // Draw roll number in bottom right (matching starting menu)
            float rollWidth = menuRollNumber.getLocalBounds().size.x;
            menuRollNumber.setPosition(sf::Vector2f(1280.0f - rollWidth - 20.0f, 680.0f));
            gameWindow.draw(menuRollNumber);
        }
        
        // ========================================================================
        // PAUSE MENU - Draw last so it appears on top of everything
        // ========================================================================
        if (gameState == STATE_PAUSE)
        {
            // Draw dimmed overlay
            gameWindow.draw(pauseOverlay);
            
            // Draw pause menu text
            gameWindow.draw(pauseTitle);
            gameWindow.draw(pauseResume);
            gameWindow.draw(pauseRestart);
            gameWindow.draw(pauseQuit);
        }

        gameWindow.display();
    }

    // CRITICAL: Clean up dynamically allocated memory
    // Virtual destructor ensures proper cleanup chain
    // Demonstrates: Virtual Destructor, Dynamic Memory Management, Templates (Bonus)
    safeDelete(heroShip);
    playerShip = nullptr;  // Both point to same object, so set both to nullptr

    // Clean up managers using template function
    // Demonstrates: Templates (Bonus)
    safeDelete(bulletMgr);
    safeDelete(enemyMgr);
    safeDelete(enemyBulletMgr);
    safeDelete(asteroidMgr);
    safeDelete(powerUpMgr);
    safeDelete(gemMgr);
    safeDelete(scoreMgr);
    safeDelete(soundMgr);

    return 0;
}

#pragma warning(pop)  // Restore warning settings
