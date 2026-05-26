#include "Game.hpp"
#include <algorithm>
#include <iostream>

// ВИПРАВЛЕНО: Додано ініціалізацію спрайтів текстурами у списку ініціалізації
Game::Game() :
    window(sf::VideoMode({ 800, 600 }), "Tower Defense Visual Update"),
    grassSprite(grassTexture),
    pathSprite(pathTexture)
{
    window.setFramerateLimit(60);

    // Наш старий маршрут (точки поворотів)
    path = { {0.f, 300.f}, {200.f, 300.f}, {200.f, 100.f}, {600.f, 100.f}, {600.f, 500.f}, {800.f, 500.f} };

    // 1. ЗАВАНТАЖЕННЯ АСЕТІВ
    if (!font.openFromFile("arial.ttf") ||
        !grassTexture.loadFromFile("grass.png") ||
        !pathTexture.loadFromFile("path.png") ||
        !towerTexture.loadFromFile("tower.png") ||
        !enemyTexture.loadFromFile("enemy.png"))
    {
        std::cerr << "Помилка: не вдалося завантажити один з файлів (шрифт або картинки)!" << std::endl;
        // У реальному проєкті краще закрити програму, якщо асети не завантажились
    }

    // 2. Налаштування текстур фону (вмикаємо повторення для зациклення)
    grassTexture.setRepeated(true);
    pathTexture.setRepeated(true); // якщо картинка стежки теж безшовна

    // Налаштування UI (без змін)
    restartButton.setSize({ 260.f, 60.f });
    restartButton.setFillColor(sf::Color(150, 0, 0, 200)); // Напівпрозорий червоний
    restartButton.setOrigin({ 130.f, 30.f });
    restartButton.setPosition({ 400.f, 420.f });

    restartGame();
}

void Game::restartGame() {
    enemies.clear();
    towers.clear();
    projectiles.clear();
    enemiesSpawned = 0;
    totalEnemies = 20; // Можна збільшити складність
    isGameWon = false;
    isGameLost = false;
    spawnTimer.restart();
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePressed->button == sf::Mouse::Button::Left) {
                sf::Vector2f mousePos(static_cast<float>(mousePressed->position.x), static_cast<float>(mousePressed->position.y));

                if (isGameWon || isGameLost) {
                    if (restartButton.getGlobalBounds().contains(mousePos)) {
                        restartGame();
                    }
                }
                else {
                    // Передаємо текстуру вежі
                    towers.push_back(Tower(mousePos.x, mousePos.y, towerTexture));
                }
            }
        }
    }
}

void Game::update() {
    if (isGameWon || isGameLost) return;

    if (spawnTimer.getElapsedTime().asSeconds() > 1.0f && enemiesSpawned < totalEnemies) {
        // Передаємо текстуру ворога
        enemies.push_back(Enemy(path[0].x, path[0].y, enemyTexture));
        enemiesSpawned++;
        spawnTimer.restart();
    }

    for (auto& enemy : enemies) {
        enemy.update(path);
        // Перевірка на поразку (беремо позицію спрайту)
        if (enemy.sprite.getPosition().x >= 800.f) {
            isGameLost = true;
            return;
        }
    }

    for (auto& tower : towers) {
        tower.update(enemies, projectiles);
    }

    for (auto& proj : projectiles) {
        proj.update();
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) { return e.hp <= 0; }), enemies.end());

    projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
        [](const Projectile& p) { return !p.isActive; }), projectiles.end());

    if (enemiesSpawned == totalEnemies && enemies.empty()) {
        isGameWon = true;
    }
}

// НОВА допоміжна функція для малювання мапи
void Game::renderBackground() {
    // 1. Замощуємо весь екран травою
    // ВИПРАВЛЕНО: Додано подвійні фігурні дужки {{x, y}, {w, h}} для SFML 3
    grassSprite.setTextureRect({ {0, 0}, {800, 600} });
    window.draw(grassSprite);

    // 2. Малюємо стежку
    // Алгоритм спрощений: малюємо прямі лінії між точками path за допомогою спрайту стежки
    for (size_t i = 0; i < path.size() - 1; ++i) {
        sf::Vector2f start = path[i];
        sf::Vector2f end = path[i + 1];

        // Визначаємо, горизонтальна лінія чи вертикальна
        if (start.y == end.y) { // Горизонтальна
            float minX = std::min(start.x, end.x);
            float width = std::abs(end.x - start.x);
            // ВИПРАВЛЕНО: Додано подвійні фігурні дужки
            pathSprite.setTextureRect({ {0, 0}, {static_cast<int>(width), static_cast<int>(tileSize)} });
            pathSprite.setOrigin({ 0, tileSize / 2.0f }); // Origin зліва по центру
            pathSprite.setPosition({ minX, start.y });
            window.draw(pathSprite);
        }
        else if (start.x == end.x) { // Вертикальна
            float minY = std::min(start.y, end.y);
            float height = std::abs(end.y - start.y);
            // ВИПРАВЛЕНО: Додано подвійні фігурні дужки
            pathSprite.setTextureRect({ {0, 0}, {static_cast<int>(tileSize), static_cast<int>(height)} });
            pathSprite.setOrigin({ tileSize / 2.0f, 0 }); // Origin зверху по центру
            pathSprite.setPosition({ start.x, minY });
            window.draw(pathSprite);
        }
    }
}

void Game::render() {
    window.clear(); // Фон тепер малює renderBackground

    // Спочатку малюємо фон і стежку
    renderBackground();

    // Потім усе інше поверх них
    for (auto& tower : towers) {
        window.draw(tower.sprite);
    }

    for (auto& enemy : enemies) {
        window.draw(enemy.sprite);
        window.draw(enemy.hpBarBackground);
        window.draw(enemy.hpBarForeground);
    }

    for (auto& proj : projectiles) {
        window.draw(proj.shape); // Снаряди поки залишаємо жовтими колами
    }

    if (isGameWon || isGameLost) {
        sf::Text endText(font, isGameWon ? L"Ви виграли!" : L"Базу знищено!");
        endText.setCharacterSize(60);
        endText.setFillColor(sf::Color::White);
        endText.setOutlineColor(sf::Color::Black); // Додамо обводку для читаємості на траві
        endText.setOutlineThickness(2.f);

        sf::FloatRect textRect = endText.getLocalBounds();
        endText.setOrigin({ textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f });
        endText.setPosition({ 400.f, 250.f });

        window.draw(endText);
        window.draw(restartButton);

        sf::Text buttonText(font, L"Спробувати ще раз");
        buttonText.setCharacterSize(22);
        buttonText.setFillColor(sf::Color::White);

        sf::FloatRect btnTxtRect = buttonText.getLocalBounds();
        buttonText.setOrigin({ btnTxtRect.position.x + btnTxtRect.size.x / 2.0f, btnTxtRect.position.y + btnTxtRect.size.y / 2.0f });
        buttonText.setPosition(restartButton.getPosition());

        window.draw(buttonText);
    }

    window.display();
}