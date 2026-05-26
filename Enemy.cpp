#include "Enemy.hpp"
#include <cmath>
#include <algorithm> // для std::max

Enemy::Enemy(float startX, float startY) {
    shape.setRadius(15.f);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition({ startX, startY });
    shape.setOrigin({ 15.f, 15.f });

    maxHp = 100.f;
    hp = maxHp;
    speed = 2.f;
    currentWaypoint = 0;

    // Налаштування фону шкали здоров'я (червоний)
    hpBarBackground.setSize({ 30.f, 5.f });
    hpBarBackground.setFillColor(sf::Color::Red);
    hpBarBackground.setOrigin({ 15.f, 2.5f });

    // Налаштування самої шкали здоров'я (зелений)
    hpBarForeground.setSize({ 30.f, 5.f });
    hpBarForeground.setFillColor(sf::Color::Green);
    hpBarForeground.setOrigin({ 15.f, 2.5f });
}

void Enemy::update(const std::vector<sf::Vector2f>& path) {
    if (currentWaypoint < path.size()) {
        sf::Vector2f target = path[currentWaypoint];
        sf::Vector2f pos = shape.getPosition();

        float dx = target.x - pos.x;
        float dy = target.y - pos.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance < speed) {
            currentWaypoint++;
        }
        else {
            shape.move({ (dx / distance) * speed, (dy / distance) * speed });
        }
    }

    // Оновлюємо позицію шкали здоров'я над ворогом
    sf::Vector2f hpPos = { shape.getPosition().x, shape.getPosition().y - 22.f };
    hpBarBackground.setPosition(hpPos);
    hpBarForeground.setPosition(hpPos);

    // Змінюємо ширину зеленої смужки відносно залишку здоров'я
    float hpPercent = std::max(0.f, hp / maxHp);
    hpBarForeground.setSize({ 30.f * hpPercent, 5.f });
}