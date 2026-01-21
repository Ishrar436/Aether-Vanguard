#pragma once
#include <vector>

class Background
{
public:
    enum Mode
    {
        MODE_DAY = 0,
        MODE_AFTERNOON = 1,
        MODE_NIGHT = 2
    };

    Background();

    void init(int starsPerTile);
    void update(float dt);

    void render(float cameraX, float cameraY, float viewWidth, float viewHeight);
    void setVerticalLimits(float bottomY, float topY);

    void setMode(Mode newMode);
    Mode getMode() const;

private:
    struct Star
    {
        float tileX;
        float tileY;
        float radius;
        float baseAlpha;
        float phase;
        float speed;
    };

    struct Bat
    {
        float u;
        float v;
        float uSpeed;
        float sizeValue;
        float timeValue;
    };

    struct FallingStar
    {
        float u;
        float v;
        float du;
        float dv;
        float timeValue;
        float duration;
    };

    struct Bird
    {
        float u;
        float v;
        float du;
        float dv;
        float sizeValue;
        float timeValue;
    };

    // FIXED clouds like stars (tile pattern)
    struct CloudPuff
    {
        float tileX;
        float tileY;
        float radius;
        float alpha;
        float phase;
    };

private:
    Mode mode;

    float tileWidth;
    float tileHeight;

    std::vector<Star> stars;
    std::vector<Bat> bats;
    std::vector<FallingStar> fallingStars;

    std::vector<Bird> birds;

    // Fixed cloud puffs (world-locked)
    std::vector<CloudPuff> cloudPuffs;

    float timeValue;
    float batTimer;
    float starTimer;
    float birdTimer;

    bool limitsEnabled;
    float bottomLimitY;
    float topLimitY;

private:
    void spawnBat();
    void spawnFallingStar();
    void spawnBird();

    void drawBatWorld(float x, float y, float sizeValue, float flap);
    void drawFallingStarWorld(float x, float y, float dirX, float dirY, float length);

    void drawBirdWorld(float x, float y, float sizeValue, float flap);
    void drawBoundaryCloudBand(float yWorld, bool isTop,
                           float cameraX, float viewWidth, float viewHeight,
                           float rr, float gg, float bb, float a);

    void drawSunWorld(float cx, float cy, float r, float rr, float gg, float bb);

    // draw fixed clouds like stars (tile loop)
    void drawCloudPuffWorld(float x, float y, float r, float rr, float gg, float bb, float a);
};
