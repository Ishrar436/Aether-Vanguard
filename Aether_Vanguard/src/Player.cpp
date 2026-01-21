#include "Player.h"

#include "Shape.h"

#include <cmath>


namespace
{
    float clampFloat(float value, float low, float high)
    {
        if (value < low)
        {
            return low;
        }
        if (value > high)
        {
            return high;
        }
        return value;
    }

    void normalize2(float* vx, float* vy)
{
    if (vx == 0 || vy == 0)
    {
        return;
    }

    float x;
    float y;
    float len;

    x = *vx;
    y = *vy;

    if (x == 0.0f && y == 0.0f)
    {
        return;
    }

    len = std::sqrt(x * x + y * y);

    if (len < 0.00001f)
    {
        *vx = 1.0f;
        *vy = 0.0f;
        return;
    }

    *vx = x / len;
    *vy = y / len;
}


    float radToDeg(float r)
    {
        return r * 57.2957795f;
    }

    float degToRad(float d)
    {
        return d * 0.0174532925f;
    }

    float normalizeAngleDeg(float deg)
    {
        while (deg > 180.0f)
        {
            deg = deg - 360.0f;
        }
        while (deg < -180.0f)
        {
            deg = deg + 360.0f;
        }
        return deg;
    }
}


Player::Player(float startX, float startY)
{
    x = startX;
    y = startY;

    speed = 0.025f;

    bodyScale = 1.0f;

    faceDir = 1;
    moveDirX = 1.0f;
    moveDirY = 0.0f;

    gasActive = 0;
    hitPulse = 0.0f;


    armAngleDeg = 0.0f;
    aimTargetX = x + 1.0f;
    aimTargetY = y;

    shotPulse = 0.0f;
    floatTime = 0.0f;
    leanValue = 0.0f;
    tintR = 0.20f;
    tintG = 0.85f;
    tintB = 0.85f;
}
void Player::setTint(float r, float g, float b)
{
    tintR = r;
    tintG = g;
    tintB = b;
}

float Player::collisionRadius()
{
    return 0.11f * bodyScale;
}
void Player::onHit()
{
    hitPulse = 1.0f;
}

void Player::Move(float dx, float dy)
{
    x = x + dx;
    y = y + dy;

    if (dx > 0.0001f)
    {
        faceDir = 1;
    }
    else if (dx < -0.0001f)
    {
        faceDir = -1;
    }
}

void Player::clampArmAngle()
{
    float dx;
    float dy;

    dx = aimTargetX - x;
    dy = aimTargetY - y;

    float angDeg;
    angDeg = std::atan2(dy, dx) * 57.2957795f;

    if (faceDir < 0)
    {
        // facing LEFT: keep angle around 180 (left hemisphere)
        if (angDeg > 0.0f)
        {
            angDeg = angDeg - 360.0f;
        }

        // clamp near 180 +/- 70 => [-250, -110]
        if (angDeg > -110.0f)
        {
            angDeg = -110.0f;
        }
        else
        {
            if (angDeg < -250.0f)
            {
                angDeg = -250.0f;
            }
        }
    }
    else
    {
        // facing RIGHT: clamp around 0 => [-70, +70]
        if (angDeg > 70.0f)
        {
            angDeg = 70.0f;
        }
        else
        {
            if (angDeg < -70.0f)
            {
                angDeg = -70.0f;
            }
        }
    }

    armAngleDeg = angDeg;
}


void Player::setAimTargetWorld(float targetX, float targetY)
{
    aimTargetX = targetX;
    aimTargetY = targetY;
    clampArmAngle();
}


void Player::getAimDir(float* outX, float* outY)
{
    float ang;
    float vx;
    float vy;

    if (outX == 0 || outY == 0)
    {
        return;
    }

    ang = degToRad(armAngleDeg);
    vx = std::cos(ang);
    vy = std::sin(ang);

    *outX = vx;
    *outY = vy;
}

