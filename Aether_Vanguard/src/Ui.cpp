#include "Ui.h"
#include "Shape.h"

#include <GL/glut.h>
#include <cstdio>
#include <cmath>

namespace
{
    struct RGB { float r,g,b; };

    // 15 cool colors
    const RGB kCoolPalette[15] =
    {
        {0.20f, 0.85f, 0.85f}, // cyan
        {0.25f, 0.70f, 0.95f}, // sky
        {0.35f, 0.55f, 0.95f}, // blue
        {0.45f, 0.45f, 0.95f}, // indigo
        {0.60f, 0.40f, 0.95f}, // purple

        {0.15f, 0.85f, 0.65f}, // teal-green
        {0.10f, 0.70f, 0.55f}, // deep teal
        {0.10f, 0.55f, 0.55f}, // ocean
        {0.30f, 0.60f, 0.75f}, // steel
        {0.55f, 0.65f, 0.90f}, // soft blue

        {0.65f, 0.80f, 0.95f}, // ice
        {0.55f, 0.90f, 0.80f}, // mint
        {0.70f, 0.75f, 0.95f}, // lavender
        {0.80f, 0.55f, 0.95f}, // violet
        {0.40f, 0.90f, 0.95f}  // bright aqua
    };

    static float clampf(float v, float lo, float hi)
    {
        if (v < lo) return lo;
        if (v > hi) return hi;
        return v;
    }

    // RIGHT side panel layout
    static void colorLayout(int winW, int winH,
                            float* outX, float* outYTop,
                            float* outCell, float* outGap,
                            float* outPad, int* outCols, int* outRows,
                            float* outBoxW, float* outBoxH)
    {
        int cols = 3;
        int rows = 5;

        float pad  = 10.0f;
        float gap  = 8.0f;
        float cell = 34.0f;

        float boxW = pad * 2.0f + cols * cell + (cols - 1) * gap;
        float boxH = pad * 2.0f + rows * cell + (rows - 1) * gap + 26.0f;

        // place RIGHT side
        float x = (float)winW - boxW - 22.0f;

        // keep around same vertical region as your theme picker
        float yTop = (float)winH - 230.0f;

        if (outX) *outX = x;
        if (outYTop) *outYTop = yTop;
        if (outCell) *outCell = cell;
        if (outGap) *outGap = gap;
        if (outPad) *outPad = pad;
        if (outCols) *outCols = cols;
        if (outRows) *outRows = rows;
        if (outBoxW) *outBoxW = boxW;
        if (outBoxH) *outBoxH = boxH;
    }
}

Ui::Ui() {}

void Ui::clamp01(float* x)
{
    if (!x) return;
    if (*x < 0.0f) *x = 0.0f;
    if (*x > 1.0f) *x = 1.0f;
}

void Ui::beginUi(int winW, int winH)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
}

