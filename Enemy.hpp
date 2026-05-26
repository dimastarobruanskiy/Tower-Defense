#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Enemy {
public:
    sf::CircleShape shape;
    sf::RectangleShape hpBarBackground; // Червоний фон
    sf::RectangleShape hpBarForeground; // Зелена смужка
    float maxHp;
    float hp;
    float speed;
    int currentWaypoint;

    Enemy(float startX, float startY);
    void update(const std::vector<sf::Vector2f>& path);
};