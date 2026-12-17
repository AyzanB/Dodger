#include "Global.h"

Sound::Sound() : clickSound(clickBuffer), hitSound(hitBuffer) {
    if (!backgroundMusic.openFromFile("assets/sounds/background.mp3")) { return; }
    if (!clickBuffer.loadFromFile("assets/sounds/click.wav")) { return; }
    if (!hitBuffer.loadFromFile("assets/sounds/hit.wav")) { return; }
}

void Sound::backgroundPlay() {
    backgroundMusic.play();
    backgroundMusic.setLooping(true);
}

void Sound::backgroundStop() {
    backgroundMusic.stop();
}

void Sound::click() {
    clickSound.play();
}

void Sound::hit() {
    hitSound.play();
}