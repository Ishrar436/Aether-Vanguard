#pragma once

class MeteorManager
{
public:
    MeteorManager();
    float spawnTimer;
    float minSpawntime;
float maxSpawntime;
float minSpeed;
float maxSpeed;


    void reset();

    int update(float dt,
               float camX, float camY, float viewW, float viewH,
               float playerX, float playerY, float playerR,
               float worldBottomY, float worldTopY);

    void draw();

private:
    struct Meteor
    {
        bool active;

        float x;
        float y;

        float vx;
        float vy;

        float radius;
        float life;

        float angle;
        float spin;
    };

    Meteor meteors[8];



    float rand01();
    float randRange(float a, float b);

    float dist2(float ax, float ay, float bx, float by);

    void spawnOne(float camX, float camY, float viewW, float viewH,
                  float playerX, float playerY,
                  float worldBottomY, float worldTopY);

    void drawOne(int index);
};
