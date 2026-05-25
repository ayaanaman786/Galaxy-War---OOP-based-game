#ifndef GALAXY_WARS_H
#define GALAXY_WARS_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <fstream>
#include <exception>
#include <sstream>

// ============================================================================
// TEMPLATE FUNCTION - Safe Pointer Deletion
// Demonstrates: Templates (Bonus)
// ============================================================================

template <typename T>
void safeDelete(T*& ptr)
{
    if (ptr != nullptr)
    {
        delete ptr;
        ptr = nullptr;
    }
}

// ============================================================================
// STAR STRUCTURE - Shared between Menu and Game
// Demonstrates: Struct Definition, Reusability
// ============================================================================

struct Star
{
    float x;           // X position on screen
    float y;           // Y position on screen
    float brightness;  // Brightness value (0.0 to 1.0) for twinkling effect
    float speed;       // Speed for animation (if needed)
};

// ============================================================================
// MENU SYSTEM CLASS
// Demonstrates: Static Members and Static Methods
// ============================================================================

class MenuSystem
{
public:
    // Static constants - belong to the class, not instances
    // Demonstrates: Static Members
    static const int MENU_START_GAME = 0;
    static const int MENU_HIGH_SCORES = 1;
    static const int MENU_EXIT_GAME = 2;

    // Static function - can be called without creating an object
    // Demonstrates: Static Methods
    // Returns the selected menu option as an integer
    static int runMenu(sf::RenderWindow& window);
};

// ============================================================================
// GAMEOBJECT - Abstract Base Class
// Demonstrates: Abstraction, Encapsulation, Virtual Destructor
// ============================================================================

class GameObject
{
protected:
    // Protected members - accessible to derived classes
    // Demonstrates: Encapsulation
    sf::Sprite gameSprite;
    sf::Texture gameTexture;
    float positionX;
    float positionY;

public:
    // Constructor
    GameObject();
    
    // Virtual destructor - CRITICAL for polymorphism
    // Demonstrates: Virtual Destructor
    virtual ~GameObject();

    // Pure virtual functions - must be implemented by derived classes
    // Demonstrates: Abstraction (pure virtual = abstract class)
    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;

    // Getter functions - const correctness
    // Demonstrates: Const Correctness
    float getPositionX() const;
    float getPositionY() const;
    
    // Setter function
    void setPosition(float newX, float newY);
    
    // Function overloading - set position with single value (sets both X and Y)
    // Demonstrates: Function Overloading
    void setPosition(float value);
    
    // Get bounding rectangle for collision detection
    // Returns the global bounds of the sprite (position + size)
    sf::FloatRect getBounds() const;
};

// Forward declaration for PowerUp (needed for operator+=)
class PowerUp;

// ============================================================================
// SPACESHIP - Derived Class
// Demonstrates: Single Inheritance, Polymorphism, Encapsulation, Operator Overloading
// ============================================================================

class Spaceship : public GameObject
{
private:
    // Private members - encapsulation
    float movementSpeed;
    float screenWidth;
    float screenHeight;
    float rotationSpeed;  // Speed at which the ship rotates (degrees per second)
    float currentTilt;    // Current tilt angle in degrees (tracks our own value, avoids SFML angle wrapping)
    int lives;            // Player lives (starts at 3)
    bool isDoubleFireActive;  // Whether double fire power-up is active
    bool isSpeedBoostActive;  // Whether bullet speed boost power-up is active (renamed from Rapid Fire)
    float powerUpTimer;       // Timer to track how long power-up effects last

public:
    // Constructor
    Spaceship();
    
    // Destructor
    ~Spaceship();

    // Override pure virtual update function
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;

    // Handle keyboard input
    void handleInput(float deltaTime);
    
    // Getter functions for bullet spawning
    float getCenterX() const;
    float getCenterY() const;
    
    // Getter function - returns current tilt angle (for directional shooting)
    float getCurrentTilt() const;
    
    // Lives system functions
    int getLives() const;
    void loseLife();
    void resetLives();
    bool isDead() const;
    
    // Power-up system functions
    void activateDoubleFire();
    void activateSpeedBoost();  // Renamed from activateRapidFire
    void restoreLife();
    bool getIsDoubleFireActive() const;
    bool getIsSpeedBoostActive() const;  // Renamed from getIsRapidFireActive
    
    // Operator overloading for resource combination
    // Demonstrates: Operator Overloading
    // Allows syntax: *player += *powerUp;
    void operator+=(const PowerUp& powerUp);
    
