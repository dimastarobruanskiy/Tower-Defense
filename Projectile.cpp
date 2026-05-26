#include "Projectile.hpp"
#include <cmath>

Projectile::Projectile(sf::Vector2f startPos, sf::Vector2f targetPos) {
    shape.setRadius(4.f);
    shape.setFillColor(sf::Color::Yellow);
    shape.setPosition(startPos);
    shape.setOrigin({ 4.f, 4.f });
    target = targetPos;
    speed = 12.f; // Ўвидк≥сть польоту снар€да
    isActive = true;
}

void Projectile::update() {
    if (!isActive) return;

    sf::Vector2f pos = shape.getPosition();
    float dx = target.x - pos.x;
    float dy = target.y - pos.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    // якщо снар€д дос€г ц≥л≥ (або дуже близько), деактивуЇмо його
    if (distance < speed) {
        isActive = false;
    }
    else {
        shape.move({ (dx / distance) * speed, (dy / distance) * speed });
    }
}