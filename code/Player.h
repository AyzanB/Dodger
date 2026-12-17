#pragma once
#include "Global.h"

class Player {
    private:
        sf::RectangleShape playerRect;
        float pSpeed = 400;

    public:
        Player();
        void update(float dt);
        void reset();
        void draw(sf::RenderWindow& gWindow);
        sf::FloatRect getBounds();
};