    // Reset function - resets position and rotation (for game restart)
    void resetPosition(float x, float y);
};

// ============================================================================
// PROJECTILE - Derived Class
// Demonstrates: Single Inheritance, Polymorphism
// ============================================================================

class Projectile : public GameObject
{
private:
    // Private members - encapsulation
    float bulletSpeed;      // Speed at which bullet moves (magnitude of velocity)
    float velocityX;        // X component of velocity vector (calculated from angle)
    float velocityY;        // Y component of velocity vector (calculated from angle)
    bool isActive;          // Whether the bullet is still active (on screen)

public:
    // Constructor - takes spawn position, angle in degrees, and optional speed (default 500.0f)
    Projectile(float spawnX, float spawnY, float angleDegrees, float speed = 500.0f);
    
    // Destructor
    ~Projectile();

    // Override pure virtual update function
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;

    // Getter function - check if bullet is active
    bool getIsActive() const;
    
    // Setter function - deactivate bullet
    void deactivate();
    
    // Setter function - set bullet speed (for speed boost power-up)
    void setSpeed(float newSpeed);
};

// ============================================================================
// BULLET MANAGER - Manages Dynamic Array of Projectiles
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

class BulletManager
{
private:
    // Dynamic array of Projectile pointers
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    Projectile** bullets;      // Pointer to array of pointers
    int capacity;               // Maximum number of bullets allowed
    int count;                  // Current number of active bullets

public:
    // Constructor - initializes dynamic array
    BulletManager(int maxBullets = 100);
    
    // Destructor - cleans up all bullets and array
    ~BulletManager();

    // Spawn a new bullet at specified position with angle and optional speed
    // If speed is not provided, uses default bullet speed
    void spawnBullet(float x, float y, float angleDegrees, float speed = 500.0f);

    // Update all active bullets
    // Uses "Swap and Pop" logic to remove inactive bullets
    void update(float deltaTime);

    // Draw all active bullets
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all bullets
    void cleanup();
    
    // Getter function - returns current bullet count
    int getCount() const;
    
    // Getter function - returns pointer to bullets array (for collision detection)
    // Returns nullptr if count is 0, otherwise returns the bullets array
    // WARNING: This exposes internal array - use with caution!
    Projectile** getBullets() const;
    
    // Reset function - clears all bullets (for game restart)
    void reset();
};

// ============================================================================
// ENEMY - Abstract Base Class
// Demonstrates: Inheritance, Abstraction, Virtual Functions
// ============================================================================

class Enemy : public GameObject
{
protected:
    // Protected members - accessible to derived classes
    // Demonstrates: Encapsulation
    int health;          // Current health points
    int scoreValue;      // Points awarded when enemy is destroyed

public:
    // Constructor
    Enemy();
    
    // Virtual destructor - CRITICAL for polymorphism
    // Demonstrates: Virtual Destructor
    virtual ~Enemy();

    // Virtual function - can be overridden by derived classes
    // Demonstrates: Virtual Functions
    virtual void takeDamage(int damage);

    // Getter functions
    int getHealth() const;
    int getScoreValue() const;
    
    // Check if enemy is dead
    bool isDead() const;
    
    // Virtual function to check if enemy should be removed (for cleanup)
    virtual bool shouldBeRemoved() const;
    
    // Note: update() and draw() are pure virtual from GameObject,
    // so Enemy remains abstract and must be implemented by derived classes
};

// ============================================================================
// BASIC ENEMY - Derived Class
// Demonstrates: Single Inheritance, Polymorphism
// ============================================================================

// Forward declaration for EnemyBulletManager (defined later)
class EnemyBulletManager;

class BasicEnemy : public Enemy
{
private:
    // Private members - encapsulation
    float speedX;            // Horizontal movement speed (left/right patrol)
    bool movingRight;        // Direction flag: true = moving right, false = moving left
    bool isActive;           // Whether the enemy is still active (on screen)
    float shootTimer;        // Timer for shooting bullets downward
    float shootInterval;     // Time between shots (in seconds)
    float fixedY;            // Fixed Y position (enemies don't fall)
    EnemyBulletManager* bulletManager;  // Pointer to bullet manager for shooting
    float speedMultiplier;   // Speed multiplier for difficulty scaling
    bool isZigZag;           // Whether enemy uses zigzag movement
    float initialY;         // Center line for zigzag wave movement
    float timeAlive;         // Time alive for sine wave calculation

public:
    // Constructor - spawns enemy at specified Y position with random X
    // Takes fixedY parameter to keep enemy at specific height
    // Takes zigzag parameter to enable zigzag movement pattern
    BasicEnemy(float fixedYPosition, bool zigzag = false);
    
