#include "PickupManager.h"

#include <cstdlib>
#include <cmath>

#include <GL/glut.h>
#include "Shape.h"

PickupManager::PickupManager()
{
    reset();
}

void PickupManager::reset()
{
    int i;
    i = 0;

    while (i < 3)
    {
        pickups[i].active = false;
        pickups[i].type = i;

        pickups[i].x = 0.0f;
        pickups[i].y = 0.0f;

        pickups[i].radius = 0.10f;

        pickups[i].angle = 0.0f;
        pickups[i].spin = 180.0f;

        pickups[i].cooldown = randRange(1.0f, 3.0f);

        i = i + 1;
    }

    ammoGain = 0;
    healthGain = 0.0f;
    gasGain = 0.0f;
    if (medSpawnDelay <= 0.0f)  medSpawnDelay = 10.0f;
if (ammoSpawnDelay <= 0.0f) ammoSpawnDelay = 15.0f;
if (gasSpawnDelay <= 0.0f)  gasSpawnDelay = 6.0f;

}

float PickupManager::rand01()
{
    float v;
    v = (float)(std::rand() % 10000) / 9999.0f;
    return v;
}

float PickupManager::randRange(float a, float b)
{
    float t;
    t = rand01();
    return a + (b - a) * t;
}

float PickupManager::dist2(float ax, float ay, float bx, float by)
{
    float dx;
    float dy;

    dx = ax - bx;
    dy = ay - by;

    return dx * dx + dy * dy;
}

void PickupManager::spawnPickup(int index,
                                float camX, float camY, float viewW, float viewH,
                                float playerX, float playerY, float playerR,
                                float worldBottomY, float worldTopY)
{
    Pickup p;
    p = pickups[index];

    float pad;
    pad = 0.20f;

    float xMin;
    float xMax;
    float yMin;
    float yMax;

    xMin = camX - viewW + pad;
    xMax = camX + viewW - pad;

    yMin = camY - viewH + pad;
    yMax = camY + viewH - pad;

    float safeR;
    safeR = playerR + p.radius + 0.18f;

    int tries;
    tries = 0;

    bool ok;
    ok = false;

    while (tries < 30)
    {
        float rx;
        float ry;

        rx = randRange(xMin, xMax);
        ry = randRange(yMin, yMax);

        if (ry < worldBottomY + p.radius + 0.06f)
        {
            ry = worldBottomY + p.radius + 0.06f;
        }

        if (ry > worldTopY - p.radius - 0.06f)
        {
            ry = worldTopY - p.radius - 0.06f;
        }

        float d2;
        d2 = dist2(rx, ry, playerX, playerY);

        if (d2 > safeR * safeR)
        {
            p.x = rx;
            p.y = ry;
            ok = true;
            break;
        }

        tries = tries + 1;
    }

    if (!ok)
    {
        p.x = camX + viewW * 0.35f;
        p.y = camY + viewH * 0.10f;
    }

    p.angle = randRange(0.0f, 360.0f);
    p.spin = randRange(120.0f, 220.0f);

    p.active = true;

    pickups[index] = p;
}
static float getDelayByType(int typeId, float medDelay, float ammoDelay, float gasDelay)
{
    if (typeId == 1) return medDelay;
    if (typeId == 0) return ammoDelay;
    return gasDelay;
}

void PickupManager::update(float dt,
                           float camX, float camY, float viewW, float viewH,
                           float playerX, float playerY, float playerR,
                           float worldBottomY, float worldTopY)
{
    ammoGain = 0;
    healthGain = 0.0f;
    gasGain = 0.0f;

    int i;
    i = 0;

    while (i < 3)
    {
        Pickup p;
        p = pickups[i];

        if (!p.active)
        {
            p.cooldown = p.cooldown - dt;

            if (p.cooldown <= 0.0f)
            {
                pickups[i] = p;
                spawnPickup(i, camX, camY, viewW, viewH, playerX, playerY, playerR, worldBottomY, worldTopY);

                p = pickups[i];
                float baseDelay = getDelayByType(p.type, medSpawnDelay, ammoSpawnDelay, gasSpawnDelay);
p.cooldown = randRange(baseDelay * 0.9f, baseDelay * 1.1f);
            pickups[i] = p;
            }
            else
            {
                pickups[i] = p;
            }
        }
        else
        {
            p.angle = p.angle + p.spin * dt;

            if (p.angle > 360.0f)
            {
                p.angle = p.angle - 360.0f;
            }

            float r;
            r = playerR + p.radius;

            float d2;
            d2 = dist2(playerX, playerY, p.x, p.y);

            if (d2 <= r * r)
            {
                if (p.type == 0)
                {
                    ammoGain = ammoGain + 25;
                }
                else
                {
                    if (p.type == 1)
                    {
                        healthGain = healthGain + 0.25f;
                    }
                    else
                    {
                        gasGain = gasGain + 0.30f;
                    }
                }

                p.active = false;
            }

            pickups[i] = p;
        }

        i = i + 1;
    }
}

void PickupManager::drawOne(int index)
{
    Pickup p;
    p = pickups[index];

    if (!p.active)
    {
        return;
    }

    float rMain;
    float gMain;
    float bMain;

    rMain = 0.95f;
    gMain = 0.90f;
    bMain = 0.20f;

    if (p.type == 1)
    {
        rMain = 0.25f;
        gMain = 0.90f;
        bMain = 0.35f;
    }

    if (p.type == 2)
    {
        rMain = 0.95f;
        gMain = 0.55f;
        bMain = 0.18f;
    }

    float x;
    float y;
    float rad;

    x = p.x;
    y = p.y;
    rad = p.radius;

    shape.circle(x, y, rad * 1.35f, 28, rMain, gMain, bMain, 0.18f);
    shape.circle(x, y, rad * 1.10f, 28, rMain, gMain, bMain, 0.65f);
    shape.circle(x, y, rad * 0.82f, 28, 0.05f, 0.05f, 0.08f, 0.80f);

    // rotation using OpenGL matrix (no orbit math)
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(p.angle, 0.0f, 0.0f, 1.0f);
    shape.circle(rad * 0.75f, 0.0f, rad * 0.18f, 16, 0.95f, 0.95f, 1.0f, 0.90f);
    glPopMatrix();

    if (p.type == 0)
    {
        shape.rect(x, y + rad * 0.10f, rad * 0.38f, rad * 0.70f, 0.90f, 0.85f, 0.70f, 0.95f);
        shape.circle(x, y + rad * 0.48f, rad * 0.20f, 16, 0.95f, 0.92f, 0.80f, 0.95f);
    }
    else
    {
        if (p.type == 1)
        {
            shape.rect(x, y, rad * 0.30f, rad * 0.78f, 0.95f, 0.95f, 0.98f, 0.90f);
            shape.rect(x, y, rad * 0.78f, rad * 0.30f, 0.95f, 0.95f, 0.98f, 0.90f);
        }
        else
        {
            shape.circle(x, y + rad * 0.10f, rad * 0.32f, 18, 0.95f, 0.90f, 0.98f, 0.85f);

            // your Shape has triangle(), not tri()
            shape.triangle(x, y - rad * 0.10f,
                           x - rad * 0.22f, y - rad * 0.55f,
                           x + rad * 0.22f, y - rad * 0.55f,
                           0.95f, 0.90f, 0.98f, 0.85f);
        }
    }
}

void PickupManager::draw()
{
    int i;
    i = 0;

    while (i < 3)
    {
        drawOne(i);
        i = i + 1;
    }
}
