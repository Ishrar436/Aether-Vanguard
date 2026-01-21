#pragma once

class Enemy
{
public:
    Enemy();
    Enemy(int kindId, float startX, float startY, float sizeValue,
          float redValue, float greenValue, float blueValue);

    void update(float dt, float targetX, float targetY, float speedScale, float playerRadius);
    // draw(): keeps existing call-sites working
    // Regular enemies keep your original 3 designs.
    // Boss uses a separate design + HP bar.
    void draw();

    // As you requested: two draw methods
    void drawRegular();
    void drawBoss();
    bool dead;


    float getX();
    float getY();
    float getRadius();

    void offset(float dx, float dy);
    bool shootAlive();

    // One bullet per enemy
    bool shotAlive;
    float getShotX();
    float getShotY();
    float getShotRadius();
    void killShot();

    void drawShot();
    void updateShot(float dt);
    int  checkShotHitPlayer(float px, float py, float pr);

    // NEW: controlled from EnemyManager / LevelManager
    void setShootCooldownParams(float baseSeconds, float jitter01);
    void setShotCooldown(float seconds);
    // boss config
    void makeBoss(int hpMaxIn, float damageMulIn, float sizeMulIn,
                  float cr, float cg, float cb);

    bool isBoss() const { return bossFlag; }
    float getDamageMul() const { return damageMul; }
    int  getHp() const { return hp; }
    int  getHpMax() const { return hpMax; }
    int  takeShotJustFired();
    float shootTimer;
    float shootCooldown;
    bool applyBulletHit(int dmg);
    bool consumeShotJustFired();


private:
    void drawBossHpBar(float px, float py, float bodySize);
    int kind;

    float x;
    float y;

    float Size;
    float red;
    float green;
    float blue;

    float hitRadius;

    float timeValue;

    float zigAmp;
    float zigFreq;
    float zigPhase;

    float driftAmp;
    float driftFreq;
    float driftPhase;

    float attackBlend;
    float hitPhase;
    float hitOffsetX;
    float hitOffsetY;
    float pulseMul;

    // enemy bullet state
    float shotX;
    float shotY;
    float shotVx;
    float shotVy;
    float shotLife;
    float shotRadius;
    int shotJustFired;


    // NEW
    float shootCooldownBase;
    float shootCooldownJitter;
    // player bullets hit enemy
   // returns true if died
   bool  bossFlag;
    int   hp;
    int   hpMax;
    float damageMul;

    // boss color
    float bossR;
    float bossG;
    float bossB;




};
