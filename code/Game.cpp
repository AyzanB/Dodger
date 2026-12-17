#include "Global.h"

Game::Game() : gWindow(
    sf::VideoMode({(unsigned int) wWidth, (unsigned int) wHeight}),
    "Dodger",
    sf::Style::Titlebar | sf::Style::Close
) {
    sf::Image icon;
    if (!icon.loadFromFile("assets/icon.png")) { return; }

    gWindow.setIcon(icon);
    gWindow.setFramerateLimit(60);
    obstacle.generateObstacles();
}

void Game::run() {
    while (gWindow.isOpen()) {
        float deltatime = clock.restart().asSeconds();

        processEvents();
        update(deltatime);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = gWindow.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            gWindow.close();
        }
    }
}

void Game::update(float deltatime) {
    switch (currentState)
    {
        case GameState::Menu:
            message.setMessageText("press space to start A/D to move");
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
                sound.click();
                currentState = GameState::Play;
                sound.backgroundPlay();
            }
            break;
        
        case GameState::Play:
            message.setMessageText("");    

            player.update(deltatime);
            obstacle.update(deltatime);

            if (obstacle.checkObstacleCollide(player.getBounds())){
                currentState = GameState::GameOver;

                finalScore = score;
                player.reset();
                obstacle.reset();
                sound.backgroundStop();
            }
            break;
        
        case GameState::GameOver:
            message.setMessageText("total score " + std::to_string(finalScore) + " press R to restart");

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
                sound.click();
                currentState = GameState::Play;
                sound.backgroundPlay();
            }
            break;
    }

    message.update();
}

void Game::render() {
    gWindow.clear({17, 19, 20});

    switch (currentState)
    {
    case GameState::Menu:
        message.draw(gWindow);
        break;

    case GameState::Play:
        obstacle.draw(gWindow);
        player.draw(gWindow);
        message.draw(gWindow);
        break;
    
    case GameState::GameOver:
        message.draw(gWindow);
        break;
    }

    gWindow.display();
}