#include "Background.h"
#include "Shape.h"

#include <cmath>
#include <cstdlib>

namespace
{
    float frand01()
    {
        return (float)std::rand() / (float)RAND_MAX;
    }

    float frand(float low, float high)
    {
        return low + (high - low) * frand01();
    }
}

Background::Background()
{
    mode = MODE_DAY;
    tileWidth = 2.0f;
    tileHeight = 1.6f;

    timeValue = 0.0f;
    batTimer = 0.0f;
    starTimer = 0.0f;
    birdTimer = 0.0f;

    limitsEnabled = false;
    bottomLimitY = -9999.0f;
    topLimitY = 9999.0f;
}

void Background::setMode(Mode newMode)
{
    mode = newMode;

    // moving things can reset
    birds.clear();
    bats.clear();
    fallingStars.clear();

    batTimer = 0.0f;
    starTimer = 0.0f;
    birdTimer = 0.0f;
}

Background::Mode Background::getMode() const
{
    return mode;
}

void Background::setVerticalLimits(float bottomY, float topY)
{
    limitsEnabled = true;
    bottomLimitY = bottomY;
    topLimitY = topY;
}

void Background::init(int starsPerTile)
{
    tileWidth = 2.0f;
    tileHeight = 1.6f;

    timeValue = 0.0f;

    // ===== STARS (night) =====
    stars.clear();
    stars.reserve(starsPerTile);

    for (int i = 0; i < starsPerTile; i++)
    {
        Star s;
        s.tileX = tileWidth * frand01();
        s.tileY = tileHeight * frand01();
        s.radius = 0.010f + 0.020f * frand01();
        s.baseAlpha = 0.30f + 0.60f * frand01();
        s.phase = 6.28318f * frand01();
        s.speed = 0.6f + 1.8f * frand01();
        stars.push_back(s);
    }

    // ===== FIXED CLOUD PUFFS (day + afternoon) =====
    cloudPuffs.clear();

    int cloudsPerTile = 22; // increase if you want more clouds
    cloudPuffs.reserve(cloudsPerTile);

    for (int i = 0; i < cloudsPerTile; i++)
    {
        CloudPuff c;
        c.tileX = tileWidth * frand01();
        c.tileY = tileHeight * frand01();
        c.radius = 0.10f + 0.18f * frand01(); // base size in "world units scale"
        c.alpha = 0.06f + 0.10f * frand01();
        c.phase = 6.28318f * frand01();
        cloudPuffs.push_back(c);
    }

    bats.clear();
    fallingStars.clear();
    birds.clear();

    batTimer = 0.0f;
    starTimer = 0.0f;
    birdTimer = 0.0f;
}

void Background::spawnBat()
{
    Bat b;
    b.u = -1.2f;
    b.v = frand(0.10f, 0.90f);
    b.uSpeed = frand(0.08f, 0.20f);
    b.sizeValue = frand(0.08f, 0.15f);
    b.timeValue = frand(0.0f, 10.0f);
    bats.push_back(b);
}

void Background::spawnFallingStar()
{
    FallingStar s;
    s.u = frand(-0.2f, 1.2f);
    s.v = frand(0.55f, 1.15f);
    float ang = frand(-2.7f, -2.1f);
    s.du = std::cos(ang);
    s.dv = std::sin(ang);
    s.timeValue = 0.0f;
    s.duration = frand(0.25f, 0.55f);
    fallingStars.push_back(s);
}

void Background::spawnBird()
{
    Bird b;
    b.u = -1.2f;
    b.v = frand(0.15f, 0.85f);
    b.du = frand(0.22f, 0.35f);
    b.dv = frand(-0.02f, 0.02f);

    // BIGGER BIRDS (was 0.04-0.08)
    b.sizeValue = frand(0.07f, 0.12f);

    b.timeValue = frand(0.0f, 10.0f);
    birds.push_back(b);
}

