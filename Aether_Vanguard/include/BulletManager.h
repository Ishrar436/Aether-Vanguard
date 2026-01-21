
#include <vector>

#include "Bullet.h"

class BulletManager
{
public:
    void spawn(float x, float y, float dirX, float dirY);
    void update(float dt);
    void draw();

    int Count();
    Bullet* getBullet(int index);

    void removeAt(int index);

private:
    std::vector<Bullet> bullets;
};
