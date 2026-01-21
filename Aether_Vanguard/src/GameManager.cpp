#include "GameManager.h"

#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <cmath>

GameManager::GameManager()
    : player(0.0f, 0.0f)
{
    winW = 1280;
    winH = 720;

    zoom = 0.80f;
    zoomStep = 0.08f;
    zoomMin = 0.45f;
    zoomMax = 1.60f;

    viewWidth = 1.0f;
    viewHeight = 1.0f;

    cameraX = 0.0f;
    cameraY = 0.0f;

    worldBottomY = -8.0f;
    worldTopY = 8.0f;

    fallVel = 0.0f;

    score = 0;
    paused = false;

    levelValue = 1;

    ammoValue = 100;
    ammoMax = 200;

    health01 = 1.0f;
    gas01 = 1.0f;

    gameOverFlag = false;
    gameOverTimer = 0.0f;

    levelClearedFlag = false;
    levelClearedTimer = 0.0f;

    gameTimeSec = 0.0f;

    waitingToStart = true;
    startHintTimer = 0.0f;

    themeIndex = 0;
    selectedColorIndex = 0;

    prevTimeMs = 0;

    clearKeys();
}

Background::Mode GameManager::themeToMode(int idx)
{
    if (idx == 1) return Background::MODE_AFTERNOON;
    if (idx == 2) return Background::MODE_NIGHT;
    return Background::MODE_DAY;
}

void GameManager::clearKeys()
{
    for (int i = 0; i < 256; i++)
    {
        keys[i] = false;
        prevKeys[i] = false;
    }
}