void Player::getMuzzleWorld(float* outX, float* outY)
{
    float handX;
    float handY;

    float gunLen;
    float ax;
    float ay;

    if (outX == 0 || outY == 0)
    {
        return;
    }

    // Hand anchor near upper body
    handX = x + (float)faceDir * (0.08f * bodyScale);
    handY = y + 0.02f * bodyScale;

    gunLen = 0.11f * bodyScale;

    getAimDir(&ax, &ay);

    *outX = handX + ax * gunLen;
    *outY = handY + ay * gunLen;
}

void Player::onShoot()
{
    shotPulse = 1.0f;
}

void Player::update(float dt, float dx, float dy, bool gasOn)
{
    floatTime = floatTime + dt;

    if (gasOn)
    {
        gasActive = 1;
    }
    else
    {
        gasActive = 0;
    }

    // Movement dir for flame (opposite direction)
    if (gasOn)
    {
        moveDirX = -dx;
        moveDirY = -dy;

        if (std::fabs(moveDirX) < 0.0001f && std::fabs(moveDirY) < 0.0001f)
        {
            moveDirX = 0.0f;
            moveDirY = -1.0f;
        }

        normalize2(&moveDirX, &moveDirY);
    }
    else
    {
        moveDirX = 0.0f;
        moveDirY = 0.0f;
    }

    // Lean toward movement direction
    float leanTarget;
    leanTarget = clampFloat(dx * 120.0f, -1.0f, 1.0f);

    leanValue = leanValue + (leanTarget - leanValue) * clampFloat(dt * 8.0f, 0.0f, 1.0f);

    // Smooth animation states
    float moveAmount;
    moveAmount = std::fabs(dx) + std::fabs(dy);

    float moveTarget;
    moveTarget = clampFloat(moveAmount * 60.0f, 0.0f, 1.0f);

    moveAnim = moveAnim + (moveTarget - moveAnim) * clampFloat(dt * 10.0f, 0.0f, 1.0f);

    float fallTarget;
    fallTarget = 0.0f;

    if (!gasOn)
    {
        if (dy < 0.0f)
        {
            fallTarget = clampFloat((-dy) * 120.0f, 0.0f, 1.0f);
        }
    }

    fallAnim = fallAnim + (fallTarget - fallAnim) * clampFloat(dt * 6.0f, 0.0f, 1.0f);

    // keep aim clamped as camera moves
    clampArmAngle();

    if (shotPulse > 0.0f)
    {
        shotPulse = shotPulse - dt * 3.0f;
        if (shotPulse < 0.0f)
        {
            shotPulse = 0.0f;
        }
    }
    if (hitPulse > 0.0f)
    {
        hitPulse = hitPulse - dt * 4.5f;
        if (hitPulse < 0.0f)
        {
            hitPulse = 0.0f;
        }
    }

}


