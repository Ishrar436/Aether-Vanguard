#ifndef UI_H
#define UI_H

class Ui
{
public:
    Ui();

    void draw(int winW, int winH,
              int timeSec, int score, int level, int ammo,
              float health01, float gas01,
              bool paused);

    void drawLevelCleared(int winW, int winH, int scoreValue, int timeSec, int levelValue, float animT);
    void drawGameOver(int winW, int winH, int scoreValue, int timeSec, int levelValue, float animT);

    // Theme picker (left)
    void drawThemePicker(int winW, int winH, int selectedIndex, float animT);
    int  hitTestThemePicker(int winW, int winH, int mouseX, int mouseY);

    // Start hint
    void drawStartHintCentered(int winW, int winH, float animT);

    // Color picker (RIGHT)
    void drawColorPicker(int winW, int winH, int selectedIndex, float pulseTimer);
    int  hitTestColorPicker(int winW, int winH, int mouseX, int mouseY);
    void getPaletteColor(int index, float* r, float* g, float* b) const;

private:
    void beginUi(int winW, int winH);
    void endUi();

    void clamp01(float* x);

    void drawPanel(float x, float y, float w, float h);
    void drawBar(float x, float y, float w, float h, float value01,
                 float r, float g, float b, float a);

    void drawText(float x, float y, char* text,
                  float r, float g, float b, float a);

    void drawAmmoIcon(float x, float y);

    void drawCircleLine(float cx, float cy, float r, int seg);
    void drawSunIcon(float cx, float cy, float r);
    void drawSunsetIcon(float cx, float cy, float r);
    void drawMoonIcon(float cx, float cy, float r);

    void themeLayout(int winW, int winH, float* outX, float* outY, float* outS, float* outGap);
};

#endif
