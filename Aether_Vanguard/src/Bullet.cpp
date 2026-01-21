#include "Bullet.h"

#include "Shape.h"

#include <cmath>

namespace
{
    void normalize2(float* vx, float* vy)
    {
        float len;

        if (vx == 0 || vy == 0)
        {
            return;
        }

        len = std::sqrt((*vx) * (*vx) + (*vy) * (*vy));

        if (len < 0.00001f)
        {
            *vx = 1.0f;
            *vy = 0.0f;
            return;
        }

        *vx = (*vx) / len;
        *vy = (*vy) / len;
    }
}

Bullet::Bullet()
{
    x = 0.0f;
    y = 0.0f;
    vx = 0.0f;
    vy = 0.0f;
    life = 0.0f;
    radius = 0.018f;
}

Bullet::Bullet(float startX, float startY, float dirX, float dirY)
{
    x = startX;
    y = startY;

    normalize2(&dirX, &dirY);

    float speed;
    speed = 0.25f;

    vx = dirX * speed;
    vy = dirY * speed;

    life = 2.0f;
    radius = 0.018f;
}

void Bullet::update(float dt)
{
    float k;
    k = dt * 60.0f;

    x = x + vx * k;
    y = y + vy * k;
    life = life - dt;
}

void Bullet::draw()
{
    float angleDeg;
    float len;
    float wid;

    angleDeg = std::atan2(vy, vx) * 57.2957795f;

    len = radius * 5.0f;
    wid = radius * 1.6f;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);

    // Outer glow
    shape.rect(0.0f, 0.0f, len * 2.0f, wid * 1.7f,
               0.10f, 0.70f, 1.00f, 0.35f);

    // Inner glow
    shape.rect(0.0f, 0.0f, len * 1.7f, wid * 1.05f,
               0.20f, 0.95f, 1.00f, 0.55f);

    // Bright core
    shape.rect(0.0f, 0.0f, len * 1.4f, wid * 0.55f,
               1.00f, 1.00f, 1.00f, 0.90f);

    // Tip sparkle
    shape.circle(len * 0.75f, 0.0f, radius * 0.75f, 12,
                 0.55f, 1.00f, 1.00f, 0.75f);
    shape.circle(len * 0.75f, 0.0f, radius * 0.35f, 12,
                 1.00f, 1.00f, 1.00f, 0.95f);

    glPopMatrix();
}


float Bullet::getX()
{
    return x;
}

float Bullet::getY()
{
    return y;
}

float Bullet::getRadius()
{
    return radius;
}

bool Bullet::isDead()
{
    if (life <= 0.0f)
    {
        return true;
    }

    return false;
}

void Bullet::markDead()
{
    life = -1.0f;
}