void Background::update(float dt)
{
    timeValue += dt;

    if (mode == MODE_NIGHT)
    {
        batTimer -= dt;
        starTimer -= dt;

        if (batTimer <= 0.0f)
        {
            spawnBat();
            batTimer = frand(2.5f, 5.5f);
        }

        if (starTimer <= 0.0f)
        {
            spawnFallingStar();
            starTimer = frand(3.0f, 7.0f);
        }

        for (int i = 0; i < (int)bats.size(); i++)
        {
            bats[i].u += bats[i].uSpeed * dt;
            bats[i].timeValue += dt;
        }

        for (int i = 0; i < (int)fallingStars.size(); i++)
        {
            fallingStars[i].timeValue += dt;
        }

        int i = 0;
        while (i < (int)bats.size())
        {
            if (bats[i].u > 1.4f) bats.erase(bats.begin() + i);
            else i++;
        }

        i = 0;
        while (i < (int)fallingStars.size())
        {
            if (fallingStars[i].timeValue > fallingStars[i].duration) fallingStars.erase(fallingStars.begin() + i);
            else i++;
        }
    }
    else
    {
        // Day/Afternoon: only birds move
        birdTimer -= dt;

        if (birdTimer <= 0.0f)
        {
            spawnBird();
            birdTimer = frand(0.7f, 1.6f);
        }

        for (int i = 0; i < (int)birds.size(); i++)
        {
            birds[i].u += birds[i].du * dt;
            birds[i].v += birds[i].dv * dt;
            birds[i].timeValue += dt;
        }

        int i = 0;
        while (i < (int)birds.size())
        {
            if (birds[i].u > 1.6f) birds.erase(birds.begin() + i);
            else i++;
        }
    }
}

void Background::drawSunWorld(float cx, float cy, float r, float rr, float gg, float bb)
{
    // Make afternoon sun dimmer automatically
    float glow1 = 0.18f;
    float glow2 = 0.25f;
    float coreA = 0.95f;

    if (mode == MODE_AFTERNOON)
    {
        glow1 = 0.10f;
        glow2 = 0.14f;
        coreA = 0.78f;
    }

    shape.circle(cx, cy, r * 1.45f, 50, rr, gg, bb, glow1);
    shape.circle(cx, cy, r * 1.12f, 50, rr, gg, bb, glow2);
    shape.circle(cx, cy, r, 60, rr, gg, bb, coreA);
}

void Background::drawBirdWorld(float x, float y, float sizeValue, float flap)
{
    float w = sizeValue * 0.22f;
    float h = sizeValue * (0.10f + 0.05f * flap);

    glLineWidth(2.0f);
    glColor4f(0.15f, 0.15f, 0.15f, 0.65f);
    glBegin(GL_LINES);
    glVertex2f(x - w, y);
    glVertex2f(x, y + h);
    glVertex2f(x, y + h);
    glVertex2f(x + w, y);
    glEnd();
    glLineWidth(1.0f);
}

void Background::drawBatWorld(float x, float y, float sizeValue, float flap)
{
    float w = sizeValue;
    float h = sizeValue * 0.45f;

    float lift = 0.15f * flap;

    glColor4f(0.15f, 0.15f, 0.20f, 0.70f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - w, y);
    glVertex2f(x, y + h + lift);
    glVertex2f(x - w * 0.1f, y + h * 0.2f);

    glVertex2f(x + w, y);
    glVertex2f(x, y + h + lift);
    glVertex2f(x + w * 0.1f, y + h * 0.2f);
    glEnd();

    shape.circle(x, y, sizeValue * 0.18f, 16, 0.12f, 0.12f, 0.15f, 0.85f);
}

void Background::drawFallingStarWorld(float x, float y, float dirX, float dirY, float length)
{
    float x2 = x - dirX * length;
    float y2 = y - dirY * length;

    glLineWidth(2.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 0.55f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x2, y2);
    glEnd();
    glLineWidth(1.0f);

    shape.circle(x, y, length * 0.06f, 12, 1.0f, 1.0f, 1.0f, 0.85f);
}

