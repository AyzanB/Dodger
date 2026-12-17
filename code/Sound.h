#pragma once
#include "Global.h"

class Sound {
    private:
        sf::Music backgroundMusic;
        sf::SoundBuffer clickBuffer;
        sf::SoundBuffer hitBuffer;
        sf::Sound clickSound;
        sf::Sound hitSound;

    public:
        Sound();
        void backgroundPlay();
        void backgroundStop();
        void hit();
        void click();
};
