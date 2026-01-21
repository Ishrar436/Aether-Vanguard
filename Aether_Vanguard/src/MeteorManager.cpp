#include "MeteorManager.h"

#include <cstdlib>
#include <cmath>

#include <GL/glut.h>
#include "Shape.h"

MeteorManager::MeteorManager()
{
    minSpawntime = 8.0f;
    maxSpawntime = 10.0f;
    minSpeed = 0.04f;
    maxSpeed = 0.06f;

    reset();
}
float MeteorManager::randRange(float a, float b)
{
    float t;
    t = rand01();
    return a + (b - a) * t;
}
void MeteorManager::reset()
{
    int i;
    i = 0;

    while (i < 8)
    {
        meteors[i].active = false;

        meteors[i].x = 0.0f;
        meteors[i].y = 0.0f;

        meteors[i].vx = 0.0f;
        meteors[i].vy = 0.0f;

        meteors[i].radius = 0.08f;
        meteors[i].life = 0.0f;

        meteors[i].angle = 0.0f;
        meteors[i].spin = 0.0f;

        i = i + 1;
    }

    spawnTimer = randRange(minSpawntime, maxSpawntime);

}

float MeteorManager::rand01()
{
    float v;
    v = (float)(std::rand() % 10000) / 9999.0f;
    return v;
}



float MeteorManager::dist2(float ax, float ay, float bx, float by)
{
    float dx;
    float dy;

    dx = ax - bx;
    dy = ay - by;

    return dx * dx + dy * dy;
}

void MeteorManager::spawnOne(float camX, float camY, float viewW, float viewH,
                            float playerX, float playerY,
                            float worldBottomY, float worldTopY)
{
    int slot;
    slot = -1;

    int i;
    i = 0;

    while (i < 8)
    {
        if (!meteors[i].active)
        {
            slot = i;
            break;
        }

        i = i + 1;
    }

    if (slot < 0)
    {
        return;
    }

    float pad;
    pad = 0.35f;

    float xMin;
    float xMax;
    float yMin;
    float yMax;

    xMin = camX - viewW;
    xMax = camX + viewW;
    yMin = camY - viewH;
    yMax = camY + viewH;

    int edge;
    edge = std::rand() % 4;

    float sx;
    float sy;

    sx = camX;
    sy = camY;

    if (edge == 0)
    {
        sx = xMin - pad;
        sy = randRange(yMin, yMax);
    }
    if (edge == 1)
    {
        sx = xMax + pad;
        sy = randRange(yMin, yMax);
    }
    if (edge == 2)
    {
        sx = randRange(xMin, xMax);
        sy = yMax + pad;
    }
    if (edge == 3)
    {
        sx = randRange(xMin, xMax);
        sy = yMin - pad;
    }

    if (sy < worldBottomY + 0.20f)
    {
        sy = worldBottomY + 0.20f;
    }
    if (sy > worldTopY - 0.20f)
    {
        sy = worldTopY - 0.20f;
    }

    float dx;
    float dy;

    dx = playerX - sx;
    dy = playerY - sy;

    float len;
    len = std::sqrt(dx * dx + dy * dy);

    if (len < 0.00001f)
    {
        dx = 1.0f;
        dy = 0.0f;
        len = 1.0f;
    }

    dx = dx / len;
    dy = dy / len;

    float speed;
    speed = randRange(minSpeed, maxSpeed);

    Meteor m;
    m = meteors[slot];

    m.active = true;

    m.x = sx;
    m.y = sy;

    m.vx = dx * speed;
    m.vy = dy * speed;

    m.radius = 0.08f;
    m.life = 4.0f;

    m.angle = randRange(0.0f, 360.0f);
    m.spin = randRange(180.0f, 320.0f);

    meteors[slot] = m;
}

int MeteorManager::update(float dt,
                          float camX, float camY, float viewW, float viewH,
                          float playerX, float playerY, float playerR,
                          float worldBottomY, float worldTopY)
{
    int hitPlayer;
    hitPlayer = 0;

    spawnTimer = spawnTimer - dt;

    if (spawnTimer <= 0.0f)
    {
        spawnOne(camX, camY, viewW, viewH, playerX, playerY, worldBottomY, worldTopY);
        spawnTimer = randRange(minSpawntime, maxSpawntime);
    }

    float k;
    k = dt * 60.0f;

    int i;
    i = 0;

    while (i < 8)
    {
        Meteor m;
        m = meteors[i];

        if (m.active)
        {
            m.x = m.x + m.vx * k;
            m.y = m.y + m.vy * k;

            m.life = m.life - dt;

            m.angle = m.angle + m.spin * dt;
            if (m.angle > 360.0f)
            {
                m.angle = m.angle - 360.0f;
            }

            float rr;
            rr = playerR + m.radius;

            float d2;
            d2 = dist2(playerX, playerY, m.x, m.y);

            if (d2 <= rr * rr)
            {
                m.active = false;
                hitPlayer = 1;
            }

            float outPad;
            outPad = 1.8f;

            if (m.x < camX - viewW - outPad)
            {
                m.active = false;
            }
            if (m.x > camX + viewW + outPad)
            {
                m.active = false;
            }
            if (m.y < camY - viewH - outPad)
            {
                m.active = false;
            }
            if (m.y > camY + viewH + outPad)
            {
                m.active = false;
            }
            if (m.life <= 0.0f)
            {
                m.active = false;
            }

            meteors[i] = m;
        }

        i = i + 1;
    }

    return hitPlayer;
}

void MeteorManager::drawOne(int index)
{
    Meteor m;
    m = meteors[index];

    if (!m.active)
    {
        return;
    }

    float x;
    float y;
    float r;

    x = m.x;
    y = m.y;
    r = m.radius;

    float dirAng;
    dirAng = std::atan2(m.vy, m.vx) * 57.295779f;

    // tail (rotate by direction)
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(dirAng + 180.0f, 0.0f, 0.0f, 1.0f);

    shape.triangle(0.0f, 0.0f,
                   -r * 1.2f, r * 0.9f,
                   -r * 4.2f, 0.0f,
                   1.0f, 0.55f, 0.15f, 0.22f);

    shape.triangle(0.0f, 0.0f,
                   -r * 1.2f, -r * 0.9f,
                   -r * 4.2f, 0.0f,
                   1.0f, 0.55f, 0.15f, 0.22f);

    glPopMatrix();

    // glow + core
    shape.circle(x, y, r * 1.6f, 18, 1.0f, 0.35f, 0.10f, 0.18f);
    shape.circle(x, y, r * 1.15f, 18, 0.90f, 0.90f, 0.95f, 0.85f);
    shape.circle(x, y, r * 0.80f, 18, 0.25f, 0.25f, 0.30f, 0.95f);

    // spin sparkle (glRotatef)
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(m.angle, 0.0f, 0.0f, 1.0f);
    shape.rect(r * 0.35f, 0.0f, r * 0.35f, r * 0.12f, 1.0f, 0.80f, 0.30f, 0.70f);
    glPopMatrix();
}

void MeteorManager::draw()
{
    int i;
    i = 0;

    while (i < 8)
    {
        drawOne(i);
        i = i + 1;
    }
}
