#include "Global.h"

Player::Player() : playerRect({32, 32}) {
    playerRect.setFillColor(sf::Color({72, 155, 110}));
    playerRect.setPosition({(float) wWidth / 2 - 16, (float) wHeight - 64});
}

void Player::update(float dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        playerRect.move({-pSpeed * dt, 0});
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        playerRect.move({pSpeed * dt, 0});
    }

    sf::Vector2f playerPos = playerRect.getPosition();
    
    if (playerPos.x <= 0) {
        playerRect.setPosition({0, playerPos.y});
    }

    if (playerPos.x >= wWidth - playerRect.getSize().x) {
        playerRect.setPosition({(float) wWidth - playerRect.getSize().x, playerPos.y});
    }
}

void Player::reset() {
        playerRect.setPosition({(float) wWidth / 2 - 16, (float) wHeight - 64});
}

void Player::draw(sf::RenderWindow& gWindow) {
    gWindow.draw(playerRect);
}

sf::FloatRect Player::getBounds() {
    return playerRect.getGlobalBounds();
}