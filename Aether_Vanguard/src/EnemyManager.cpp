#include "EnemyManager.h"
#include "BulletManager.h"
#include "MusicManager.h"
#include <cmath>
#include <cstdlib>

namespace
{
    float frand01()
    {
        return (float)std::rand() / (float)RAND_MAX;
    }

    float frand(float low, float high)
    {
        return low + (high - low) * frand01();
    }

    void pickSpawnOutside(float playerX, float playerY, float viewW, float viewH,
                          float pad, float* outX, float* outY)
    {
        float halfW = viewW * 0.5f;
        float halfH = viewH * 0.5f;

        int side = std::rand() % 4;

        if (side == 0)
        {
            *outX = playerX - halfW - pad;
            *outY = playerY + frand(-halfH, halfH);
        }
        else if (side == 1)
        {
            *outX = playerX + halfW + pad;
            *outY = playerY + frand(-halfH, halfH);
        }
        else if (side == 2)
        {
            *outX = playerX + frand(-halfW, halfW);
            *outY = playerY - halfH - pad;
        }
        else
        {
            *outX = playerX + frand(-halfW, halfW);
            *outY = playerY + halfH + pad;
        }
    }
}

// Enemy.cpp uses: extern MusicManager music;
MusicManager music;

EnemyManager::EnemyManager()
{
    spawnTimer = 0.0f;
    spawnCount = 3;
    spawnEveryMin = 6.0f;
    spawnEveryMax = 8.0f;

    speedScale = 0.55f;

    bulletDamage = 0.08f;
    shootCooldownBase = 4.0f;
    shootCooldownJitter = 0.0f;

    bossDamageMul = 2.5f;
    bossHpBase = 7;
    bossHpIncPerLevel = 1;
    bossSizeMul = 2.2f;

    bossSpawnedThisLevel = false;
    bossSpawnAtSec = 0.0f;
    levelElapsedSec = 0.0f;

    lastViewW = 1.0f;
    lastViewH = 1.0f;

    shotsFiredThisFrame = 0;

    reset();
}

int EnemyManager::Count() const
{
    return (int)enemies.size();
}

void EnemyManager::removeEnemyAt(int index)
{
    if (index < 0) return;
    if (index >= (int)enemies.size()) return;

    int lastIndex = (int)enemies.size() - 1;
    enemies[index] = enemies[lastIndex];
    enemies.pop_back();
}

void EnemyManager::reset()
{
    enemies.clear();

    if (spawnEveryMax < spawnEveryMin) spawnEveryMax = spawnEveryMin;
    if (spawnEveryMin < 0.05f) spawnEveryMin = 0.05f;

    spawnTimer = frand(spawnEveryMin, spawnEveryMax);

    bossSpawnedThisLevel = false;
    bossSpawnAtSec = 0.0f;
    levelElapsedSec = 0.0f;

    lastViewW = 1.0f;
    lastViewH = 1.0f;

    shotsFiredThisFrame = 0;
}

void EnemyManager::onLevelStart(int level, float needTimeSec)
{
    (void)level;

    bossSpawnedThisLevel = false;
    levelElapsedSec = 0.0f;

    float t = needTimeSec - 15.0f;
    if (t < 0.5f) t = 0.5f;
    bossSpawnAtSec = t;
}

void EnemyManager::spawnOne(float playerX, float playerY, float viewW, float viewH)
{
    float spawnX;
    float spawnY;

    pickSpawnOutside(playerX, playerY, viewW, viewH, 0.55f, &spawnX, &spawnY);

    int kindId = std::rand() % 3;
    float sizeValue = frand(0.12f, 0.17f);

    float r = frand(0.25f, 1.0f);
    float g = frand(0.25f, 1.0f);
    float b = frand(0.25f, 1.0f);

    Enemy e(kindId, spawnX, spawnY, sizeValue, r, g, b);
    e.setShootCooldownParams(shootCooldownBase, shootCooldownJitter);
    e.setShotCooldown(frand(0.25f, shootCooldownBase));

    enemies.push_back(e);
}

void EnemyManager::spawnBossOne(float playerX, float playerY, float viewW, float viewH, int levelValue)
{
    float spawnX;
    float spawnY;

    pickSpawnOutside(playerX, playerY, viewW, viewH, 0.75f, &spawnX, &spawnY);

    int kindId = 0;
    float sizeValue = 0.18f;

    float cr = frand(0.35f, 1.0f);
    float cg = frand(0.35f, 1.0f);
    float cb = frand(0.35f, 1.0f);

    Enemy boss(kindId, spawnX, spawnY, sizeValue, cr, cg, cb);

    int hpMax = bossHpBase;
    if (levelValue > 1)
    {
        hpMax += (levelValue - 1) * bossHpIncPerLevel;
    }
    if (hpMax < 1) hpMax = 1;

    boss.makeBoss(hpMax, bossDamageMul, bossSizeMul, cr, cg, cb);
    boss.setShootCooldownParams(shootCooldownBase, shootCooldownJitter);
    boss.setShotCooldown(frand(0.20f, shootCooldownBase));

    enemies.push_back(boss);
}

