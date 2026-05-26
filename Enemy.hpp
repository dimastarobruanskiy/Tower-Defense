#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Enemy {
public:
    // ЗАМІНА: замість CircleShape використовуємо Sprite
    sf::Sprite sprite;

    sf::RectangleShape hpBarBackground;
    sf::RectangleShape hpBarForeground;
    float maxHp;
    float hp;
    float speed;
    int currentWaypoint;

    // Конструктор тепер приймає посилання на текстуру
    Enemy(float startX, float startY, const sf::Texture& texture);
    void update(const std::vector<sf::Vector2f>& path);
};