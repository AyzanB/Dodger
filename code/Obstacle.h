#pragma once
#include "Global.h"

class Obstacle {
    private:
    int obstacleData[5];
    std::vector<sf::RectangleShape> obstacles;
    sf::RectangleShape obstacleRect;
    float obSpeed = 200;
    float obPiceCount = 5;

    Sound sound;

    public:
        Obstacle();
        void generateObstacles();
        void update(float dt);
        void reset();
        void draw(sf::RenderWindow& gWindow);
        bool checkObstacleCollide(sf::FloatRect playerBound);
};