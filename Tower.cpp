#include "Tower.hpp"
#include <cmath>

Tower::Tower(float x, float y, const sf::Texture& texture) : sprite(texture) {
    // Центруємо origin спрайту вежі
    sf::Vector2u texSize = texture.getSize();
    sprite.setOrigin({ texSize.x / 2.0f, texSize.y / 2.0f });
    sprite.setPosition({ x, y });

    // ДОДАНО: Трошки зменшуємо башню відносно оригінального розміру текстури
    // Спробуйте значення від 0.5f до 1.0f
    sprite.setScale({ 0.5f, 0.5f });

    range = 150.f;
    damage = 25.f;
    fireRate = 1.0f;
}

void Tower::update(std::vector<Enemy>& enemies, std::vector<Projectile>& projectiles) {
    if (fireTimer.getElapsedTime().asSeconds() < fireRate) return;

    for (auto& enemy : enemies) {
        // Використовуємо позиції спрайтів
        sf::Vector2f tPos = sprite.getPosition();
        sf::Vector2f ePos = enemy.sprite.getPosition();

        float distance = std::sqrt(std::pow(ePos.x - tPos.x, 2) + std::pow(ePos.y - tPos.y, 2));

        if (distance <= range) {
            enemy.hp -= damage;
            fireTimer.restart();

            projectiles.push_back(Projectile(tPos, ePos));
            break;
        }
    }
}