void Player::draw()
{
    float bodyScale;
    bodyScale = 1.0f;

    bool mirrored;
    mirrored = false;

    if (faceDir < 0)
    {
        mirrored = true;
    }

    glPushMatrix();

    glTranslatef(x, y, 0.0f);

    if (mirrored)
    {
        glScalef(-1.0f, 1.0f, 1.0f);
    }
    float bobY;
    bobY = std::sin(floatTime * 10.0f) * (0.010f * moveAnim);

    float tiltDeg;
    tiltDeg = leanValue * 6.0f + (-4.0f * fallAnim);

    float fallDrop;
    fallDrop = -0.020f * fallAnim;

    glTranslatef(0.0f, bobY + fallDrop, 0.0f);
    glRotatef(tiltDeg, 0.0f, 0.0f, 1.0f);


    // -------------------------
    // Body
    // -------------------------
    shape.rect(0.00f, 0.00f, 0.18f * bodyScale, 0.26f * bodyScale,
               tintR, tintG, tintB,  0.98f);

    // Chest highlight
    shape.rect(0.00f, 0.03f * bodyScale, 0.14f * bodyScale, 0.20f * bodyScale,
              tintR, tintG, tintB,  0.30f);

    if (hitPulse > 0.0f)
    {
        float glowA;
        glowA = 0.55f * hitPulse;

        shape.rect(0.0f, 0.0f, 0.12f * bodyScale, 0.18f * bodyScale,
                   1.0f, 1.0f, 1.0f, glowA);
    }


    // -------------------------
    // Head + visor
    // -------------------------
    shape.circle(0.00f, 0.17f * bodyScale, 0.070f * bodyScale, 24,
                tintR, tintG, tintB,  1.00f);

    shape.circle(0.020f * bodyScale, 0.18f * bodyScale, 0.036f * bodyScale, 18,
                 tintR, tintG, tintB,  0.75f);

    shape.circle(0.030f * bodyScale, 0.19f * bodyScale, 0.018f * bodyScale, 18,
                 1.00f, 1.00f, 1.00f, 0.55f);

    // -------------------------
    // Legs
    // -------------------------
    float step;
    step = std::sin(floatTime * 12.0f) * (0.018f * moveAnim);

    float legLift;
    legLift = 0.040f * fallAnim;

    shape.rect(-0.040f * bodyScale, (-0.18f * bodyScale) + step + legLift, 0.050f * bodyScale, 0.10f * bodyScale,
               tintR, tintG, tintB,  0.98f);

    shape.rect( 0.040f * bodyScale, (-0.18f * bodyScale) - step + legLift, 0.050f * bodyScale, 0.10f * bodyScale,
               tintR, tintG, tintB,  0.98f);

    // -------------------------
    // Jetpack (high contrast)
    // -------------------------
    shape.rect(-0.090f * bodyScale, 0.00f, 0.070f * bodyScale, 0.175f * bodyScale,
               0.02f, 0.02f, 0.03f, 0.90f);

    shape.rect(-0.090f * bodyScale, 0.00f, 0.062f * bodyScale, 0.165f * bodyScale,
               0.95f, 0.35f, 0.10f, 0.98f);

    shape.rect(-0.090f * bodyScale, 0.02f * bodyScale, 0.020f * bodyScale, 0.150f * bodyScale,
               0.98f, 0.92f, 0.85f, 0.80f);

    shape.rect(-0.075f * bodyScale, 0.045f * bodyScale, 0.022f * bodyScale, 0.020f * bodyScale,
               0.25f, 0.95f, 1.00f, 0.75f);

    shape.circle(-0.102f * bodyScale, -0.080f * bodyScale, 0.018f * bodyScale, 16,
                 0.18f, 0.18f, 0.22f, 0.98f);

    shape.circle(-0.078f * bodyScale, -0.080f * bodyScale, 0.018f * bodyScale, 16,
                 0.18f, 0.18f, 0.22f, 0.98f);

    shape.circle(-0.102f * bodyScale, -0.080f * bodyScale, 0.009f * bodyScale, 14,
                 0.95f, 0.95f, 1.00f, 0.90f);

    shape.circle(-0.078f * bodyScale, -0.080f * bodyScale, 0.009f * bodyScale, 14,
                 0.95f, 0.95f, 1.00f, 0.90f);
    shape.circle(-0.102f * bodyScale, -0.080f * bodyScale, 0.009f * bodyScale, 14,
             0.95f, 0.95f, 1.00f, 0.90f);
    shape.circle(-0.078f * bodyScale, -0.080f * bodyScale, 0.009f * bodyScale, 14,
             0.95f, 0.95f, 1.00f, 0.90f);
    if (gasActive)
    {
        float fx;
        float fy;

        fx = moveDirX;
        fy = moveDirY;


        if (mirrored)
        {
            fx = -fx;
        }

        if (std::fabs(fx) < 0.0001f && std::fabs(fy) < 0.0001f)
        {
            fx = 0.0f;
            fy = -1.0f;
        }

        float pulse;
        pulse = 0.5f + 0.5f * std::sin(floatTime * 22.0f);

        float len;
        float wid;

        len = (0.18f * bodyScale) * (0.75f + 0.60f * pulse);
        wid = (0.028f * bodyScale);

        float px;
        float py;

        px = -fy;
        py = fx;

        float n1x;
        float n1y;
        float n2x;
        float n2y;

        n1x = -0.102f * bodyScale;
        n1y = -0.120f * bodyScale;

        n2x = -0.078f * bodyScale;
        n2y = -0.120f * bodyScale;

        // outer red
        shape.triangle(n1x + px * wid, n1y + py * wid,
                       n1x - px * wid, n1y - py * wid,
                       n1x + fx * len, n1y + fy * len,
                       1.00f, 0.18f, 0.05f, 0.55f);

        shape.triangle(n2x + px * wid, n2y + py * wid,
                       n2x - px * wid, n2y - py * wid,
                       n2x + fx * len, n2y + fy * len,
                       1.00f, 0.18f, 0.05f, 0.55f);

        // inner yellow core
        shape.triangle(n1x + px * wid * 0.50f, n1y + py * wid * 0.50f,
                       n1x - px * wid * 0.50f, n1y - py * wid * 0.50f,
                       n1x + fx * len * 0.55f, n1y + fy * len * 0.55f,
                       1.00f, 0.92f, 0.25f, 0.80f);

        shape.triangle(n2x + px * wid * 0.50f, n2y + py * wid * 0.50f,
                       n2x - px * wid * 0.50f, n2y - py * wid * 0.50f,
                       n2x + fx * len * 0.55f, n2y + fy * len * 0.55f,
                       1.00f, 0.92f, 0.25f, 0.80f);
    }


    // -------------------------
    // Arm + Gun (aim)
    // -------------------------
    float drawArmAngleDeg;
    drawArmAngleDeg = armAngleDeg;

    if (mirrored)
    {
        drawArmAngleDeg = 180.0f - armAngleDeg;
    }

    while (drawArmAngleDeg > 180.0f)
    {
        drawArmAngleDeg = drawArmAngleDeg - 360.0f;
    }

    while (drawArmAngleDeg < -180.0f)
    {
        drawArmAngleDeg = drawArmAngleDeg + 360.0f;
    }

    glPushMatrix();

    glTranslatef(0.070f * bodyScale, 0.055f * bodyScale, 0.0f);
    glRotatef(drawArmAngleDeg, 0.0f, 0.0f, 1.0f);

    // Arm
    shape.rect(0.040f * bodyScale, 0.00f, 0.090f * bodyScale, 0.030f * bodyScale,
               tintR, tintG, tintB,  0.98f);

    // Gun dimensions
    float gunLen;
    gunLen = 0.135f * bodyScale;

    float gunThick;
    gunThick = 0.040f * bodyScale;

    // Outline
    shape.rect(gunLen * 0.46f, 0.00f, gunLen * 1.02f, gunThick * 1.20f,
               0.02f, 0.02f, 0.03f, 0.85f);

    // Main body (bright)
    shape.rect(gunLen * 0.46f, 0.00f, gunLen * 0.92f, gunThick,
              tintR, tintG, tintB, 0.95f);

    // Rail highlight
    shape.rect(gunLen * 0.42f, gunThick * 0.30f, gunLen * 0.70f, gunThick * 0.35f,
               0.95f, 0.95f, 1.00f, 0.90f);

    // Tip core
    shape.circle(gunLen * 1.02f, 0.00f, gunThick * 0.22f, 16,
                 1.00f, 1.00f, 1.00f, 0.95f);

    // Muzzle glow (direction becomes obvious)
    shape.circle(gunLen * 1.02f, 0.00f, gunThick * 0.55f, 16,
                 0.25f, 0.95f, 1.00f, 0.30f);

    shape.circle(gunLen * 1.02f, 0.00f, gunThick * 0.30f, 16,
                 1.00f, 1.00f, 1.00f, 0.65f);





    glPopMatrix();

    glPopMatrix();
}
