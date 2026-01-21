

class Bullet
{
public:
    Bullet();
    Bullet(float startX, float startY, float dirX, float dirY);

    void update(float dt);
    void draw();

    float getX();
    float getY();
    float getRadius();

    bool isDead();
    void markDead();

private:
    float x;
    float y;

    float vx;
    float vy;

    float life;
    float radius;
};
