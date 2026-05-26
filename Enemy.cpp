#include "Enemy.hpp"
#include <cmath>
#include <algorithm>

// Ініціалізуємо спрайт текстурою
Enemy::Enemy(float startX, float startY, const sf::Texture& texture) : sprite(texture) {

    // Отримуємо розмір текстури, щоб правильно відцентрувати origin
    sf::Vector2u texSize = texture.getSize();
    sprite.setOrigin({ texSize.x / 2.0f, texSize.y / 2.0f });
    sprite.setPosition({ startX, startY });

    // ДОДАНО: Сильно зменшуємо спрайт (20% від оригінального розміру)
    sprite.setScale({ 0.2f, 0.2f });

    maxHp = 100.f;
    hp = maxHp;
    speed = 2.0f;
    currentWaypoint = 0;

    // Шкала здоров'я залишається, але підкоригуємо розмір під спрайт
    hpBarBackground.setSize({ 30.f, 4.f });
    hpBarBackground.setFillColor(sf::Color(100, 0, 0)); // Темно-червоний
    hpBarBackground.setOrigin({ 15.f, 2.0f });

    hpBarForeground.setSize({ 30.f, 4.f });
    hpBarForeground.setFillColor(sf::Color(0, 255, 0)); // Яскраво-зелений
    hpBarForeground.setOrigin({ 15.f, 2.0f });
}

void Enemy::update(const std::vector<sf::Vector2f>& path) {
    if (currentWaypoint < path.size()) {
        sf::Vector2f target = path[currentWaypoint];
        // Беремо позицію спрайту
        sf::Vector2f pos = sprite.getPosition();

        float dx = target.x - pos.x;
        float dy = target.y - pos.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance < speed) {
            currentWaypoint++;
        }
        else {
            // Рухаємо спрайт
            sprite.move({ (dx / distance) * speed, (dy / distance) * speed });

            // ДОДАТКОВО: Повертаємо спрайт обличчям за напрямком руху
            float angle = std::atan2(dy, dx) * 180.f / 3.14159f;
            sprite.setRotation(sf::degrees(angle));
        }
    }

    // Оновлюємо позицію шкали здоров'я над спрайтом (трохи вище)
    sf::Vector2f hpPos = { sprite.getPosition().x, sprite.getPosition().y - 25.f };
    hpBarBackground.setPosition(hpPos);
    hpBarForeground.setPosition(hpPos);

    float hpPercent = std::max(0.f, hp / maxHp);
    hpBarForeground.setSize({ 30.f * hpPercent, 4.f });
}