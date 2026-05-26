#pragma once
#include <SFML/Graphics.hpp>

class Projectile {
public:
    sf::CircleShape shape;
    sf::Vector2f target;
    float speed;
    bool isActive;

    Projectile(sf::Vector2f startPos, sf::Vector2f targetPos);
    void update();
};