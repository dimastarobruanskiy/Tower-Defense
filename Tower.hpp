#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.hpp"
#include "Projectile.hpp" // Підключаємо снаряди

class Tower {
public:
    sf::RectangleShape shape;
    float range;
    float damage;
    sf::Clock fireTimer;
    float fireRate;

    Tower(float x, float y);
    // Тепер вежа приймає ще й вектор снарядів, щоб створювати їх
    void update(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles);
};