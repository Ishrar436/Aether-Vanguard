
class Player
{
public:
    Player(float startX, float startY);

    void Move(float dx, float dy);
    void update(float dt, float dx, float dy, bool gasOn);
    void draw();

    float collisionRadius();

    void setAimTargetWorld(float worldX, float worldY);
    void getAimDir(float* outX, float* outY);
    void getMuzzleWorld(float* outX, float* outY);
    void onShoot();
    void onHit();


    float x;
    float y;
    float speed;
    void setTint(float r, float g, float b);
    float tintR, tintG, tintB;




private:
    float bodyScale;

    int faceDir;
    float moveDirX;
    float moveDirY;

    int gasActive;

    float armAngleDeg;
    float aimTargetX;
    float aimTargetY;

    float shotPulse;
    float hitPulse;


    float floatTime;
    float leanValue;
    float moveAnim;
    float fallAnim;


    void clampArmAngle();
};
