#include "Shape.h"

#include <cmath>

Shape shape;

void Shape::rect(float centerX, float centerY, float width, float height,
                 float red, float green, float blue, float alpha)
{
    float halfWidth;
    float halfHeight;

    halfWidth = width * 0.5f;
    halfHeight = height * 0.5f;

    glColor4f(red, green, blue, alpha);
    glBegin(GL_QUADS);
    glVertex2f(centerX - halfWidth, centerY + halfHeight);
    glVertex2f(centerX + halfWidth, centerY + halfHeight);
    glVertex2f(centerX + halfWidth, centerY - halfHeight);
    glVertex2f(centerX - halfWidth, centerY - halfHeight);
    glEnd();
}

void Shape::circle(float centerX, float centerY, float radius, int segments,
                   float red, float green, float blue, float alpha)
{
    if (segments < 12)
    {
        segments = 12;
    }

    glColor4f(red, green, blue, alpha);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);

    int i;
    for (i = 0; i <= segments; i++)
    {
        float angle;
        float px;
        float py;

        angle = (2.0f * 3.14159265f * (float)i) / (float)segments;
        px = centerX + radius * std::cos(angle);
        py = centerY + radius * std::sin(angle);
        glVertex2f(px, py);
    }

    glEnd();
}

void Shape::gradientRect(float xMin, float xMax, float yMin, float yMax,
                         float topRed, float topGreen, float topBlue,
                         float bottomRed, float bottomGreen, float bottomBlue,
                         float alpha)
{
    glBegin(GL_QUADS);

    glColor4f(topRed, topGreen, topBlue, alpha);
    glVertex2f(xMin, yMax);
    glVertex2f(xMax, yMax);

    glColor4f(bottomRed, bottomGreen, bottomBlue, alpha);
    glVertex2f(xMax, yMin);
    glVertex2f(xMin, yMin);

    glEnd();
}

void Shape::triangle(float x1, float y1,
                     float x2, float y2,
                     float x3, float y3,
                     float red, float green, float blue, float alpha)
{
    glColor4f(red, green, blue, alpha);
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}
