#include "Tower.hpp"
#include <cmath>

Tower::Tower(float x, float y) {
    shape.setSize({ 40.f, 40.f });
    shape.setFillColor(sf::Color::Blue);
    shape.setPosition({ x, y });
    shape.setOrigin({ 20.f, 20.f });
    range = 150.f;
    damage = 25.f;
    fireRate = 1.0f;
}

void Tower::update(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles) {
    if (fireTimer.getElapsedTime().asSeconds() < fireRate) return;

    for (auto& enemy : enemies) {
        sf::Vector2f tPos = shape.getPosition();
        sf::Vector2f ePos = enemy.shape.getPosition();

        float distance = std::sqrt(std::pow(ePos.x - tPos.x, 2) + std::pow(ePos.y - tPos.y, 2));

        if (distance <= range) {
            enemy.hp -= damage;
            fireTimer.restart();

            // Створюємо снаряд, який летить до ворога
            projectiles.push_back(Projectile(tPos, ePos));
            break;
        }
    }
}