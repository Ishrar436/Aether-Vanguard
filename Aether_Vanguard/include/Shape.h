#include <GL/glut.h>

class Shape
{
public:
    void rect(float centerX, float centerY, float width, float height,
              float red, float green, float blue, float alpha = 1.0f);

    void circle(float centerX, float centerY, float radius, int segments = 40,
                float red = 1.0f, float green = 1.0f, float blue = 1.0f, float alpha = 1.0f);

    void gradientRect(float xMin, float xMax, float yMin, float yMax,
                      float topRed, float topGreen, float topBlue,
                      float bottomRed, float bottomGreen, float bottomBlue,
                      float alpha = 1.0f);

    void triangle(float x1, float y1,
                  float x2, float y2,
                  float x3, float y3,
                  float red, float green, float blue, float alpha = 1.0f);
};

// One shared instance so other classes can draw with one-liners:
// shape.circle(...), shape.rect(...), etc.
extern Shape shape;
