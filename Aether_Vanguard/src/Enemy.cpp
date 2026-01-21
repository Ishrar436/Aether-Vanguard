#include "Enemy.h"
#include"MusicManager.h"
#include "Shape.h"

#include <cmath>
#include <cstdlib>
//extern MusicManager music; // This tells the compiler 'music' is defined elsewhere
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

    float clamp01(float value)
    {
        if (value < 0.0f)
        {
            return 0.0f;
        }

        if (value > 1.0f)
        {
            return 1.0f;
        }

        return value;
    }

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

Enemy::Enemy()
{
    kind = 0;

    x = 0.0f;
    y = 0.0f;

    Size = 0.14f;
    red = 1.0f;
    green = 0.3f;
    blue = 0.3f;

    hitRadius = 0.18f;

    timeValue = 0.0f;

    zigAmp = 0.02f;
    zigFreq = 2.0f;
    zigPhase = 0.0f;

    driftAmp = 0.015f;
    driftFreq = 1.3f;
    driftPhase = 0.0f;

    attackBlend = 0.0f;
    hitPhase = 0.0f;
    hitOffsetX = 0.0f;
    hitOffsetY = 0.0f;
    pulseMul = 1.0f;

    // state
    dead = false;
    bossFlag = false;
    hp = 1;
    hpMax = 1;
    damageMul = 1.0f;

    bossR = 0.55f;
    bossG = 0.75f;
    bossB = 0.95f;

    // enemy bullet
    shotAlive = false;
    shootTimer = 0.0f;
    shootCooldownBase = 1.2f;
    shootCooldownJitter = 0.25f;
    shootCooldown = frand(0.8f, 1.6f);

    shotX = 0.0f;
    shotY = 0.0f;
    shotVx = 0.0f;
    shotVy = 0.0f;
    shotLife = 0.0f;
    shotRadius = 0.02f;
    shotJustFired = false;

}
static float randRange(float a, float b)
{
    float t = (float)std::rand() / (float)RAND_MAX;
    return a + (b - a) * t;
}

void Enemy::makeBoss(int hpMaxIn, float damageMulIn, float sizeMulIn,
                     float cr, float cg, float cb)
{
    bossFlag = true;
    hpMax = hpMaxIn;
    hp = hpMaxIn;

    damageMul = damageMulIn;

    Size = Size * sizeMulIn;

    bossR = cr;
    bossG = cg;
    bossB = cb;

    // boss bullet slightly bigger
    shotRadius = 0.055f;
}

Enemy::Enemy(int kindId, float startX, float startY, float sizeValue,
             float redValue, float greenValue, float blueValue)
{
    kind = kindId;

    x = startX;
    y = startY;

    Size = sizeValue;
    red = redValue;
    green = greenValue;
    blue = blueValue;

    hitRadius = Size * 0.90f;

    timeValue = 0.0f;

    zigAmp = frand(0.010f, 0.030f);
    zigFreq = frand(1.3f, 3.0f);
    zigPhase = frand(0.0f, 6.28318f);

    driftAmp = frand(0.006f, 0.020f);
    driftFreq = frand(0.7f, 1.8f);
    driftPhase = frand(0.0f, 6.28318f);

    attackBlend = 0.0f;
    hitPhase = frand(0.0f, 6.28318f);
    hitOffsetX = 0.0f;
    hitOffsetY = 0.0f;
    pulseMul = 1.0f;

    // state
    dead = false;
    bossFlag = false;
    hp = 1;
    hpMax = 1;
    damageMul = 1.0f;

    bossR = red;
    bossG = green;
    bossB = blue;

    // enemy bullet
    shotAlive = false;
    shootTimer = 0.0f;
    shootCooldownBase = 4.0f;
    shootCooldownJitter = 0.0f;
    shootCooldown = shootCooldownBase;

    shotX = x;
    shotY = y;
    shotVx = 0.0f;
    shotVy = 0.0f;
    shotLife = 0.0f;
    shotRadius = Size * 0.16f;
    shotJustFired = false;


}
void Enemy::setShootCooldownParams(float baseSeconds, float jitter01)
{
    shootCooldownBase = baseSeconds;
    shootCooldownJitter = jitter01;

    if (shootCooldownBase < 0.05f) shootCooldownBase = 0.05f;
    if (shootCooldownJitter < 0.0f) shootCooldownJitter = 0.0f;
    if (shootCooldownJitter > 0.5f) shootCooldownJitter = 0.5f;
}