    // Destructor
    ~BasicEnemy();

    // Override pure virtual update function from GameObject
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;
    
    // Set bullet manager pointer (called by EnemyManager)
    void setBulletManager(EnemyBulletManager* mgr);
    
    // Set speed multiplier (for difficulty scaling)
    void setSpeedMultiplier(float multiplier);
    
    // Set shoot interval (for derived classes like AdvancedEnemy)
    void setShootInterval(float interval);

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;
    
    // Getter function - check if enemy is active
    bool getIsActive() const;
    
    // Override shouldBeRemoved to include inactive check
    bool shouldBeRemoved() const override;
};

// ============================================================================
// ADVANCED ENEMY - Derived Class from BasicEnemy
// Demonstrates: Multilevel Inheritance (AdvancedEnemy : BasicEnemy : Enemy : GameObject)
// ============================================================================

class AdvancedEnemy : public BasicEnemy
{
private:
    // Additional private members for advanced behavior
    float chargeTimer;        // Timer for charge attack
    float chargeInterval;      // Time between charge attacks
    bool isCharging;           // Whether enemy is currently charging
    float chargeSpeed;         // Speed multiplier during charge

public:
    // Constructor - spawns advanced enemy at specified Y position
    // Calls BasicEnemy constructor with zigzag enabled
    AdvancedEnemy(float fixedYPosition);
    
    // Destructor
    ~AdvancedEnemy();

    // Override update function to add charge attack behavior
    // Demonstrates: Multilevel Inheritance - Overriding Methods from Parent Class
    void update(float deltaTime) override;

    // Override draw function to add visual effect during charge
    // Demonstrates: Multilevel Inheritance - Overriding Methods from Parent Class
    void draw(sf::RenderWindow& window) const override;
    
    // Getter function - check if enemy is charging
    bool getIsCharging() const;
};

// ============================================================================
// BOSS ENEMY - Derived Class from Enemy
// Demonstrates: Single Inheritance, Polymorphism, Boss Mechanics
// ============================================================================

// Forward declaration for EnemyBulletManager
class EnemyBulletManager;

class BossEnemy : public Enemy
{
private:
    // Private members - encapsulation
    float shootTimer;        // Timer for shooting bullets
    float speedX;            // Horizontal movement speed (left/right patrol)
    bool movingRight;        // Direction flag: true = moving right, false = moving left
    EnemyBulletManager* bulletManager;  // Pointer to bullet manager for shooting

public:
    // Constructor - spawns boss at top of screen
    BossEnemy();
    
    // Destructor
    ~BossEnemy();

    // Override pure virtual update function from GameObject
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;
    
    // Set bullet manager pointer (called by EnemyManager)
    void setBulletManager(EnemyBulletManager* mgr);

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;
    
    // Override shouldBeRemoved to only check if dead (boss doesn't have isActive flag)
    bool shouldBeRemoved() const override;
};

// ============================================================================
// ENEMY MANAGER - Manages Dynamic Array of Enemies
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

class EnemyManager
{
private:
    // Dynamic array of Enemy pointers
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    Enemy** enemies;         // Pointer to array of pointers
    int capacity;            // Maximum number of enemies allowed
    int count;               // Current number of active enemies
    float spawnTimer;        // Timer for spawning new enemies
    float spawnInterval;     // Time between enemy spawns (in seconds)

public:
    // Constructor - initializes dynamic array
    EnemyManager(int maxEnemies = 50);
    
    // Destructor - cleans up all enemies and array
    ~EnemyManager();

    // Spawn a new enemy
    void spawnEnemy(bool zigzag = false);
    
    // Spawn an advanced enemy (demonstrates multilevel inheritance)
    void spawnAdvancedEnemy(float fixedYPosition);
    
    // Spawn a boss enemy
    void spawnBoss();
    
    // Update all active enemies
    // Takes EnemyBulletManager pointer to pass to enemies for shooting
    // Uses "Swap and Pop" logic to remove inactive/dead enemies
    // (EnemyBulletManager is forward declared before BasicEnemy)
    void update(float deltaTime, EnemyBulletManager* bulletMgr);

    // Draw all active enemies
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all enemies
    void cleanup();
    
    // Getter function - returns current enemy count
    int getCount() const;
    
