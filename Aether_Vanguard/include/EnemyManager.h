#pragma once

#include <vector>
#include "Enemy.h"

class BulletManager;

class EnemyManager
{
public:
    EnemyManager();

    void reset();
    void draw();

    int   handleBulletHits(BulletManager* bulletManager);
    float handleEnemyShotsOnPlayerDamage(float playerX, float playerY, float playerRadius);

    int  Count() const;

    void onLevelStart(int level, float needTimeSec);

    void update(float dt,
                float playerX, float playerY, float playerR,
                float viewW, float viewH,
                float levelLeftTime, float levelNeedTime,
                int levelValue);

    int consumeShotsFiredThisFrame();

public:
    float spawnTimer;
    int   spawnCount;
    float spawnEveryMin;
    float spawnEveryMax;

    float speedScale;
    float bulletDamage;

    float shootCooldownBase;
    float shootCooldownJitter;

    float bossDamageMul;
    int   bossHpBase;
    int   bossHpIncPerLevel;
    float bossSizeMul;

    bool  bossSpawnedThisLevel;
    float bossSpawnAtSec;
    float levelElapsedSec;

    float lastViewW;
    float lastViewH;

private:
    std::vector<Enemy> enemies;

    void spawnOne(float playerX, float playerY, float viewW, float viewH);
    void spawnBossOne(float playerX, float playerY, float viewW, float viewH, int levelValue);
    void removeEnemyAt(int index);

    int shotsFiredThisFrame;
};