void Background::drawCloudPuffWorld(float x, float y, float r, float rr, float gg, float bb, float a)
{
    // Soft 3-circle puff
    shape.circle(x, y, r * 1.10f, 28, rr, gg, bb, a);
    shape.circle(x + r * 1.00f, y + r * 0.25f, r * 0.95f, 26, rr, gg, bb, a * 0.95f);
    shape.circle(x + r * 2.00f, y - r * 0.10f, r * 1.05f, 28, rr, gg, bb, a * 0.90f);
}
void Background::drawBoundaryCloudBand(float yWorld, bool isTop,
                                       float cameraX, float viewWidth, float viewHeight,
                                       float rr, float gg, float bb, float a)
{
    // Band thickness relative to view
    float bandThickness = viewHeight * 0.22f;
    float yCenter = yWorld;

    // pull slightly inside the world so it doesn't clip
    float insideOffset = viewHeight * 0.04f;
    if (isTop) yCenter -= insideOffset;
    else       yCenter += insideOffset;

    // If band is outside visible area, skip (small margin)
    // (caller already has yMin/yMax but we keep this safe)
    // no yMin/yMax here, so we always draw; it's cheap.

    float xMin = cameraX - viewWidth - viewWidth * 0.30f;
    float xMax = cameraX + viewWidth + viewWidth * 0.30f;

    // big puffs so boundary is obvious
    float baseR = viewHeight * 0.13f;

    // Make pattern stable with camera (no drifting): use segment index
    float step = baseR * 1.15f;
    int seg0 = (int)std::floor(xMin / step) - 2;
    int seg1 = (int)std::floor(xMax / step) + 2;

    for (int s = seg0; s <= seg1; s++)
    {
        float x = (float)s * step;

        // deterministic wobble based on segment index
        float wob = 0.5f + 0.5f * std::sin((float)s * 1.37f);
        float r1 = baseR * (0.85f + 0.35f * wob);

        // draw 2-3 rows to make thick boundary cloud
        float y0 = yCenter;
        float y1 = yCenter + (isTop ? -bandThickness * 0.40f : bandThickness * 0.40f);
        float y2 = yCenter + (isTop ? -bandThickness * 0.75f : bandThickness * 0.75f);

        // Main thick layer
        drawCloudPuffWorld(x, y0, r1, rr, gg, bb, a);
        drawCloudPuffWorld(x + r1 * 0.9f, y0 + r1 * 0.25f, r1 * 0.90f, rr, gg, bb, a * 0.95f);

        // Extra thickness
        drawCloudPuffWorld(x + r1 * 0.30f, y1, r1 * 0.95f, rr, gg, bb, a * 0.90f);
        drawCloudPuffWorld(x + r1 * 1.20f, y2, r1 * 0.80f, rr, gg, bb, a * 0.75f);
    }
}


