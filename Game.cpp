#include "Game.hpp"
#include <algorithm>
#include <iostream>

Game::Game() : window(sf::VideoMode({ 800, 600 }), "Tower Defense Prototype") {
    window.setFramerateLimit(60);
    path = { {0.f, 300.f}, {200.f, 300.f}, {200.f, 100.f}, {600.f, 100.f}, {600.f, 500.f}, {800.f, 500.f} };

    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "Помилка: не вдалося завантажити шрифт arial.ttf!" << std::endl;
    }

    // Налаштування кнопки перезапуску
    restartButton.setSize({ 260.f, 60.f });
    restartButton.setFillColor(sf::Color(200, 50, 50)); // Червонувата кнопка
    restartButton.setOrigin({ 130.f, 30.f });              // Центруємо origin кнопки
    restartButton.setPosition({ 400.f, 420.f });           // Розміщуємо трохи нижче центру екрана

    // Запускаємо початкову ініціалізацію змінних
    restartGame();
}

void Game::restartGame() {
    // Очищаємо всі ігрові об'єкти
    enemies.clear();
    towers.clear();
    projectiles.clear();

    // Скидаємо лічильники та стани
    enemiesSpawned = 0;
    totalEnemies = 20;
    isGameWon = false;
    isGameLost = false;

    // Перезапускаємо таймер спавну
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

                // Якщо гра завершена (виграш або програш), перевіряємо клік по кнопці
                if (isGameWon || isGameLost) {
                    if (restartButton.getGlobalBounds().contains(mousePos)) {
                        restartGame();
                    }
                }
                // Якщо гра ще триває — ставимо вежу
                else {
                    towers.push_back(Tower(mousePos.x, mousePos.y));
                }
            }
        }
    }
}

void Game::update() {
    // Якщо гра вже завершилась — зупиняємо оновлення логіки
    if (isGameWon || isGameLost) return;

    // Спавн ворогів
    if (spawnTimer.getElapsedTime().asSeconds() > 1.5f && enemiesSpawned < totalEnemies) {
        enemies.push_back(Enemy(path[0].x, path[0].y));
        enemiesSpawned++;
        spawnTimer.restart();
    }

    for (auto& enemy : enemies) {
        enemy.update(path);

        // ПЕРЕВІРКА НА ПРОГРАШ: якщо ворог дійшов до кінцевої точки маршруту
        if (enemy.currentWaypoint >= path.size()) {
            isGameLost = true;
            return; // Одразу виходимо, гру закінчено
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

    // Перевірка на виграш
    if (enemiesSpawned == totalEnemies && enemies.empty()) {
        isGameWon = true;
    }
}

void Game::render() {
    window.clear(sf::Color(50, 150, 50));

    for (auto& tower : towers) {
        window.draw(tower.shape);
    }

    for (auto& enemy : enemies) {
        window.draw(enemy.shape);
        window.draw(enemy.hpBarBackground);
        window.draw(enemy.hpBarForeground);
    }

    for (auto& proj : projectiles) {
        window.draw(proj.shape);
    }

    // ЕКРАН КІНЦЯ ГРИ (Виграш або Програш)
    if (isGameWon || isGameLost) {
        // 1. Малюємо головний текст стану
        sf::Text endText(font, isGameWon ? L"Ви виграли!" : L"Ви програли!");
        endText.setCharacterSize(60);
        endText.setFillColor(sf::Color::White);

        sf::FloatRect textRect = endText.getLocalBounds();
        endText.setOrigin({ textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f });
        endText.setPosition({ 400.f, 250.f }); // Трохи вище центру екрана

        window.draw(endText);

        // 2. Малюємо кнопку перезапуску
        window.draw(restartButton);

        // 3. Малюємо текст на кнопці
        sf::Text buttonText(font, L"Спробувати ще раз");
        buttonText.setCharacterSize(22);
        buttonText.setFillColor(sf::Color::White);

        sf::FloatRect btnTxtRect = buttonText.getLocalBounds();
        buttonText.setOrigin({ btnTxtRect.position.x + btnTxtRect.size.x / 2.0f, btnTxtRect.position.y + btnTxtRect.size.y / 2.0f });
        buttonText.setPosition(restartButton.getPosition()); // Точно по центру кнопки

        window.draw(buttonText);
    }

    window.display();
}