    // Getter function - returns number of currently alive enemies
    int getActiveCount() const { return count; }
    
    // Check collision with bullets (for future implementation)
    // Returns pointer to enemy if collision detected, nullptr otherwise
    Enemy* checkCollision(float x, float y, float radius);
    
    // Getter function - returns pointer to enemies array (for collision detection)
    // Returns nullptr if count is 0, otherwise returns the enemies array
    // WARNING: This exposes internal array - use with caution!
    Enemy** getEnemies() const;
    
    // Reset function - clears all enemies (for game restart)
    void reset();
    
    // Spawn enemy at specific Y position (for Level 1 fixed rows)
    void spawnEnemyAtY(float yPosition);
    
    // Spawn enemy at specific X and Y position (for Level 1 fixed positions)
    void spawnEnemyAtPosition(float xPosition, float yPosition, float speedMultiplier = 1.0f, bool zigzag = false);
};

// ============================================================================
// ENEMY BULLET MANAGER - Manages Dynamic Array of Enemy Bullets
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

// Forward declaration
class Projectile;

class EnemyBulletManager
{
private:
    // Dynamic array of Projectile pointers (reusing Projectile class)
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    Projectile** enemyBullets;  // Pointer to array of pointers
    int capacity;               // Maximum number of bullets allowed
    int count;                   // Current number of active bullets

public:
    // Constructor - initializes dynamic array
    EnemyBulletManager(int maxBullets = 100);
    
    // Destructor - cleans up all bullets and array
    ~EnemyBulletManager();

    // Spawn a new enemy bullet at specified position (moves DOWN)
    void spawnBullet(float x, float y);

    // Update all active bullets (moves them downward)
    // Uses "Swap and Pop" logic to remove inactive bullets
    void update(float deltaTime);

    // Draw all active bullets (colored RED)
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all bullets
    void cleanup();
    
    // Getter function - returns current bullet count
    int getCount() const;
    
    // Getter function - returns pointer to bullets array (for collision detection)
    // WARNING: This exposes internal array - use with caution!
    Projectile** getBullets() const;
    
    // Reset function - clears all bullets (for game restart)
    void reset();
};

// ============================================================================
// ASTEROID - Derived Class from GameObject
// Demonstrates: Single Inheritance, Polymorphism
// ============================================================================

class Asteroid : public GameObject
{
private:
    // Private members - encapsulation
    float fallSpeed;          // Speed at which asteroid falls downward
    float rotationSpeed;      // Speed of rotation (degrees per second)
    float currentRotation;   // Current rotation angle
    bool isActive;            // Whether the asteroid is still active (on screen)
    float speedMultiplier;    // Speed multiplier for difficulty scaling

public:
    // Constructor - spawns asteroid at random X position, above screen
    Asteroid();
    
    // Destructor
    ~Asteroid();

    // Override pure virtual update function
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;
    
    // Set speed multiplier (for difficulty scaling)
    void setSpeedMultiplier(float multiplier);

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;
    
    // Getter function - check if asteroid is active
    bool getIsActive() const;
    
    // Deactivate asteroid (when destroyed or off-screen)
    void deactivate();
};

// ============================================================================
// ASTEROID MANAGER - Manages Dynamic Array of Asteroids
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

class AsteroidManager
{
private:
    // Dynamic array of Asteroid pointers
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    Asteroid** asteroids;     // Pointer to array of pointers
    int capacity;             // Maximum number of asteroids allowed
    int count;                // Current number of active asteroids
    float spawnTimer;         // Timer for spawning new asteroids
    float spawnInterval;      // Time between asteroid spawns (in seconds)
    float currentSpeedMultiplier;  // Current speed multiplier for new asteroids

public:
    // Constructor - initializes dynamic array
    AsteroidManager(int maxAsteroids = 20);
    
    // Destructor - cleans up all asteroids and array
    ~AsteroidManager();

    // Spawn a new asteroid at random X position, above screen
    void spawnAsteroid();

    // Update all active asteroids
    // Uses "Swap and Pop" logic to remove inactive asteroids
    void update(float deltaTime);

    // Draw all active asteroids
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all asteroids
    void cleanup();
    
    // Getter function - returns current asteroid count
    int getCount() const;
    
    // Getter function - returns pointer to asteroids array (for collision detection)
    // WARNING: This exposes internal array - use with caution!
    Asteroid** getAsteroids() const;
    
    // Reset function - clears all asteroids (for game restart)
    void reset();
    
