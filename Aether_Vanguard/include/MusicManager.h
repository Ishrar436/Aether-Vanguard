
#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H

#include <SFML/Audio.hpp>

class MusicManager {
public:
    MusicManager();  // Constructor to load music and sound buffers

    void playPreGameMusic();  // Play pre-game music
    void playInGameMusic();   // Play in-game music
    void playPlayerShootSound();    // Play sound when player shoots
    void playEnemyShootSound();  // Play sound when enemy shoots
    void playGasSound();      // Play sound when pressing gas (WASD)
    void playGameOverSound();
    void playLevelUpSound();
    void playEnemydeadSound();
    void playPlayerhitSound();
    void playMeteorHitSound();
    void playgasinloop();

     void stopAllMusic();
private:
    sf::Music preGameMusic;  // Music for pre-game
    sf::Music inGameMusic;  // Music for when the player dies

    sf::SoundBuffer playershootBuffer;  // Sound buffer for shoot sound
    sf::Sound playershootSound;         // Sound for player shoot

    sf::SoundBuffer enemyShootBuffer;  // Sound buffer for enemy shoot sound
    sf::Sound enemyShootSound;         // Sound for enemy shoot

    sf::SoundBuffer gasBuffer;  // Sound buffer for gas sound
    sf::Sound gasSound;

    sf::SoundBuffer gameoverBuffer;  // Sound buffer for gas sound
    sf::Sound gameoverSound;

    sf::SoundBuffer levelupBuffer;  // Sound buffer for gas sound
    sf::Sound levelupSound;

    sf::SoundBuffer playerhitBuffer;  // Sound buffer for gas sound
    sf::Sound playerhitSound;

    sf::SoundBuffer enemydeathBuffer;  // Sound buffer for gas sound
    sf::Sound enemydeathSound;

    sf::SoundBuffer meteorhitBuffer;  // Sound buffer for gas sound
    sf::Sound meteorhitSound;
};

#endif  // MUSIC_MANAGER_H