void Enemy::setShotCooldown(float seconds)
{
    shootCooldown = seconds;
    if (shootCooldown < 0.0f) shootCooldown = 0.0f;
}

float Enemy::getX()
{
    return x;
}

float Enemy::getY()
{
    return y;
}

float Enemy::getRadius()
{
    return hitRadius;
}

void Enemy::offset(float dx, float dy)
{
    x = x + dx;
    y = y + dy;
}

bool Enemy::shootAlive()
{
    return shotLife > 0.0f;
}

float Enemy::getShotX()
{
    return shotX;
}

float Enemy::getShotY()
{
    return shotY;
}

float Enemy::getShotRadius()
{
    return shotRadius;
}

void Enemy::killShot()
{
    shotLife = 0.0f;
    shotAlive = false;
}

void Enemy::update(float dt, float targetX, float targetY, float speedScale, float playerRadius)
{
    if (dead) return;
    float toX;
    float toY;
    float dist;

    float dirX;
    float dirY;

    float k;
    float baseSpeed;

    float nearDistance;
    float wantedAttack;

    timeValue = timeValue + dt;

    toX = targetX - x;
    toY = targetY - y;

    dist = std::sqrt(toX * toX + toY * toY);

    dirX = toX;
    dirY = toY;
    normalize2(&dirX, &dirY);

    k = dt * 60.0f;

    baseSpeed = 0.010f;
    baseSpeed = baseSpeed * speedScale;

    nearDistance = hitRadius + playerRadius + 0.010f;
    wantedAttack = 0.0f;

    if (dist <= nearDistance)
    {
        wantedAttack = 1.0f;
        baseSpeed = 0.0f;
    }

    // zigzag (perpendicular to chase direction)
    float perpX;
    float perpY;
    float zig;

    perpX = -dirY;
    perpY = dirX;

    zig = std::sin(timeValue * zigFreq + zigPhase) * zigAmp;

    // drift (small smooth offsets)
    float driftX;
    float driftY;

    driftX = std::sin(timeValue * driftFreq + driftPhase) * driftAmp;
    driftY = std::cos(timeValue * driftFreq + driftPhase) * driftAmp;

    x = x + (dirX * baseSpeed + perpX * zig + driftX) * k;
    y = y + (dirY * baseSpeed + perpY * zig + driftY) * k;

    // hit animation blend
    attackBlend = attackBlend + (wantedAttack - attackBlend) * clamp01(dt * 10.0f);

    hitPhase = hitPhase + dt * (6.0f + 10.0f * attackBlend);

    hitOffsetX = std::sin(hitPhase) * 0.010f * attackBlend;
    hitOffsetY = std::cos(hitPhase * 0.7f) * 0.010f * attackBlend;

    pulseMul = 1.0f + 0.10f * attackBlend * (0.5f + 0.5f * std::sin(hitPhase * 1.3f));

    // === enemy bullet update ===
    if (shootCooldown > 0.0f)
    {
        shootCooldown = shootCooldown - dt;
    }

    if (shotLife > 0.0f)
    {
        shotX = shotX + shotVx * k;
        shotY = shotY + shotVy * k;
        shotLife = shotLife - dt;

        if (shotLife < 0.0f)
        {
            shotLife = 0.0f;
        }
    }

    if (shotLife <= 0.0f)
    {
        if (shootCooldown <= 0.0f)
        {

            float bx;
            float by;
            float bulletDirX;
            float bulletDirY;
            float bulletSpeed;

            bx = x;
            by = y;

            bulletDirX = targetX - bx;
            bulletDirY = targetY - by;
            normalize2(&bulletDirX, &bulletDirY);

            bulletSpeed = 0.15f;
            bulletSpeed = bulletSpeed * speedScale;

            shotX = bx;
            shotY = by;
            shotVx = bulletDirX * bulletSpeed;
            shotVy = bulletDirY * bulletSpeed;
            shotLife = 3.0f;
            shotJustFired = true;

            float lo = shootCooldownBase * (1.0f - shootCooldownJitter);
float hi = shootCooldownBase * (1.0f + shootCooldownJitter);
if (hi < lo) hi = lo;
shootCooldown = frand(lo, hi);

        }
    }
}
bool Enemy::consumeShotJustFired()
{
    if (shotJustFired)
    {
        shotJustFired = false;
        return true;
    }
    return false;
}

