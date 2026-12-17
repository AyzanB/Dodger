#include "Global.h"

Obstacle::Obstacle() : obstacleRect({(float) wWidth / 5, 32}) {
    obstacleRect.setFillColor(sf::Color({235, 83, 36}));
    obstacleRect.setPosition({100, 100});
    std::srand((unsigned int) std::time(nullptr));
} 

void Obstacle::generateObstacles() {
    bool hasOne = false;
    bool hasZero = false;

    for (int i = 0; i < obPiceCount; i++) {
        int randVal = std::rand() % 2;
        obstacleData[i] = randVal;
        
        if (obstacleData[i] == 1) {
            hasOne = true;
        }

        if (obstacleData[i] == 0) {
            hasZero = true;
        }
    }

    if (!hasOne) {
        int randIdx = std::rand() % (int) obPiceCount;
        obstacleData[randIdx] = 1;
    }

    if (!hasZero) {
        int randIdx = std::rand() % (int) obPiceCount;
        obstacleData[randIdx] = 0;
    }

    for (int i = 0; i < obPiceCount; i++) {
        if (obstacleData[i] == 0) {
            sf::RectangleShape obstacle = obstacleRect;
            int randYpos = 10 + (std::rand() % ((wHeight - 100) - 10 + 1));

            obstacle.setPosition({i * ((float) wWidth / obPiceCount), (float) -randYpos});
            obstacles.push_back(obstacle);
        }
    }
}

void Obstacle::update(float dt) {
    for (auto& obstacle : obstacles) {
        obstacle.move({0, obSpeed * dt});
    }
    
    obstacles.erase(
        std::remove_if(obstacles.begin(), obstacles.end(), [&](const sf::RectangleShape& ob) {
            if (ob.getPosition().y >= wHeight + 16) {
                score += 1;
                return true;
            }
            return false;
        }),
        obstacles.end()
    );

    if (obstacles.empty()) {
        obSpeed = std::min(obSpeed + 20.f, 500.f);
        generateObstacles();  
    }
}

void Obstacle::reset() {
    score = 0;
    obSpeed = 200;
    obstacles.clear();
    generateObstacles();
}

void Obstacle::draw(sf::RenderWindow& gWindow) {
    for (const auto& obstacle : obstacles) {
        gWindow.draw(obstacle);
    }
}

bool Obstacle::checkObstacleCollide(sf::FloatRect playerBound) {
    for (auto& obstacle : obstacles) {
        if (obstacle.getGlobalBounds().findIntersection(playerBound)) {
            sound.hit();
            return true;
        }
    }
    return false;
}