void Background::render(float cameraX, float cameraY, float viewWidth, float viewHeight)
{
    float xMin = cameraX - viewWidth;
    float xMax = cameraX + viewWidth;
    float yMin = cameraY - viewHeight;
    float yMax = cameraY + viewHeight;

    if (mode == MODE_DAY)
    {
        shape.gradientRect(
            xMin, xMax, yMin, yMax,
            0.20f, 0.55f, 0.98f,
            0.60f, 0.85f, 1.00f,
            1.0f
        );

        // sun follows camera (fixed relative)
        float sunX = cameraX + viewWidth * 0.55f;
        float sunY = cameraY + viewHeight * 0.50f;
        drawSunWorld(sunX, sunY, viewHeight * 0.12f, 1.0f, 0.95f, 0.55f);

        // FIXED clouds like stars (tile loop)
        int tileX0 = (int)std::floor(xMin / tileWidth) - 1;
        int tileX1 = (int)std::floor(xMax / tileWidth) + 1;
        int tileY0 = (int)std::floor(yMin / tileHeight) - 1;
        int tileY1 = (int)std::floor(yMax / tileHeight) + 1;

        for (int ix = tileX0; ix <= tileX1; ix++)
        {
            for (int iy = tileY0; iy <= tileY1; iy++)
            {
                float baseX = (float)ix * tileWidth;
                float baseY = (float)iy * tileHeight;

                for (int ci = 0; ci < (int)cloudPuffs.size(); ci++)
                {
                    CloudPuff c = cloudPuffs[ci];

                    float wx = baseX + c.tileX;
                    float wy = baseY + c.tileY;

                    if (wx < xMin - 1.0f) continue;
                    if (wx > xMax + 1.0f) continue;
                    if (wy < yMin - 1.0f) continue;
                    if (wy > yMax + 1.0f) continue;

                    // slight soft pulsing, not movement
                    float tw = 0.5f + 0.5f * std::sin(timeValue * 0.25f + c.phase);
                    float a = c.alpha * (0.85f + 0.15f * tw);

                    float r = c.radius * viewHeight * 0.9f;
                    drawCloudPuffWorld(wx, wy, r, 1.0f, 1.0f, 1.0f, a);
                }
            }
        }
        if (limitsEnabled)
{
    drawBoundaryCloudBand(topLimitY, true,  cameraX, viewWidth, viewHeight, 1.0f, 1.0f, 1.0f, 0.38f);
    drawBoundaryCloudBand(bottomLimitY, false, cameraX, viewWidth, viewHeight, 1.0f, 1.0f, 1.0f, 0.38f);
}


        // birds move
        for (int i = 0; i < (int)birds.size(); i++)
        {
            float flap = 0.5f + 0.5f * std::sin(birds[i].timeValue * 10.0f);
            float bx = xMin + (xMax - xMin) * birds[i].u;
            float by = yMin + (yMax - yMin) * birds[i].v;
            drawBirdWorld(bx, by, birds[i].sizeValue * viewHeight, flap);
        }

        return;
    }

    if (mode == MODE_AFTERNOON)
    {
        shape.gradientRect(
            xMin, xMax, yMin, yMax,
            0.98f, 0.55f, 0.18f,
            1.00f, 0.78f, 0.45f,
            1.0f
        );
        if (limitsEnabled)
{
    drawBoundaryCloudBand(topLimitY, true,  cameraX, viewWidth, viewHeight, 0.92f, 0.68f, 0.48f, 0.36f);
    drawBoundaryCloudBand(bottomLimitY, false, cameraX, viewWidth, viewHeight, 0.92f, 0.68f, 0.48f, 0.36f);
}


        // DIM ORANGE SUN (requested)
        float sunX = cameraX + viewWidth * 0.55f;
        float sunY = cameraY + viewHeight * 0.30f;
        drawSunWorld(sunX, sunY, viewHeight * 0.12f, 0.95f, 0.55f, 0.25f);

        // FIXED clouds like stars (tile loop), slightly orange
        int tileX0 = (int)std::floor(xMin / tileWidth) - 1;
        int tileX1 = (int)std::floor(xMax / tileWidth) + 1;
        int tileY0 = (int)std::floor(yMin / tileHeight) - 1;
        int tileY1 = (int)std::floor(yMax / tileHeight) + 1;

        for (int ix = tileX0; ix <= tileX1; ix++)
        {
            for (int iy = tileY0; iy <= tileY1; iy++)
            {
                float baseX = (float)ix * tileWidth;
                float baseY = (float)iy * tileHeight;

                for (int ci = 0; ci < (int)cloudPuffs.size(); ci++)
                {
                    CloudPuff c = cloudPuffs[ci];

                    float wx = baseX + c.tileX;
                    float wy = baseY + c.tileY;

                    if (wx < xMin - 1.0f) continue;
                    if (wx > xMax + 1.0f) continue;
                    if (wy < yMin - 1.0f) continue;
                    if (wy > yMax + 1.0f) continue;

                    float tw = 0.5f + 0.5f * std::sin(timeValue * 0.25f + c.phase);
                    float a = c.alpha * (0.85f + 0.15f * tw);

                    float r = c.radius * viewHeight * 0.9f;
                    drawCloudPuffWorld(wx, wy, r, 1.0f, 0.88f, 0.70f, a);
                }
            }
        }

        for (int i = 0; i < (int)birds.size(); i++)
        {
            float flap = 0.5f + 0.5f * std::sin(birds[i].timeValue * 10.0f);
            float bx = xMin + (xMax - xMin) * birds[i].u;
            float by = yMin + (yMax - yMin) * birds[i].v;
            drawBirdWorld(bx, by, birds[i].sizeValue * viewHeight, flap);
        }

        return;
    }

    // ===== NIGHT =====
    shape.gradientRect(
        xMin, xMax, yMin, yMax,
        0.03f, 0.05f, 0.12f,
        0.06f, 0.03f, 0.10f,
        1.0f
    );

    int tileX0 = (int)std::floor(xMin / tileWidth) - 1;
    int tileX1 = (int)std::floor(xMax / tileWidth) + 1;
    int tileY0 = (int)std::floor(yMin / tileHeight) - 1;
    int tileY1 = (int)std::floor(yMax / tileHeight) + 1;

    for (int ix = tileX0; ix <= tileX1; ix++)
    {
        for (int iy = tileY0; iy <= tileY1; iy++)
        {
            float baseX = (float)ix * tileWidth;
            float baseY = (float)iy * tileHeight;

            for (int si = 0; si < (int)stars.size(); si++)
            {
                Star s = stars[si];

                float wx = baseX + s.tileX;
                float wy = baseY + s.tileY;

                if (wx < xMin) continue;
                if (wx > xMax) continue;
                if (wy < yMin) continue;
                if (wy > yMax) continue;

                float tw = 0.5f + 0.5f * std::sin(timeValue * s.speed + s.phase);
                float alpha = s.baseAlpha * (0.75f + 0.25f * tw);

                shape.circle(wx, wy, s.radius, 10, 1.0f, 1.0f, 1.0f, alpha);
            }
        }
    }
    if (limitsEnabled)
{
    drawBoundaryCloudBand(topLimitY, true,  cameraX, viewWidth, viewHeight, 0.65f, 0.68f, 0.72f, 0.22f);
    drawBoundaryCloudBand(bottomLimitY, false, cameraX, viewWidth, viewHeight, 0.65f, 0.68f, 0.72f, 0.22f);
}


    float moonX = cameraX - viewWidth * 0.62f;
    float moonY = cameraY + viewHeight * 0.55f;

    shape.circle(moonX, moonY, 0.22f * viewHeight, 60, 0.85f, 0.88f, 1.0f, 0.10f);
    shape.circle(moonX, moonY, 0.16f * viewHeight, 60, 0.85f, 0.88f, 1.0f, 0.16f);
    shape.circle(moonX, moonY, 0.10f * viewHeight, 70, 0.90f, 0.92f, 1.0f, 0.95f);

    for (int i = 0; i < (int)bats.size(); i++)
    {
        float flap = 0.5f + 0.5f * std::sin(bats[i].timeValue * 7.0f);
        float bx = xMin + (xMax - xMin) * bats[i].u;
        float by = yMin + (yMax - yMin) * bats[i].v;
        drawBatWorld(bx, by, bats[i].sizeValue * viewHeight, flap);
    }

    for (int i = 0; i < (int)fallingStars.size(); i++)
    {
        float t = fallingStars[i].timeValue / fallingStars[i].duration;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float sx = xMin + (xMax - xMin) * (fallingStars[i].u + fallingStars[i].du * t * 0.25f);
        float sy = yMin + (yMax - yMin) * (fallingStars[i].v + fallingStars[i].dv * t * 0.25f);

        float len = viewHeight * 0.25f * (1.0f - t);
        drawFallingStarWorld(sx, sy, fallingStars[i].du, fallingStars[i].dv, len);
    }
}