void Enemy::drawShot()
{
    if (shotLife <= 0.0f)
    {
        return;
    }

    if (!bossFlag)
    {
        // Regular enemy bullet: keep the original warm glow
        shape.circle(shotX, shotY, shotRadius * 2.0f, 14, 0.80f, 0.20f, 0.10f, 0.75f);
        shape.circle(shotX, shotY, shotRadius * 1.3f, 14, 1.00f, 0.40f, 0.10f, 0.85f);
        shape.circle(shotX, shotY, shotRadius,        14, 1.00f, 0.90f, 0.60f, 0.95f);
        return;
    }

    // Boss bullet: different design (diamond)
    float r = shotRadius;

    shape.circle(shotX, shotY, r * 1.55f, 26, bossR, bossG, bossB, 0.22f);

    // diamond (two triangles)
    float x1 = shotX;
    float y1 = shotY + r * 1.40f;
    float x2 = shotX + r * 1.10f;
    float y2 = shotY;
    float x3 = shotX;
    float y3 = shotY - r * 1.40f;
    float x4 = shotX - r * 1.10f;
    float y4 = shotY;

    // fill
    shape.triangle(x1, y1, x2, y2, x3, y3, bossR, bossG, bossB, 0.95f);
    shape.triangle(x1, y1, x3, y3, x4, y4, bossR, bossG, bossB, 0.95f);

    // core
    shape.circle(shotX, shotY, r * 0.38f, 18, 1.0f, 1.0f, 1.0f, 0.85f);

}

void Enemy::drawBossHpBar(float px, float py, float bodySize)

{
    float hp01 = 0.0f;
    if (hpMax > 0) hp01 = (float)hp / (float)hpMax;
    if (hp01 < 0.0f) hp01 = 0.0f;
    if (hp01 > 1.0f) hp01 = 1.0f;

    float barW = bodySize * 1.35f;
    float barH = bodySize * 0.16f;

    float barX = px - barW * 0.5f;
    float barY = py + bodySize * 0.75f;

    // border
    shape.rect(barX, barY, barW, barH, 0, 0, 0, 0.40f);
    shape.rect(barX + 0.01f, barY + 0.01f, barW - 0.02f, barH - 0.02f, 1, 1, 1, 0.10f);

    // fill
    shape.rect(barX + 0.01f, barY + 0.01f,
               (barW - 0.02f) * hp01, barH - 0.02f,
               0.20f, 1.0f, 0.35f, 0.85f);
}

void Enemy::drawRegular()
{
    float px = x + hitOffsetX;
    float py = y + hitOffsetY;
    float bodySize = Size * pulseMul;

    if (kind == 0)
    {
        // spiky orb
        shape.circle(px, py, bodySize * 0.60f, 26, red, green, blue, 0.95f);

        float spikeLen = bodySize * 0.85f;
        for (int i = 0; i < 6; i++)
        {
            float ang = (float)i * (6.28318f / 6.0f);

            float ax = px + std::cos(ang) * spikeLen;
            float ay = py + std::sin(ang) * spikeLen;

            float bx = px + std::cos(ang + 0.35f) * (bodySize * 0.55f);
            float by = py + std::sin(ang + 0.35f) * (bodySize * 0.55f);

            float cx = px + std::cos(ang - 0.35f) * (bodySize * 0.55f);
            float cy = py + std::sin(ang - 0.35f) * (bodySize * 0.55f);

            shape.triangle(ax, ay, bx, by, cx, cy, red, green, blue, 0.55f);
        }
    }
    else if (kind == 1)
    {
        // drone
        shape.rect(px, py, bodySize * 1.2f, bodySize * 0.75f, red, green, blue, 0.95f);

        shape.circle(px - bodySize * 0.25f, py + bodySize * 0.05f, bodySize * 0.10f, 18,
                     0.05f, 0.05f, 0.05f, 0.95f);
        shape.circle(px + bodySize * 0.25f, py + bodySize * 0.05f, bodySize * 0.10f, 18,
                     0.05f, 0.05f, 0.05f, 0.95f);

        shape.rect(px, py - bodySize * 0.10f, bodySize * 0.55f, bodySize * 0.10f,
                   0.12f, 0.12f, 0.12f, 0.95f);
    }
    else
    {
        // jelly
        shape.circle(px, py, bodySize * 0.65f, 28, red, green, blue, 0.90f);
        shape.rect(px, py - bodySize * 0.55f, bodySize * 1.1f, bodySize * 0.55f,
                   red * 0.9f, green * 0.9f, blue * 0.9f, 0.75f);

        shape.circle(px - bodySize * 0.25f, py + bodySize * 0.15f, bodySize * 0.09f, 16,
                     0.10f, 0.10f, 0.10f, 0.95f);
        shape.circle(px + bodySize * 0.25f, py + bodySize * 0.15f, bodySize * 0.09f, 16,
                     0.10f, 0.10f, 0.10f, 0.95f);
    }
}