    // Set speed multiplier for all active asteroids (for difficulty scaling)
    void setSpeedMultiplierForAll(float multiplier);
    
    // Set spawn interval (for difficulty scaling)
    void setSpawnInterval(float interval);
};

// ============================================================================
// POWER-UP - Derived Class from GameObject
// Demonstrates: Single Inheritance, Polymorphism
// ============================================================================

class PowerUp : public GameObject
{
public:
    // Power-up type constants (public so they can be accessed by Spaceship::operator+=)
    static const int TYPE_DOUBLE = 0;    // Double bullets power-up
    static const int TYPE_RESTORE = 1;   // Life restore power-up
    static const int TYPE_SPEED = 2;     // Bullet speed boost power-up (renamed from RAPID)

private:
    // Private members - encapsulation
    int powerUpType;         // Type of power-up: 0 = DOUBLE, 1 = RESTORE, 2 = SPEED
    float fallSpeed;         // Speed at which power-up falls downward
    bool isActive;           // Whether the power-up is still active (on screen)

public:
    // Constructor - spawns power-up at specified position with random type
    PowerUp(float spawnX, float spawnY, int type);
    
    // Destructor
    ~PowerUp();

    // Override pure virtual update function
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;
    
    // Getter function - check if power-up is active
    bool getIsActive() const;
    
    // Getter function - returns power-up type
    int getType() const;
    
    // Deactivate power-up (when collected or off-screen)
    void deactivate();
};

// ============================================================================
// POWER-UP MANAGER - Manages Dynamic Array of Power-Ups
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

class PowerUpManager
{
private:
    // Dynamic array of PowerUp pointers
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    PowerUp** powerUps;      // Pointer to array of pointers
    int capacity;            // Maximum number of power-ups allowed
    int count;               // Current number of active power-ups

public:
    // Constructor - initializes dynamic array
    PowerUpManager(int maxPowerUps = 20);
    
    // Destructor - cleans up all power-ups and array
    ~PowerUpManager();

    // Spawn a new power-up at specified position with random type
    void spawnPowerUp(float x, float y);

    // Update all active power-ups
    // Uses "Swap and Pop" logic to remove inactive power-ups
    void update(float deltaTime);

    // Draw all active power-ups
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all power-ups
    void cleanup();
    
    // Getter function - returns current power-up count
    int getCount() const;
    
    // Getter function - returns pointer to power-ups array (for collision detection)
    // WARNING: This exposes internal array - use with caution!
    PowerUp** getPowerUps() const;
    
    // Reset function - clears all power-ups (for game restart)
    void reset();
};

// ============================================================================
// SPACE GEM - Derived Class from GameObject
// Demonstrates: Single Inheritance, Polymorphism, Operator Overloading
// ============================================================================

class SpaceGem : public GameObject
{
private:
    // Private members - encapsulation
    int value;              // Value of the gem (points awarded)
    float fallSpeed;        // Speed at which gem falls downward
    bool isActive;          // Whether the gem is still active (on screen)

public:
    // Constructor - spawns gem at specified position with value
    SpaceGem(float spawnX, float spawnY, int gemValue = 50);
    
    // Constructor for operator+ (creates gem with combined value)
    SpaceGem(int gemValue);
    
    // Destructor
    ~SpaceGem();

    // Override pure virtual update function
    // Demonstrates: Polymorphism (dynamic binding through virtual functions)
    void update(float deltaTime) override;

    // Override pure virtual draw function
    // Demonstrates: Const Correctness
    void draw(sf::RenderWindow& window) const override;
    
    // Getter function - check if gem is active
    bool getIsActive() const;
    
    // Getter function - returns gem value
    int getValue() const;
    
    // Deactivate gem (when collected or off-screen)
    void deactivate();
    
    // Operator overloading - add two gems together
    // Demonstrates: Operator Overloading
    // Returns a new SpaceGem with combined value
    SpaceGem operator+(const SpaceGem& other) const;
};

// ============================================================================
// GEM MANAGER - Manages Dynamic Array of Gems
// Demonstrates: Dynamic Memory Management, Composition, No STL Containers
// ============================================================================

class GemManager
{
private:
    // Dynamic array of SpaceGem pointers
    // Demonstrates: Dynamic Memory & Pointers (no std::vector)
    SpaceGem** gems;        // Pointer to array of pointers
    int capacity;           // Maximum number of gems allowed
    int count;             // Current number of active gems

public:
    // Constructor - initializes dynamic array
    GemManager(int maxGems = 20);
    
