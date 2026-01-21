#include "MusicManager.h"
#include <iostream>

MusicManager::MusicManager() :
    playershootSound(playershootBuffer),
    enemyShootSound(enemyShootBuffer),
    gasSound(gasBuffer),
    gameoverSound(gameoverBuffer),
    levelupSound(levelupBuffer),
    playerhitSound(playerhitBuffer),
    enemydeathSound(enemydeathBuffer),
    meteorhitSound(meteorhitBuffer)
{
    // --- 1. Load Music Files ---
    if (!preGameMusic.openFromFile("assets/pre_game_music.wav")) {
        std::cout << "Error loading pre-game music!" << std::endl;
    }
    if (!inGameMusic.openFromFile("assets/in_game_music.wav")) {
        std::cout << "Error loading in-game music!" << std::endl;
    }
    // Corrected filename for death music

    // --- 2. Load Sound Buffers ---
    // Corrected filenames for each specific sound
    if (!playershootBuffer.loadFromFile("assets/player_shoot.wav")) {
        std::cout << "Error loading shoot sound!" << std::endl;
    }

    if (!enemyShootBuffer.loadFromFile("assets/enemy_shoot.wav")) {
        std::cout << "Error loading enemy shoot sound!" << std::endl;
    }

    if (!gasBuffer.loadFromFile("assets/gas.wav")) {
        std::cout << "Error loading gas sound!" << std::endl;
    }
    if (!gameoverBuffer.loadFromFile("assets/game_over.wav")) {
        std::cout << "Error loading game_over sound!" << std::endl;
    }
    if (!levelupBuffer.loadFromFile("assets/level_complete.wav")) {
        std::cout << "Error loading level_complete sound!" << std::endl;
    }
    if (!playerhitBuffer.loadFromFile("assets/player_hit.wav")) {
        std::cout << "Error loading player_hit sound!" << std::endl;
    }
    if (!enemydeathBuffer.loadFromFile("assets/enemy_dead.wav")) {
        std::cout << "Error loading enemy_dead sound!" << std::endl;
    }
    if (!meteorhitBuffer.loadFromFile("assets/meteor_hit.wav")) {
        std::cerr << "Error loading meteor_hit sound!" << std::endl;
    }


    preGameMusic.setVolume(30);
    inGameMusic.setVolume(30);
}

void MusicManager::stopAllMusic() {
    preGameMusic.stop();
    inGameMusic.stop();
}

void MusicManager::playPreGameMusic() {
    stopAllMusic(); // Stop others before starting
    preGameMusic.setLooping(true); // Ensure menu music loops
    preGameMusic.play();
    inGameMusic.setVolume(70);
}

void MusicManager::playInGameMusic() {
    stopAllMusic(); // Stop menu or death music
    inGameMusic.setLooping(true);
    inGameMusic.play();
}
void MusicManager::playgasinloop()
{
    gasSound.setLooping(true);
    gasSound.play();

}

void MusicManager::playGasSound()
{
    gasSound.play();
}
void MusicManager::playPlayerShootSound()
{
    playershootSound.play();
}
void MusicManager::playPlayerhitSound()
{
    playerhitSound.play();
}
void MusicManager::playEnemyShootSound()
{
    enemyShootSound.play();
}
void MusicManager::playEnemydeadSound()
{
    enemydeathSound.play();
}
void MusicManager::playGameOverSound()
{
    gameoverSound.play();
}
void MusicManager::playLevelUpSound()
{
    levelupSound.play();
}
void MusicManager::playMeteorHitSound()
{
    meteorhitSound.play();
}
