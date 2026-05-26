#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.hpp"
#include "Tower.hpp"
#include "Projectile.hpp"

class Game {
private:

    sf::RenderWindow window;
    std::vector<sf::Vector2f> path;
    std::vector<Enemy> enemies;
    std::vector<Tower> towers;
    std::vector<Projectile> projectiles;
    sf::Clock spawnTimer;

    int enemiesSpawned;
    int totalEnemies;
    bool isGameWon;
    bool isGameLost;

    sf::Font font;
    sf::RectangleShape restartButton;

    // НОВЕ: Менеджер текстур
    sf::Texture grassTexture;
    sf::Texture pathTexture;
    sf::Texture towerTexture;
    sf::Texture enemyTexture;

    // НОВЕ: Спрайти для фону та стежки
    sf::Sprite grassSprite;
    sf::Sprite pathSprite;

    // Розмір однієї клітинки сітки
    const float tileSize = 40.0f;

    void processEvents();
    void update();
    void render();
    void restartGame();

    // Допоміжна функція для малювання фону
    void renderBackground();

public:
    Game();
    void run();
};