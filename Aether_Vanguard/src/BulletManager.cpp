#include "../include/BulletManager.h"

void BulletManager::spawn(float x, float y, float dirX, float dirY)
{
    Bullet bullet;
    bullet = Bullet(x, y, dirX, dirY);
    bullets.push_back(bullet);
}

int BulletManager::Count()
{
    return (int)bullets.size();
}

Bullet* BulletManager::getBullet(int index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index >= (int)bullets.size())
    {
        return 0;
    }

    return &bullets[index];
}

void BulletManager::removeAt(int index)
{
    int lastIndex;

    if (index < 0)
    {
        return;
    }

    if (index >= (int)bullets.size())
    {
        return;
    }

    lastIndex = (int)bullets.size() - 1;
    bullets[index] = bullets[lastIndex];
    bullets.pop_back();
}

void BulletManager::update(float dt)
{
    int i;

    i = 0;
    while (i < (int)bullets.size())
    {
        bullets[i].update(dt);

        if (bullets[i].isDead())
        {
            removeAt(i);
        }
        else
        {
            i = i + 1;
        }
    }
}

void BulletManager::draw()
{
    int i;

    for (i = 0; i < (int)bullets.size(); i++)
    {
        bullets[i].draw();
    }
}
