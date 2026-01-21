#include "LevelManager.h"
#include <cmath>



LevelManager::LevelManager()
{
    initFromManagers();
}
float LevelManager::computeNeedTime(int lvl)
{
    float t = baseLevelTimeSec;

    if (lvl > 1)
        t += (lvl - 1) * addTimePerLevelSec;

    int extraSteps = (lvl - 1) / 5;
    t += extraSteps * addTimePer5LevelsSec;

    return t;
}
void LevelManager::initFromManagers()
{
    // safe defaults (you overwrite these in main initGl anyway)
    baseLevelTimeSec = 30.0f;
    addTimePerLevelSec = 5.0f;
    addTimePer5LevelsSec = 15.0f;
    scoreBonusPerLevel = 4;

    enemySpeedIncPerLevel = 0.0f;
    enemySpawnMinDecPerLevel = 0.0f;
    enemySpawnMaxDecPerLevel = 0.0f;
    enemyShootCooldownDecPerLevel = 0.0f;
    meteorSpawnMinDecPerLevel = 0.0f;
    meteorSpawnMaxDecPerLevel = 0.0f;

    playerSpeedIncPer5 = 0.0f;
    enemyBulletDamageIncPer5 = 0.0f;
    meteorSpeedIncPer5 = 0.0f;
    pickupCooldownDecPer5 = 0.0f;

    enemySpawnMinClamp = 1.0f;
    enemySpawnMaxClamp = 2.0f;
    enemyShootCooldownMinClamp = 0.8f;
    meteorSpawnMinClamp = 1.0f;
    meteorSpawnMaxClamp = 3.0f;
    pickupCooldownMinClamp = 1.0f;
    enemyBulletDamageMaxClamp = 1.0f;

    // baseline runtime state
    levelValue = 1;
    needTimeSec = computeNeedTime(levelValue);
    leftTimeSec = needTimeSec;
    nowTimeSec = 0.0f;
}
int LevelManager::getLevel()
{
    return levelValue;
}

void LevelManager::setLevel(int newLevel)
{
    if (newLevel < 1) newLevel = 1;
    levelValue = newLevel;

    needTimeSec = computeNeedTime(levelValue);
    leftTimeSec = needTimeSec;
    nowTimeSec = 0.0f;
}

void LevelManager::resetToLevel1()
{
    setLevel(1);
}


void LevelManager::resetTimer()
{
    needTimeSec = computeNeedTime(levelValue);
    leftTimeSec = needTimeSec;
    nowTimeSec = 0.0f;
}

void LevelManager::update(float dtSeconds)
{
    nowTimeSec += dtSeconds;
    leftTimeSec -= dtSeconds;
}

float LevelManager::getNeedTime()
{
    return needTimeSec;
}

float LevelManager::getLeftTime()
{
    return leftTimeSec;
}

float LevelManager::getNowTime()
{
    return nowTimeSec;
}
