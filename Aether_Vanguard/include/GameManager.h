#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <GL/glut.h>

#include "Player.h"
#include "Background.h"
#include "EnemyManager.h"
#include "BulletManager.h"
#include "Ui.h"
#include "PickupManager.h"
#include "MeteorManager.h"
#include "LevelManager.h"
#include "MusicManager.h"

class GameManager
{
public:
    GameManager();

    void init();

    void reshape(int w, int h);
    void display();

    void keyDown(unsigned char key, int x, int y);
    void keyUp(unsigned char key, int x, int y);

    void mouseMove(int screenX, int screenY);
    void mouseButton(int button, int state, int screenX, int screenY);

    void timerTick();

private:
    // window + camera
    int winW;
    int winH;

    float zoom;
    float zoomStep;
    float zoomMin;
    float zoomMax;

    float viewWidth;
    float viewHeight;

    float cameraX;
    float cameraY;

    float worldBottomY;
    float worldTopY;

    float fallVel;

    // OWNED systems
    Player player;
    Background background;
    EnemyManager enemyManager;
    BulletManager bulletManager;
    Ui ui;
    PickupManager pickupManager;
    MeteorManager meteorManager;
    LevelManager levelManager;
    MusicManager music;

    // input
    bool keys[256];
    bool prevKeys[256];

    int prevTimeMs;

    // game state
    int score;
    bool paused;

    int levelValue;

    int ammoValue;
    int ammoMax;

    float health01;
    float gas01;

    bool gameOverFlag;
    float gameOverTimer;

    bool levelClearedFlag;
    float levelClearedTimer;

    float gameTimeSec;

    // start screen
    bool waitingToStart;
    float startHintTimer;

    int themeIndex;
    int selectedColorIndex;

private:
    Background::Mode themeToMode(int idx);

    void clearKeys();
    void applyOrtho();
    void screenToWorld(int screenX, int screenY, float* worldX, float* worldY);

    void triggerLevelCleared();
    void triggerGameOver();

    void resetForLevelStart(bool fullResetScore);
    void startGameNow();
    void startNextLevel();

    // tuning
    void cacheBaseTuningFromManagers();
    void applyTuningForLevel(int lvl);
};

#endif