void Ui::endUi()
{
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void Ui::getPaletteColor(int index, float* r, float* g, float* b) const
{
    if (!r || !g || !b) return;
    if (index < 0) index = 0;
    if (index > 14) index = 14;

    *r = kCoolPalette[index].r;
    *g = kCoolPalette[index].g;
    *b = kCoolPalette[index].b;
}

void Ui::drawPanel(float x, float y, float w, float h)
{
    glColor4f(0.0f, 0.0f, 0.0f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    glColor4f(1.0f, 1.0f, 1.0f, 0.08f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void Ui::drawText(float x, float y, char* text,
                  float r, float g, float b, float a)
{
    if (!text) return;
    glColor4f(r, g, b, a);
    glRasterPos2f(x, y);

    int i = 0;
    while (text[i] != 0)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
        i++;
    }
}

void Ui::drawBar(float x, float y, float w, float h, float value01,
                 float r, float g, float b, float a)
{
    value01 = clampf(value01, 0.0f, 1.0f);

    glColor4f(1, 1, 1, 0.12f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w * value01, y);
    glVertex2f(x + w * value01, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

// ==================== COLOR PICKER ====================

void Ui::drawColorPicker(int winW, int winH, int selectedIndex, float pulseTimer)
{
    beginUi(winW, winH);

    Shape shape;

    float x, yTop, cell, gap, pad, boxW, boxH;
    int cols, rows;
    colorLayout(winW, winH, &x, &yTop, &cell, &gap, &pad, &cols, &rows, &boxW, &boxH);

    // IMPORTANT FIX: drawPanel expects bottom-left y
    float y = yTop - boxH;

    drawPanel(x, y, boxW, boxH);

    drawText(x + pad, yTop - pad - 16.0f, (char*)"Choose Color", 1, 1, 1, 1);

    float gridTop  = yTop - pad - 30.0f;
    float gridLeft = x + pad;

    float pulse = 0.5f + 0.5f * std::sin(pulseTimer * 3.5f);
    float selA  = 0.55f + 0.35f * pulse;

    int idx = 0;
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            float bx = gridLeft + c * (cell + gap);
            float byTop = gridTop - r * (cell + gap);

            float rr, gg, bb;
            getPaletteColor(idx, &rr, &gg, &bb);

            // square fill
            shape.rect(bx, byTop - cell, cell, cell, rr, gg, bb, 0.95f);

            // border highlight
            float ba = (idx == selectedIndex) ? selA : 0.18f;
            float t = 2.0f;

            shape.rect(bx, byTop - t,          cell, t, 1,1,1, ba);                 // top
            shape.rect(bx, byTop - cell,       cell, t, 1,1,1, ba);                 // bottom
            shape.rect(bx, byTop - cell,       t,    cell, 1,1,1, ba);              // left
            shape.rect(bx + cell - t, byTop - cell, t,    cell, 1,1,1, ba);         // right

            idx++;
        }
    }

    endUi();
}

int Ui::hitTestColorPicker(int winW, int winH, int mouseX, int mouseY)
{
    float uiY = (float)(winH - 1 - mouseY);
    float uiX = (float)mouseX;

    float x, yTop, cell, gap, pad, boxW, boxH;
    int cols, rows;
    colorLayout(winW, winH, &x, &yTop, &cell, &gap, &pad, &cols, &rows, &boxW, &boxH);

    float gridTop  = yTop - pad - 30.0f;
    float gridLeft = x + pad;

    int idx = 0;
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            float bx = gridLeft + c * (cell + gap);
            float byTop = gridTop - r * (cell + gap);

            float left = bx;
            float right = bx + cell;
            float top = byTop;
            float bottom = byTop - cell;

            if (uiX >= left && uiX <= right && uiY >= bottom && uiY <= top)
                return idx;

            idx++;
        }
    }

    return -1;
}

// ==================== THEME PICKER (your existing) ====================

void Ui::themeLayout(int winW, int winH, float* outX, float* outY, float* outS, float* outGap)
{
    float boxS = 66.0f;
    float gap = 14.0f;

    float x = 26.0f;
    float yTop = winH * 0.68f;

    if (outX) *outX = x;
    if (outY) *outY = yTop;
    if (outS) *outS = boxS;
    if (outGap) *outGap = gap;
}

void Ui::drawCircleLine(float cx, float cy, float r, int seg)
{
    if (seg < 12) seg = 12;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < seg; i++)
    {
        float a = 6.2831853f * (float)i / (float)seg;
        glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
    }
    glEnd();
}

void Ui::drawSunIcon(float cx, float cy, float r)
{
    drawCircleLine(cx, cy, r * 0.55f, 28);

    glBegin(GL_LINES);
    for (int i = 0; i < 8; i++)
    {
        float a = 6.2831853f * (float)i / 8.0f;
        float x1 = cx + std::cos(a) * r * 0.72f;
        float y1 = cy + std::sin(a) * r * 0.72f;
        float x2 = cx + std::cos(a) * r * 0.95f;
        float y2 = cy + std::sin(a) * r * 0.95f;
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    }
    glEnd();
}

