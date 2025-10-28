#include <SFML/Graphics.hpp>
#include <iostream>

sf::Texture spritesheet;
sf::Sprite invader;
float speed = 200.0f;

bool init() {
    if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
        std::cerr << "Failed to load spritesheet!" << std::endl;
        return false;
    }

    invader.setTexture(spritesheet);
    invader.setTextureRect(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32)));
    invader.setScale(2.5f, 2.5f);
    invader.setPosition(150, 300);
    return true;
}

void handleInput(sf::Time deltaTime) {
    sf::Vector2f move(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        move.x -= speed * deltaTime.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        move.x += speed * deltaTime.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        move.y -= speed * deltaTime.asSeconds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        move.y += speed * deltaTime.asSeconds();
    invader.move(move);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(400, 400), "Space Invaders");
    window.setFramerateLimit(60);

    if (!init())
        return -1;

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        sf::Time deltaTime = clock.restart();
        handleInput(deltaTime);

        window.clear(sf::Color::Black);
        window.draw(invader);
        window.display();
    }

    return 0;
}