void EnemyManager::update(float dt,
                          float playerX, float playerY, float playerR,
                          float viewW, float viewH,
                          float levelLeftTime, float levelNeedTime,
                          int levelValue)
{
    lastViewW = viewW;
    lastViewH = viewH;

    shotsFiredThisFrame = 0;

    spawnTimer -= dt;
    if (spawnTimer <= 0.0f)
    {
        int i;
        for (i = 0; i < spawnCount; i++)
        {
            spawnOne(playerX, playerY, viewW, viewH);
        }

        spawnTimer = frand(spawnEveryMin, spawnEveryMax);
    }

    if (!bossSpawnedThisLevel && levelNeedTime > 0.0f)
    {
        float threshold = 15.5f;

        if (levelNeedTime < 15.0f)
        {
            threshold = levelNeedTime * 0.6f;
        }

        if (levelLeftTime <= threshold)
        {
            spawnBossOne(playerX, playerY, viewW, viewH, levelValue);
            bossSpawnedThisLevel = true;
        }
    }

    for (int i = 0; i < (int)enemies.size(); i++)
    {
        bool wasShotAlive = enemies[i].shootAlive();

        enemies[i].update(dt, playerX, playerY, speedScale, playerR);

        if (!wasShotAlive && enemies[i].shootAlive())
        {
            shotsFiredThisFrame += 1;
        }
    }

    for (int i = 0; i < (int)enemies.size(); i++)
    {
        for (int j = i + 1; j < (int)enemies.size(); j++)
        {
            if (enemies[i].dead || enemies[j].dead) continue;

            float dx = enemies[j].getX() - enemies[i].getX();
            float dy = enemies[j].getY() - enemies[i].getY();
            float rr = enemies[i].getRadius() + enemies[j].getRadius();

            float dd = dx * dx + dy * dy;
            if (dd > 0.000001f && dd < rr * rr)
            {
                float dist = std::sqrt(dd);
                float push = (rr - dist) * 0.5f;
                float nx = dx / dist;
                float ny = dy / dist;

                enemies[i].offset(-nx * push, -ny * push);
                enemies[j].offset(nx * push, ny * push);
            }
        }
    }
}

int EnemyManager::handleBulletHits(BulletManager* bulletManager)
{
    if (bulletManager == 0) return 0;

    int kills = 0;

    int b = 0;
    while (b < bulletManager->Count())
    {
        Bullet* bullet = bulletManager->getBullet(b);
        if (bullet == 0)
        {
            b++;
            continue;
        }

        float bx = bullet->getX();
        float by = bullet->getY();
        float br = bullet->getRadius();

        bool removedBullet = false;

        for (int e = 0; e < (int)enemies.size(); e++)
        {
            if (enemies[e].dead) continue;

            float dx = enemies[e].getX() - bx;
            float dy = enemies[e].getY() - by;
            float rr = enemies[e].getRadius() + br;

            if (dx * dx + dy * dy <= rr * rr)
            {
                bool died = enemies[e].applyBulletHit(1);

                bulletManager->removeAt(b);
                removedBullet = true;

                if (died)
                {
                    music.playEnemydeadSound();
                    removeEnemyAt(e);
                    kills += 1;
                }

                break;
            }
        }

        if (!removedBullet)
        {
            b++;
        }
    }

    return kills;
}

void EnemyManager::draw()
{
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        enemies[i].drawShot();
    }

    for (int i = 0; i < (int)enemies.size(); i++)
    {
        enemies[i].draw();
    }
}

float EnemyManager::handleEnemyShotsOnPlayerDamage(float playerX, float playerY, float playerRadius)
{
    float totalDamage = 0.0f;

    for (int i = 0; i < (int)enemies.size(); i++)
    {
        if (enemies[i].dead) continue;

        int hit = enemies[i].checkShotHitPlayer(playerX, playerY, playerRadius);
        if (hit)
        {
            music.playPlayerhitSound();
            totalDamage += bulletDamage * enemies[i].getDamageMul();
        }
    }

    return totalDamage;
}

int EnemyManager::consumeShotsFiredThisFrame()
{
    int v = shotsFiredThisFrame;
    shotsFiredThisFrame = 0;
    return v;
}