void Enemy::drawBoss()
{
    float px = x + hitOffsetX;
    float py = y + hitOffsetY;
    float bodySize = Size * pulseMul;

    // distinct boss look: halo + core + spikes
    shape.circle(px, py, bodySize * 0.95f, 36, bossR, bossG, bossB, 0.20f);
    shape.circle(px, py, bodySize * 0.70f, 36, bossR, bossG, bossB, 0.95f);
    shape.circle(px, py, bodySize * 0.42f, 28, 0.08f, 0.08f, 0.10f, 0.75f);

    float spikeLen = bodySize * 1.05f;
    for (int i = 0; i < 8; i++)
    {
        float ang = (float)i * (6.28318f / 8.0f);

        float ax = px + std::cos(ang) * spikeLen;
        float ay = py + std::sin(ang) * spikeLen;

        float bx = px + std::cos(ang + 0.25f) * (bodySize * 0.65f);
        float by = py + std::sin(ang + 0.25f) * (bodySize * 0.65f);

        float cx = px + std::cos(ang - 0.25f) * (bodySize * 0.65f);
        float cy = py + std::sin(ang - 0.25f) * (bodySize * 0.65f);

        shape.triangle(ax, ay, bx, by, cx, cy, bossR, bossG, bossB, 0.55f);
    }

    // eyes
    shape.circle(px - bodySize * 0.18f, py + bodySize * 0.08f, bodySize * 0.08f, 18, 0, 0, 0, 0.85f);
    shape.circle(px + bodySize * 0.18f, py + bodySize * 0.08f, bodySize * 0.08f, 18, 0, 0, 0, 0.85f);
    shape.circle(px - bodySize * 0.18f, py + bodySize * 0.08f, bodySize * 0.04f, 18, 1, 1, 1, 0.75f);
    shape.circle(px + bodySize * 0.18f, py + bodySize * 0.08f, bodySize * 0.04f, 18, 1, 1, 1, 0.75f);

    drawBossHpBar(px, py, bodySize);
}

void Enemy::draw()
{
    if (dead) return;

    if (!bossFlag)
    {
        drawRegular();
    }
    else
    {
        drawBoss();
    }
}
void Enemy::updateShot(float dt)
{
    if (shotLife <= 0.0f) { shotAlive = false; return; }

    shotLife -= dt;
    if (shotLife <= 0.0f)
    {
        shotLife = 0.0f;
        shotAlive = false;
        return;
    }

    float frameScale = dt * 60.0f;
    shotX += shotVx * frameScale;
    shotY += shotVy * frameScale;
}

int Enemy::checkShotHitPlayer(float px, float py, float pr)
{
    if (shotLife <= 0.0f) { shotAlive = false; return 0; }

    float dx = px - shotX;
    float dy = py - shotY;
    float rr = pr + shotRadius;

    if (dx * dx + dy * dy <= rr * rr)
    {
        shotLife = 0.0f;
        shotAlive = false;
        return 1;
    }
    return 0;
}


bool Enemy::applyBulletHit(int dmg)
{
    MusicManager music;
    if (dead) return false;

    if (!bossFlag)
    {
        music.playEnemydeadSound();
        dead = true;
        return true;

    }

    hp -= dmg;
    if (hp <= 0)
    {
        music.playEnemydeadSound();
        hp = 0;
        dead = true;
        return true;

    }
    return false;
}
