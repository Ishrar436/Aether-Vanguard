#pragma once

class PickupManager
{
public:
    PickupManager();

    void reset();

    // gains after update (main will read these and apply)
    int ammoGain;
    float healthGain;
    float gasGain;

    void update(float dt,
                float camX, float camY, float viewW, float viewH,
                float playerX, float playerY, float playerR,
                float worldBottomY, float worldTopY);

    void draw();
    float medSpawnDelay;
float ammoSpawnDelay;
float gasSpawnDelay;


private:
    struct Pickup
    {
        bool active;
        int type;

        float x;
        float y;

        float radius;

        float angle;
        float spin;

        float cooldown;
    };

    Pickup pickups[3];

    float rand01();
    float randRange(float a, float b);
    float dist2(float ax, float ay, float bx, float by);

    void spawnPickup(int index,
                     float camX, float camY, float viewW, float viewH,
                     float playerX, float playerY, float playerR,
                     float worldBottomY, float worldTopY);

    void drawOne(int index);
};
