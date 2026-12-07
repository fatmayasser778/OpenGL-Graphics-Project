
#include "DrawingAlgorithms.h"
#include <GL/freeglut.h>
#include <cstdlib>

void DrawingAlgorithms::drawBresenhamLine(
    int x1, int y1,
    int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    glBegin(GL_POINTS);

    while (true)
    {
        glVertex2f(x1 * 0.01f, y1 * 0.0142857f);

        if (x1 == x2 && y1 == y2)
            break;

        int error2 = 2 * error;

        if (error2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (error2 < dx)
        {
            error += dx;
            y1 += sy;
        }
    }

    glEnd();
}

void DrawingAlgorithms::drawMidpointCircle(
    int centerX, int centerY,
    int radius)
{
    if (radius <= 0)
    return;
    int x = 0;
    int y = radius;
    int decision = 1 - radius;

    glBegin(GL_POINTS);

    while (x <= y)
    {
        glVertex2f((centerX + x) * 0.01f, (centerY + y) * 0.0142857f);
        glVertex2f((centerX - x) * 0.01f, (centerY + y) * 0.0142857f);
        glVertex2f((centerX + x) * 0.01f, (centerY - y) * 0.0142857f);
        glVertex2f((centerX - x) * 0.01f, (centerY - y) * 0.0142857f);

        glVertex2f((centerX + y) * 0.01f, (centerY + x) * 0.0142857f);
        glVertex2f((centerX - y) * 0.01f, (centerY + x) * 0.0142857f);
        glVertex2f((centerX + y) * 0.01f, (centerY - x) * 0.0142857f);
        glVertex2f((centerX - y) * 0.01f, (centerY - x) * 0.0142857f);

        if (decision < 0)
        {
            decision += 2 * x + 3;
        }
        else
        {
            decision += 2 * (x - y) + 5;
            y--;
        }

        x++;
    }

    glEnd();
}