void GameManager::applyOrtho()
{
    float aspect;
    if (winH == 0) aspect = 1.0f;
    else aspect = (float)winW / (float)winH;

    viewHeight = 1.0f / zoom;
    viewWidth = viewHeight * aspect;

    cameraX = player.x;
    cameraY = player.y;

    float minCamY = worldBottomY + viewHeight;
    float maxCamY = worldTopY - viewHeight;

    if (cameraY < minCamY) cameraY = minCamY;
    else if (cameraY > maxCamY) cameraY = maxCamY;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(cameraX - viewWidth, cameraX + viewWidth,
            cameraY - viewHeight, cameraY + viewHeight,
            -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void GameManager::screenToWorld(int screenX, int screenY, float* worldX, float* worldY)
{
    if (worldX == 0 || worldY == 0) return;

    float xMin = cameraX - viewWidth;
    float xMax = cameraX + viewWidth;
    float yMin = cameraY - viewHeight;
    float yMax = cameraY + viewHeight;

    float fx = (float)screenX / (float)winW;
    float fy = (float)screenY / (float)winH;

    *worldX = xMin + fx * (xMax - xMin);
    *worldY = yMax - fy * (yMax - yMin);
}

void GameManager::init()
{
    std::srand((unsigned)std::time(0));

    glClearColor(0, 0, 0, 1);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // ===== LEVEL 1 BASE TUNING (same as your initGl) =====
    player.speed = 0.012f;

    enemyManager.spawnCount = 3;
    enemyManager.spawnEveryMin = 8.0f;
    enemyManager.spawnEveryMax = 10.0f;
    enemyManager.spawnTimer = 0.2f;
    enemyManager.speedScale = 0.50f;
    enemyManager.bulletDamage = 0.05f;
    enemyManager.shootCooldownBase = 3.5f;
    enemyManager.shootCooldownJitter = 0.0f;

    meteorManager.minSpawntime = 8.0f;
    meteorManager.maxSpawntime = 10.0f;
    meteorManager.minSpeed = 0.04f;
    meteorManager.maxSpeed = 0.06f;

    pickupManager.medSpawnDelay = 10.0f;
    pickupManager.ammoSpawnDelay = 15.0f;
    pickupManager.gasSpawnDelay = 6.0f;

    // ===== LEVEL TIME + DIFFICULTY RULES (same as your initGl) =====
    levelManager.baseLevelTimeSec = 30.0f;
    levelManager.addTimePerLevelSec = 5.0f;
    levelManager.addTimePer5LevelsSec = 15.0f;
    levelManager.scoreBonusPerLevel = 4;

    levelManager.enemySpeedIncPerLevel = 0.03f;
    levelManager.enemySpawnMinDecPerLevel = 0.15f;
    levelManager.enemySpawnMaxDecPerLevel = 0.15f;
    levelManager.enemyShootCooldownDecPerLevel = 0.10f;
    levelManager.meteorSpawnMinDecPerLevel = 0.10f;
    levelManager.meteorSpawnMaxDecPerLevel = 0.10f;

    levelManager.playerSpeedIncPer5 = 0.0015f;
    levelManager.enemyBulletDamageIncPer5 = 0.01f;
    levelManager.meteorSpeedIncPer5 = 0.005f;
    levelManager.pickupCooldownDecPer5 = 0.8f;

    levelManager.enemySpawnMinClamp = 1.5f;
    levelManager.enemySpawnMaxClamp = 2.5f;
    levelManager.enemyShootCooldownMinClamp = 0.8f;
    levelManager.meteorSpawnMinClamp = 1.5f;
    levelManager.meteorSpawnMaxClamp = 3.0f;
    levelManager.pickupCooldownMinClamp = 1.0f;
    levelManager.enemyBulletDamageMaxClamp = 0.50f;

    background.init(60);
    background.setVerticalLimits(worldBottomY, worldTopY);

    // cache level-1 values as BASES
    cacheBaseTuningFromManagers();

    // apply level 1 once (keeps system consistent)
    applyTuningForLevel(levelValue);

    // start screen defaults
    waitingToStart = true;
    startHintTimer = 0.0f;
    themeIndex = 0;

    // tint from palette
    float r;
    float g;
    float b;
    ui.getPaletteColor(selectedColorIndex, &r, &g, &b);
    player.setTint(r, g, b);

    background.setMode(themeToMode(themeIndex));

    pickupManager.reset();
    meteorManager.reset();
    enemyManager.reset();

    music.stopAllMusic();
    music.playPreGameMusic();

    glutIgnoreKeyRepeat(1);
}

void GameManager::cacheBaseTuningFromManagers()
{
    levelManager.baseEnemySpawnMin = enemyManager.spawnEveryMin;
    levelManager.baseEnemySpawnMax = enemyManager.spawnEveryMax;
    levelManager.baseEnemyShootCooldown = enemyManager.shootCooldownBase;
    levelManager.baseEnemyBulletDamage = enemyManager.bulletDamage;

    levelManager.baseMeteorSpawnMin = meteorManager.minSpawntime;
    levelManager.baseMeteorSpawnMax = meteorManager.maxSpawntime;
    levelManager.baseMeteorSpeedMin = meteorManager.minSpeed;
    levelManager.baseMeteorSpeedMax = meteorManager.maxSpeed;

    levelManager.basePlayerSpeed = player.speed;

    levelManager.baseMedSpawnDelay = pickupManager.medSpawnDelay;
    levelManager.baseAmmoSpawnDelay = pickupManager.ammoSpawnDelay;
    levelManager.baseGasSpawnDelay = pickupManager.gasSpawnDelay;
}

void GameManager::applyTuningForLevel(int lvl)
{
    if (lvl < 1) lvl = 1;

    int perLevel = (lvl - 1);
    int per5 = (lvl - 1) / 5;

    // Enemy speed scale (no clamp in your LevelManager, keep it simple)
    enemyManager.speedScale = 0.50f + perLevel * levelManager.enemySpeedIncPerLevel;

    // Enemy spawn timers
    enemyManager.spawnEveryMin = levelManager.baseEnemySpawnMin - perLevel * levelManager.enemySpawnMinDecPerLevel;
    enemyManager.spawnEveryMax = levelManager.baseEnemySpawnMax - perLevel * levelManager.enemySpawnMaxDecPerLevel;

    if (enemyManager.spawnEveryMin < levelManager.enemySpawnMinClamp) enemyManager.spawnEveryMin = levelManager.enemySpawnMinClamp;
    if (enemyManager.spawnEveryMax < levelManager.enemySpawnMaxClamp) enemyManager.spawnEveryMax = levelManager.enemySpawnMaxClamp;
    if (enemyManager.spawnEveryMax < enemyManager.spawnEveryMin) enemyManager.spawnEveryMax = enemyManager.spawnEveryMin;

    // Enemy shoot cooldown
    enemyManager.shootCooldownBase = levelManager.baseEnemyShootCooldown - perLevel * levelManager.enemyShootCooldownDecPerLevel;
    if (enemyManager.shootCooldownBase < levelManager.enemyShootCooldownMinClamp) enemyManager.shootCooldownBase = levelManager.enemyShootCooldownMinClamp;

    // Enemy bullet damage (per 5 levels)
    enemyManager.bulletDamage = levelManager.baseEnemyBulletDamage + per5 * levelManager.enemyBulletDamageIncPer5;
    if (enemyManager.bulletDamage > levelManager.enemyBulletDamageMaxClamp) enemyManager.bulletDamage = levelManager.enemyBulletDamageMaxClamp;

    // Meteor spawn times
    meteorManager.minSpawntime = levelManager.baseMeteorSpawnMin - perLevel * levelManager.meteorSpawnMinDecPerLevel;
    meteorManager.maxSpawntime = levelManager.baseMeteorSpawnMax - perLevel * levelManager.meteorSpawnMaxDecPerLevel;

    if (meteorManager.minSpawntime < levelManager.meteorSpawnMinClamp) meteorManager.minSpawntime = levelManager.meteorSpawnMinClamp;
    if (meteorManager.maxSpawntime < levelManager.meteorSpawnMaxClamp) meteorManager.maxSpawntime = levelManager.meteorSpawnMaxClamp;
    if (meteorManager.maxSpawntime < meteorManager.minSpawntime) meteorManager.maxSpawntime = meteorManager.minSpawntime;

    // Meteor speed (per 5 levels)
    meteorManager.minSpeed = levelManager.baseMeteorSpeedMin + per5 * levelManager.meteorSpeedIncPer5;
    meteorManager.maxSpeed = levelManager.baseMeteorSpeedMax + per5 * levelManager.meteorSpeedIncPer5;

    // Player speed (per 5 levels)
    player.speed = levelManager.basePlayerSpeed + per5 * levelManager.playerSpeedIncPer5;

    // Pickups (per 5 levels, decrease delays)
    pickupManager.medSpawnDelay = levelManager.baseMedSpawnDelay - per5 * levelManager.pickupCooldownDecPer5;
    pickupManager.ammoSpawnDelay = levelManager.baseAmmoSpawnDelay - per5 * levelManager.pickupCooldownDecPer5;
    pickupManager.gasSpawnDelay = levelManager.baseGasSpawnDelay - per5 * levelManager.pickupCooldownDecPer5;

    if (pickupManager.medSpawnDelay < levelManager.pickupCooldownMinClamp) pickupManager.medSpawnDelay = levelManager.pickupCooldownMinClamp;
    if (pickupManager.ammoSpawnDelay < levelManager.pickupCooldownMinClamp) pickupManager.ammoSpawnDelay = levelManager.pickupCooldownMinClamp;
    if (pickupManager.gasSpawnDelay < levelManager.pickupCooldownMinClamp) pickupManager.gasSpawnDelay = levelManager.pickupCooldownMinClamp;
}

void GameManager::reshape(int w, int h)
{
    if (w < 1) w = 1;
    if (h < 1) h = 1;

    winW = w;
    winH = h;

    glViewport(0, 0, winW, winH);
    applyOrtho();
}

void GameManager::display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    applyOrtho();

    background.render(cameraX, cameraY, viewWidth, viewHeight);

    pickupManager.draw();
    meteorManager.draw();
    bulletManager.draw();
    enemyManager.draw();
    player.draw();

    if (waitingToStart)
    {
        ui.drawThemePicker(winW, winH, themeIndex, startHintTimer);
        ui.drawStartHintCentered(winW, winH, startHintTimer);
        ui.drawColorPicker(winW, winH, selectedColorIndex, startHintTimer);
    }
    else
    {
        float remain = levelManager.getLeftTime();
        if (remain < 0.0f) remain = 0.0f;

        int timeLeftSec = (int)(remain + 0.999f);
        int timeUsedSec = (int)(gameTimeSec);

        ui.draw(winW, winH,
                timeLeftSec, score, levelValue, ammoValue,
                health01, gas01,
                paused);

        if (levelClearedFlag)
        {
            ui.drawLevelCleared(winW, winH, score, timeUsedSec, levelValue, levelClearedTimer);
        }

        if (gameOverFlag)
        {
            ui.drawGameOver(winW, winH, score, timeUsedSec, levelValue, gameOverTimer);
        }
    }

    char title[128];
    std::snprintf(title, sizeof(title), "Aether Vanguard | Score: %d | Enemies: %d", score, enemyManager.Count());
    glutSetWindowTitle(title);

    glutSwapBuffers();
}

void GameManager::triggerLevelCleared()
{
    if (levelClearedFlag) return;
    if (gameOverFlag) return;

    levelClearedFlag = true;
    levelClearedTimer = 0.0f;

    score += levelManager.scoreBonusPerLevel;
    music.playLevelUpSound();

    clearKeys();
}

void GameManager::triggerGameOver()
{
    if (gameOverFlag) return;

    gameOverFlag = true;
    gameOverTimer = 0.0f;

    music.stopAllMusic();
    music.playGameOverSound();

    enemyManager.reset();
    pickupManager.reset();
    meteorManager.reset();

    clearKeys();
}

void GameManager::resetForLevelStart(bool fullResetScore)
{
    enemyManager.reset();
    bulletManager = BulletManager();
    meteorManager.reset();
    pickupManager.reset();

    player = Player(0.0f, 0.0f);

    // re-apply tint after reconstruct
    float r;
    float g;
    float b;
    ui.getPaletteColor(selectedColorIndex, &r, &g, &b);
    player.setTint(r, g, b);

    // apply tuning again after reconstruct
    applyTuningForLevel(levelValue);

    ammoValue = 100;
    health01 = 1.0f;
    gas01 = 1.0f;
    fallVel = 0.0f;

    paused = false;

    gameOverFlag = false;
    gameOverTimer = 0.0f;

    levelClearedFlag = false;
    levelClearedTimer = 0.0f;

    gameTimeSec = 0.0f;

    if (fullResetScore)
    {
        score = 0;
        levelValue = 1;
        levelManager.resetToLevel1();
    }
    else
    {
        levelManager.setLevel(levelValue);
    }

    levelManager.resetTimer();

    background.setMode(themeToMode(themeIndex));

    clearKeys();
    prevTimeMs = glutGet(GLUT_ELAPSED_TIME);

    music.stopAllMusic();
    music.playInGameMusic();
}

void GameManager::startGameNow()
{
    waitingToStart = false;
    startHintTimer = 0.0f;
    resetForLevelStart(true);
}

void GameManager::startNextLevel()
{
    waitingToStart = false;

    levelValue += 1;
    levelManager.setLevel(levelValue);

    // discrete scaling ONLY here
    applyTuningForLevel(levelValue);

    resetForLevelStart(false);
}

void GameManager::keyDown(unsigned char key, int, int)
{
    keys[key] = true;

    if (key == 13)
    {
        if (waitingToStart)
        {
            startGameNow();
            return;
        }

        if (levelClearedFlag)
        {
            startNextLevel();
            return;
        }

        if (gameOverFlag)
        {
            waitingToStart = true;
            gameOverFlag = false;
            levelClearedFlag = false;

            music.stopAllMusic();
            music.playPreGameMusic();

            clearKeys();
            return;
        }
    }

    if (key == 'p' || key == 'P')
    {
        if (!waitingToStart && !gameOverFlag && !levelClearedFlag)
        {
            paused = !paused;
            clearKeys();
        }
    }

    if (key == 'Q' || key == 'q')
    {
        zoom += zoomStep;
        if (zoom > zoomMax) zoom = zoomMax;
    }

    if (key == 'E' || key == 'e')
    {
        zoom -= zoomStep;
        if (zoom < zoomMin) zoom = zoomMin;
    }
}

void GameManager::keyUp(unsigned char key, int, int)
{
    keys[key] = false;
}

void GameManager::mouseMove(int screenX, int screenY)
{
    if (paused || gameOverFlag || levelClearedFlag) return;

    float worldX;
    float worldY;
    screenToWorld(screenX, screenY, &worldX, &worldY);
    player.setAimTargetWorld(worldX, worldY);
}

void GameManager::mouseButton(int button, int state, int screenX, int screenY)
{
    if (waitingToStart)
    {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            int picked = ui.hitTestThemePicker(winW, winH, screenX, screenY);
            if (picked >= 0 && picked <= 2)
            {
                themeIndex = picked;
                background.setMode(themeToMode(themeIndex));
            }

            int c = ui.hitTestColorPicker(winW, winH, screenX, screenY);
            if (c >= 0)
            {
                selectedColorIndex = c;

                float r;
                float g;
                float b;
                ui.getPaletteColor(c, &r, &g, &b);
                player.setTint(r, g, b);
            }
        }

        return;
    }

    if (paused || gameOverFlag || levelClearedFlag) return;

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if (ammoValue > 0)
        {
            float worldX;
            float worldY;

            screenToWorld(screenX, screenY, &worldX, &worldY);
            player.setAimTargetWorld(worldX, worldY);

            float aimX;
            float aimY;
            float muzzleX;
            float muzzleY;

            player.getAimDir(&aimX, &aimY);
            player.getMuzzleWorld(&muzzleX, &muzzleY);

            bulletManager.spawn(muzzleX, muzzleY, aimX, aimY);
            player.onShoot();

            music.playPlayerShootSound();
            ammoValue = ammoValue - 1;
        }
    }
}