    // Destructor - cleans up all gems and array
    ~GemManager();

    // Spawn a new gem at specified position with random value
    void spawnGem(float x, float y);

    // Update all active gems
    // Uses "Swap and Pop" logic to remove inactive gems
    void update(float deltaTime);

    // Draw all active gems
    void draw(sf::RenderWindow& window) const;
    
    // Cleanup function - removes all gems
    void cleanup();
    
    // Getter function - returns current gem count
    int getCount() const;
    
    // Getter function - returns pointer to gems array (for collision detection)
    // WARNING: This exposes internal array - use with caution!
    SpaceGem** getGems() const;
    
    // Reset function - clears all gems (for game restart)
    void reset();
    
    // Copy constructor - creates a deep copy of another GemManager
    // Demonstrates: Deep Copy Constructor
    GemManager(const GemManager& other);
};

// ============================================================================
// FILE EXCEPTION - Custom Exception Class
// Demonstrates: Exception Handling, Inheritance from std::exception
// ============================================================================

class FileException : public std::exception
{
private:
    std::string errorMessage;

public:
    // Constructor - takes error message
    FileException(const std::string& message) : errorMessage(message) {}
    
    // Override what() method to return error message
    const char* what() const noexcept override
    {
        return errorMessage.c_str();
    }
};

// ============================================================================
// SCORE ENTRY STRUCTURE
// Demonstrates: Struct Definition, Friend Functions
// ============================================================================

struct ScoreEntry
{
    std::string name;   // Player name
    int score;          // Player score
    float time;         // Game time in seconds
    
    // Default constructor to initialize members
    ScoreEntry() : name(""), score(0), time(0.0f) {}
    
    // Friend function for output stream operator
    // Demonstrates: Friend Functions
    friend std::ostream& operator<<(std::ostream& os, const ScoreEntry& entry);
};

// ============================================================================
// SCORE MANAGER - Manages High Scores with File Handling
// Demonstrates: File I/O, Exception Handling, Sorting Algorithms, Fixed Arrays
// ============================================================================

class ScoreManager
{
private:
    // Fixed array of score entries (size 51 allows temporary addition before sorting)
    // Demonstrates: Fixed Arrays (No STL containers)
    ScoreEntry topScores[51];
    int numScores;              // Current count of scores (max 50)
    const std::string FILE_NAME; // File name for saving/loading scores
    
    // Private method to sort scores in descending order
    // Demonstrates: Manual Sorting Algorithm (Bubble Sort)
    void sortScores();

public:
    // Constructor - initializes score manager and loads scores from file
    ScoreManager();
    
    // Destructor - saves scores to file
    ~ScoreManager();
    
    // Load scores from file
    // Throws FileException if file cannot be opened or read
    // Demonstrates: File I/O, Exception Handling
    void loadScores();
    
    // Save scores to file
    // Throws FileException if file cannot be opened or written
    // Demonstrates: File I/O, Exception Handling
    void saveScores();
    
    // Add a new score entry
    // Automatically sorts and maintains top 50 scores
    // Demonstrates: Array Manipulation, Sorting
    void addScore(const std::string& name, int score, float time);
    
    // Getter function - returns pointer to scores array
    ScoreEntry* getScores() { return topScores; }
    
    // Getter function - returns current number of scores
    int getNumScores() const { return numScores; }
};

// ============================================================================
// SOUND MANAGER - Handles Music and Sound Effects
// Demonstrates: Audio Management, Resource Loading
// ============================================================================

class SoundManager
{
private:
    sf::Music menuMusic, level1Music, level2Music, level3Music;
    bool menuMusicLoaded, level1MusicLoaded, level2MusicLoaded, level3MusicLoaded;

    sf::SoundBuffer laserBuffer, lifeLoseBuffer, playerDieBuffer, collectBuffer, enemyDieBuffer;
    sf::Sound laserSound, lifeLoseSound, playerDieSound, collectSound, enemyDieSound;

public:
    SoundManager();
    ~SoundManager();

    void updateMusic(int gameState, int currentLevel);
    void stopAllMusic();

    void playShoot();       // Plays player_laser.ogg
    void playLifeLost();    // Plays life_lose.ogg
    void playPlayerDeath(); // Plays player_dies.wav
    void playCollect();     // Plays item_collected.wav
    void playEnemyDeath();  // Plays enemy_dead.wav
};

#endif // GALAXY_WARS_H

