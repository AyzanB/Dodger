#include "Global.h"

Message::Message() : scoreText(font), messageText(font) {
    if (!font.openFromFile("assets/fixedsys.ttf")) {
        return;
    }  
    
    scoreText.setFillColor(sf::Color::White);
    scoreText.setCharacterSize(32);
    scoreText.setPosition({16, 16});

    messageText.setFillColor(sf::Color::White);
    messageText.setCharacterSize(20);
}

void Message::update() {
    scoreText.setString(std::to_string(score));
}

void Message::setMessageText(std::string message) {
    messageText.setString(message);

    sf::FloatRect bounds = messageText.getLocalBounds();

    messageText.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    messageText.setPosition({
        wWidth / 2.f,
        wHeight / 2.f
    });
}

void Message::draw(sf::RenderWindow& gWindow) {
    gWindow.draw(scoreText);
    gWindow.draw(messageText);
}