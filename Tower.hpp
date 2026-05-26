#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.hpp"
#include "Projectile.hpp"

class Tower {
public:
    // ЗАМІНА: RectangleShape -> Sprite
    sf::Sprite sprite;
    float range;
    float damage;
    sf::Clock fireTimer;
    float fireRate;

    // Конструктор приймає текстуру
    Tower(float x, float y, const sf::Texture& texture);
    void update(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles);
};