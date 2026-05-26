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
    bool isGameLost; // Нова змінна для відстеження програшу

    sf::Font font;

    // Елементи інтерфейсу кнопки
    sf::RectangleShape restartButton;

    void processEvents();
    void update();
    void render();
    void restartGame(); // Метод для скидання гри

public:
    Game();
    void run();
};