void Ui::drawSunsetIcon(float cx, float cy, float r)
{
    glBegin(GL_LINES);
    glVertex2f(cx - r * 0.95f, cy - r * 0.05f);
    glVertex2f(cx + r * 0.95f, cy - r * 0.05f);
    glEnd();

    drawCircleLine(cx, cy, r * 0.55f, 28);

    glBegin(GL_LINES);
    for (int i = 0; i < 6; i++)
    {
        float a = 3.1415926f * (float)i / 5.0f;
        float x1 = cx + std::cos(a) * r * 0.72f;
        float y1 = cy + std::sin(a) * r * 0.72f;
        float x2 = cx + std::cos(a) * r * 0.92f;
        float y2 = cy + std::sin(a) * r * 0.92f;
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    }
    glEnd();
}

void Ui::drawMoonIcon(float cx, float cy, float r)
{
    drawCircleLine(cx, cy, r * 0.60f, 30);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 30; i++)
    {
        float a = 6.2831853f * (float)i / 30.0f;
        glVertex2f(cx + r * 0.20f + std::cos(a) * r * 0.55f, cy + std::sin(a) * r * 0.55f);
    }
    glEnd();
}

void Ui::drawThemePicker(int winW, int winH, int selectedIndex, float animT)
{
    beginUi(winW, winH);

    float x, yTop, boxS, gap;
    themeLayout(winW, winH, &x, &yTop, &boxS, &gap);

    float panelW = boxS + 20.0f;
    float panelH = boxS * 3.0f + gap * 2.0f + 20.0f;

    // bottom-left y
    drawPanel(x - 10.0f, yTop - panelH + 10.0f, panelW, panelH);

    for (int i = 0; i < 3; i++)
    {
        float by = yTop - (boxS + gap) * (float)i;
        float bx = x;

        bool sel = (i == selectedIndex);

        if (sel)
        {
            glColor4f(0.0f, 0.9f, 0.0f, 0.22f);
            glBegin(GL_QUADS);
            glVertex2f(bx, by - boxS);
            glVertex2f(bx + boxS, by - boxS);
            glVertex2f(bx + boxS, by);
            glVertex2f(bx, by);
            glEnd();

            glColor4f(0.0f, 1.0f, 0.0f, 0.85f);
        }
        else
        {
            glColor4f(1.0f, 1.0f, 1.0f, 0.20f);
        }

        glBegin(GL_LINE_LOOP);
        glVertex2f(bx, by - boxS);
        glVertex2f(bx + boxS, by - boxS);
        glVertex2f(bx + boxS, by);
        glVertex2f(bx, by);
        glEnd();

        glColor4f(1.0f, 1.0f, 1.0f, sel ? 0.95f : 0.70f);
        glLineWidth(2.0f);

        float cx = bx + boxS * 0.5f;
        float cy = by - boxS * 0.5f;
        float rr = boxS * 0.30f;

        if (i == 0) drawSunIcon(cx, cy, rr);
        if (i == 1) drawSunsetIcon(cx, cy, rr);
        if (i == 2) drawMoonIcon(cx, cy, rr);

        glLineWidth(1.0f);
    }

    endUi();
}

int Ui::hitTestThemePicker(int winW, int winH, int mouseX, int mouseY)
{
    float uiY = (float)(winH - 1 - mouseY);
    float uiX = (float)mouseX;

    float x, yTop, boxS, gap;
    themeLayout(winW, winH, &x, &yTop, &boxS, &gap);

    for (int i = 0; i < 3; i++)
    {
        float by = yTop - (boxS + gap) * (float)i;
        float bx = x;

        float left = bx;
        float right = bx + boxS;
        float top = by;
        float bottom = by - boxS;

        if (uiX >= left && uiX <= right && uiY >= bottom && uiY <= top)
            return i;
    }

    return -1;
}

void Ui::drawStartHintCentered(int winW, int winH, float animT)
{
    beginUi(winW, winH);

    float pulse = 0.5f + 0.5f * std::sin(animT * 3.5f);
    float alpha = 0.55f + 0.45f * pulse;

    float w = 340.0f;
    float h = 58.0f;

    float x = winW * 0.5f - w * 0.5f;
    float y = winH * 0.5f - 140.0f;

    drawPanel(x, y, w, h);

    glColor4f(0.98f, 0.92f, 0.45f, alpha);
    glRasterPos2f(x + 65.0f, y + 22.0f);

    const char* msg = "Press ENTER to Play";
    int i = 0;
    while (msg[i] != 0)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, msg[i]);
        i++;
    }

    endUi();
}

