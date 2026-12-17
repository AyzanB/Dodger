#pragma once 
#include "Global.h"

class Game {
    private:
        int finalScore = 0;;
        sf::RenderWindow gWindow;
        sf::Clock clock;

        Sound sound;
        Player player;
        Obstacle obstacle;
        Message message;

        GameState currentState = GameState::Menu;

        void processEvents();
        void update(float deltatime);
        void render();

    public:
        Game();
        void run();
};