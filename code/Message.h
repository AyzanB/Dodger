#pragma once
#include "Global.h"

class Message {
    private:
        sf::Font font;
        sf::Text scoreText;
        sf::Text messageText;
        
    public:
        Message();
        void update();
        void setMessageText(std::string message);
        void draw(sf::RenderWindow& gWindow);
};