// ==================== YOUR HUD DRAW (unchanged except clamp01 pointer) ====================

void Ui::draw(int winW, int winH,
              int timeSec, int score, int level, int ammo,
              float health01, float gas01,
              bool paused)
{
    clamp01(&health01);
    clamp01(&gas01);

    beginUi(winW, winH);

    float px = 12;
    float py = winH - 72;
    float pw = 380;
    float ph = 60;

    drawPanel(px, py, pw, ph);

    char buf[128];
    std::snprintf(buf, sizeof(buf), "Score: %d   Level: %d   Time: %d", score, level, timeSec);
    drawText(px + 12, py + 36, buf, 0.95f, 0.95f, 0.95f, 0.95f);

    drawBar(px + 12,  py + 12, 120, 10, health01, 0.2f, 0.9f, 0.2f, 0.85f);
    drawBar(px + 148, py + 12, 120, 10, gas01,    0.3f, 0.7f, 1.0f, 0.85f);

    std::snprintf(buf, sizeof(buf), "Ammo: %d", ammo);
    drawText(px + 288, py + 10, buf, 0.95f, 0.95f, 0.95f, 0.95f);

    if (paused)
    {
        drawPanel(winW * 0.5f - 130, winH * 0.5f - 40, 260, 80);
        char ptxt[] = "PAUSED";
        drawText(winW * 0.5f - 35, winH * 0.5f - 2, ptxt, 1, 1, 1, 0.9f);
    }

    endUi();
}

// keep your drawLevelCleared and drawGameOver as-is (they already worked)
void Ui::drawLevelCleared(int winW, int winH, int scoreValue, int timeSec, int levelValue, float animT)
{
    beginUi(winW, winH);

    float w = 520;
    float h = 200;
    float x = winW * 0.5f - w * 0.5f;
    float y = winH * 0.5f - h * 0.5f;

    drawPanel(x, y, w, h);

    char t1[] = "LEVEL CLEARED";
    drawText(x + 170, y + 150, t1, 0.95f, 0.90f, 0.45f, 1.0f);

    char buf[128];
    std::snprintf(buf, sizeof(buf), "Level: %d   Score: %d   Time: %d", levelValue, scoreValue, timeSec);
    drawText(x + 120, y + 108, buf, 0.95f, 0.95f, 0.95f, 0.95f);

    float pulse = 0.5f + 0.5f * std::sin(animT * 3.5f);
    float alpha = 0.55f + 0.45f * pulse;

    char t2[] = "Press ENTER to Continue";
    drawText(x + 140, y + 48, t2, 0.2f, 1.0f, 0.2f, alpha);

    endUi();
}

void Ui::drawGameOver(int winW, int winH, int scoreValue, int timeSec, int levelValue, float animT)
{
    beginUi(winW, winH);

    float w = 520;
    float h = 220;
    float x = winW * 0.5f - w * 0.5f;
    float y = winH * 0.5f - h * 0.5f;

    drawPanel(x, y, w, h);

    char t1[] = "GAME OVER";
    drawText(x + 190, y + 170, t1, 1.0f, 0.35f, 0.35f, 1.0f);

    char buf[128];
    std::snprintf(buf, sizeof(buf), "Level: %d   Score: %d   Time: %d", levelValue, scoreValue, timeSec);
    drawText(x + 120, y + 125, buf, 0.95f, 0.95f, 0.95f, 0.95f);

    float pulse = 0.5f + 0.5f * std::sin(animT * 3.5f);
    float alpha = 0.55f + 0.45f * pulse;

    char t2[] = "Press ENTER to Play Again";
    drawText(x + 125, y + 60, t2, 0.95f, 0.92f, 0.45f, alpha);

    endUi();
}
