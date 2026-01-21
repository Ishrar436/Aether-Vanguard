#pragma once

class LevelManager
{
public:
    LevelManager();

    void initFromManagers();

    void resetToLevel1();
    void update(float dtSeconds);

    void setLevel(int newLevel);
    void resetTimer();

    int getLevel();
    float getNeedTime();
    float getNowTime();
    float getLeftTime();

    // Keep these names because you already use them
    int levelValue;
    float needTimeSec;
    float leftTimeSec;

    float computeNeedTime(int lvl);

    // ===== control from main.cpp initGl =====
    float baseLevelTimeSec;
    float addTimePerLevelSec;
    float addTimePer5LevelsSec;

    int scoreBonusPerLevel;

    float enemySpeedIncPerLevel;

    float enemySpawnMinDecPerLevel;
    float enemySpawnMaxDecPerLevel;
    float enemySpawnMinClamp;
    float enemySpawnMaxClamp;

    float enemyShootCooldownDecPerLevel;
    float enemyShootCooldownMinClamp;

    float meteorSpawnMinDecPerLevel;
    float meteorSpawnMaxDecPerLevel;
    float meteorSpawnMinClamp;
    float meteorSpawnMaxClamp;

    float playerSpeedIncPer5;
    float enemyBulletDamageIncPer5;
    float enemyBulletDamageMaxClamp;

    float meteorSpeedIncPer5;

    float pickupCooldownDecPer5;
    float pickupCooldownMinClamp;


    float nowTimeSec;

    // (optional) captured base values if you later apply scaling here
    float baseEnemySpeed;
    float baseEnemySpawnMin;
    float baseEnemySpawnMax;
    float baseEnemyShootCooldown;
    float baseEnemyBulletDamage;

    float baseMeteorSpawnMin;
    float baseMeteorSpawnMax;
    float baseMeteorSpeedMin;
    float baseMeteorSpeedMax;

    float basePlayerSpeed;
    float baseMedSpawnDelay;
    float baseAmmoSpawnDelay;
    float baseGasSpawnDelay;
};