void GameManager::timerTick()
{
    int nowMs;
    float dt;

    nowMs = glutGet(GLUT_ELAPSED_TIME);
    dt = (nowMs - prevTimeMs) / 1000.0f;
    prevTimeMs = nowMs;

    if (dt > 0.05f)
    {
        dt = 0.05f;
    }

    startHintTimer += dt;

    if (!paused && !waitingToStart && !gameOverFlag && !levelClearedFlag)
    {
        levelManager.update(dt);
    }

    if (gameOverFlag)
    {
        gameOverTimer += dt;
        background.update(dt);
        glutPostRedisplay();
        return;
    }

    if (levelClearedFlag)
    {
        levelClearedTimer += dt;
        background.update(dt);
        glutPostRedisplay();
        return;
    }

    if (paused)
    {
        background.update(dt);
        glutPostRedisplay();
        return;
    }

    if (!waitingToStart)
    {
        gameTimeSec += dt;
    }

    bool wDown = keys[(unsigned char)'w'] || keys[(unsigned char)'W'];
    bool aDown = keys[(unsigned char)'a'] || keys[(unsigned char)'A'];
    bool sDown = keys[(unsigned char)'s'] || keys[(unsigned char)'S'];
    bool dDown = keys[(unsigned char)'d'] || keys[(unsigned char)'D'];
    bool spaceDown = keys[(unsigned char)' '];

    bool wPrev = prevKeys[(unsigned char)'w'] || prevKeys[(unsigned char)'W'];
    bool aPrev = prevKeys[(unsigned char)'a'] || prevKeys[(unsigned char)'A'];
    bool sPrev = prevKeys[(unsigned char)'s'] || prevKeys[(unsigned char)'S'];
    bool dPrev = prevKeys[(unsigned char)'d'] || prevKeys[(unsigned char)'D'];
    bool spacePrev = prevKeys[(unsigned char)' '];

    bool pressW = (wDown && !wPrev);
    bool pressA = (aDown && !aPrev);
    bool pressS = (sDown && !sPrev);
    bool pressD = (dDown && !dPrev);
    bool pressSpace = (spaceDown && !spacePrev);

    if (!waitingToStart)
    {
        float pressCost = 0.01f;

        if (pressW) gas01 -= pressCost;
        if (pressA) gas01 -= pressCost;
        if (pressS) gas01 -= pressCost;
        if (pressD) gas01 -= pressCost;
        if (pressSpace) gas01 -= pressCost;

        if (gas01 < 0.0f) gas01 = 0.0f;

        bool holdingControl = false;
        if (wDown || aDown || sDown || dDown || spaceDown) holdingControl = true;

        if (holdingControl && gas01 > 0.0f)
        {
            float drainRate = 0.01f;
            gas01 -= dt * drainRate;

            if (gas01 < 0.0f) gas01 = 0.0f;
        }
    }

    float ix = 0.0f;
    float iy = 0.0f;

    bool gasOn = false;

    if (spaceDown) gasOn = true;
    if (wDown) { iy += 1.0f; gasOn = true; }
    if (sDown) { iy -= 1.0f; gasOn = true; }
    if (aDown) { ix -= 1.0f; gasOn = true; }
    if (dDown) { ix += 1.0f; gasOn = true; }

    if (gasOn)
    {
        music.playGasSound();
    }

    if (!waitingToStart)
    {
        if (gas01 <= 0.0f)
        {
            gasOn = false;
            ix = 0.0f;
            iy = 0.0f;
        }
    }

    float frameScale = dt * 60.0f;
    float moveScale = player.speed * frameScale;

    float dx = ix * moveScale;
    float dy = iy * moveScale;

    float gravityAccel = 0.00055f;
    float maxFallSpeed = 0.020f;

    if (gasOn)
    {
        float targetVel = 0.0015f;

        if (iy > 0.0f) targetVel = 0.0030f;
        else if (iy < 0.0f) targetVel = -0.0020f;

        float blend = dt * 6.0f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;

        fallVel = fallVel + (targetVel - fallVel) * blend;
    }
    else
    {
        fallVel = fallVel - gravityAccel * frameScale;

        if (fallVel < -maxFallSpeed)
        {
            fallVel = -maxFallSpeed;
        }
    }

    dy = dy + fallVel * frameScale;

    player.Move(dx, dy);

    float pr = player.collisionRadius();

    float minPlayerY = worldBottomY + pr;
    float maxPlayerY = worldTopY - pr;

    if (player.y < minPlayerY)
    {
        player.y = minPlayerY;
        fallVel = 0.0f;

        if (!waitingToStart)
        {
            triggerGameOver();
        }
    }
    else if (player.y > maxPlayerY)
    {
        player.y = maxPlayerY;
        fallVel = 0.0f;

        if (!waitingToStart)
        {
            triggerGameOver();
        }
    }

    player.update(dt, dx, dy, gasOn);

    background.update(dt);

    bulletManager.update(dt);

    if (!waitingToStart)
    {
        int meteorHit = meteorManager.update(dt,
                                            cameraX, cameraY, viewWidth, viewHeight,
                                            player.x, player.y, player.collisionRadius(),
                                            worldBottomY, worldTopY);

        if (meteorHit)
        {
            health01 = 0.0f;
            player.onHit();
            music.playMeteorHitSound();
        }

        enemyManager.update(dt,
                            player.x, player.y, player.collisionRadius(),
                            viewWidth, viewHeight,
                            levelManager.getLeftTime(), levelManager.getNeedTime(), levelValue);

        // centralized enemy shoot sound: play once if any enemy fired this frame
        int enemyShots = enemyManager.consumeShotsFiredThisFrame();
        if (enemyShots > 0)
        {
            music.playEnemyShootSound();
        }

        pickupManager.update(dt,
                             cameraX, cameraY, viewWidth, viewHeight,
                             player.x, player.y, player.collisionRadius(),
                             worldBottomY, worldTopY);

        ammoValue += pickupManager.ammoGain;
        if (ammoValue > ammoMax) ammoValue = ammoMax;

        health01 += pickupManager.healthGain;
        if (health01 > 1.0f) health01 = 1.0f;

        gas01 += pickupManager.gasGain;
        if (gas01 > 1.0f) gas01 = 1.0f;

        int kills = enemyManager.handleBulletHits(&bulletManager);
        score += kills;

        if (kills > 0)
        {
            music.playEnemydeadSound();
        }

        float dmg = enemyManager.handleEnemyShotsOnPlayerDamage(player.x, player.y, player.collisionRadius());
        if (dmg > 0.0f)
        {
            health01 -= dmg;
            if (health01 < 0.0f) health01 = 0.0f;

            music.playPlayerhitSound();
            player.onHit();
        }

        if (health01 <= 0.0f)
        {
            triggerGameOver();
        }

        if (levelManager.getLeftTime() <= 0.0001f)
        {
            triggerLevelCleared();
        }
    }

    for (int i = 0; i < 256; i++)
    {
        prevKeys[i] = keys[i];
    }

    glutPostRedisplay();
}
