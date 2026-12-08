
#include "Renderer.h"
#include "Transform2D.h"
#include "algorithms/DrawingAlgorithms.h"
#include <GL/freeglut.h>
#include <cmath>

namespace
{
    void drawTransformedVertex(const float matrix[3][3], float x, float y)
    {
        const Transform2D::Point transformed =
            Transform2D::applyMatrix(matrix, Transform2D::Point{x, y});
        glVertex2f(transformed.x, transformed.y);
    }
}

void Renderer::drawBackground()
{
    // Draw stars using GL_POINTS.
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(3.0f);

    glBegin(GL_POINTS);

        glVertex2f(-0.8f, 0.7f);
        glVertex2f(-0.5f, 0.4f);
        glVertex2f(-0.2f, 0.8f);
        glVertex2f(0.1f, 0.5f);
        glVertex2f(0.4f, 0.85f);
        glVertex2f(0.7f, 0.6f);
        glVertex2f(0.85f, 0.2f);
        glVertex2f(-0.7f, 0.1f);
        glVertex2f(0.3f, -0.2f);
        glVertex2f(-0.1f, -0.4f);

    glEnd();

    // Draw space streaks using GL_LINES.
    glColor3f(0.3f, 0.4f, 0.8f);
    glLineWidth(1.5f);

    glBegin(GL_LINES);

        glVertex2f(-0.9f, 0.5f);
        glVertex2f(-0.85f, 0.5f);

        glVertex2f(0.5f, 0.2f);
        glVertex2f(0.6f, 0.2f);

        glVertex2f(-0.4f, -0.1f);
        glVertex2f(-0.3f, -0.1f);

    glEnd();
}

void Renderer::drawSpaceship(float x)
{
    glPushMatrix();

    glTranslatef(x, -0.65f, 0.0f);
    glRotatef(-8.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.1f, 1.0f, 1.0f);

    // Draw spaceship using GL_TRIANGLES.
    glColor3f(0.2f, 0.6f, 1.0f);

    glBegin(GL_TRIANGLES);

        glVertex2f(0.0f, 0.15f);
        glVertex2f(-0.12f, -0.12f);
        glVertex2f(0.12f, -0.12f);

    glEnd();

    // Draw spaceship detail using Bresenham Line Algorithm.
    glColor3f(1.0f, 1.0f, 0.4f);
    glPointSize(3.0f);

    DrawingAlgorithms::drawBresenhamLine(-8, -2, 8, -2);

    glPopMatrix();
}

void Renderer::drawGem(float x, float y)
{
    const float angle = 20.0f * 3.14159265358979323846f / 180.0f;
    const float cosine = std::cos(angle);
    const float sine = std::sin(angle);
    const float scaleX = 1.15f;
    const float scaleY = 0.85f;
    const float transform[3][3] = {
        {cosine * scaleX, -sine * scaleY, x},
        {sine * scaleX, cosine * scaleY, y},
        {0.0f, 0.0f, 1.0f}
    };

    // Draw the filled diamond using GL_QUADS.
    glColor3f(0.1f, 0.8f, 1.0f);

    glBegin(GL_QUADS);

        drawTransformedVertex(transform, 0.0f, 0.10f);
        drawTransformedVertex(transform, 0.10f, 0.0f);
        drawTransformedVertex(transform, 0.0f, -0.10f);
        drawTransformedVertex(transform, -0.10f, 0.0f);

    glEnd();

    // Draw the diamond outline using GL_LINE_LOOP.
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_LINE_LOOP);

        drawTransformedVertex(transform, 0.0f, 0.10f);
        drawTransformedVertex(transform, 0.10f, 0.0f);
        drawTransformedVertex(transform, 0.0f, -0.10f);
        drawTransformedVertex(transform, -0.10f, 0.0f);

    glEnd();
}

void Renderer::drawRubyHeart(float x, float y)
{
    const float vertices[][2] = {
        {0.0f, -0.15f},
        {0.09f, -0.06f},
        {0.14f, 0.025f},
        {0.14f, 0.075f},
        {0.12f, 0.12f},
        {0.08f, 0.14f},
        {0.04f, 0.13f},
        {0.0f, 0.085f},
        {-0.04f, 0.13f},
        {-0.08f, 0.14f},
        {-0.12f, 0.12f},
        {-0.14f, 0.075f},
        {-0.14f, 0.025f},
        {-0.09f, -0.06f}
    };

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(-8.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.9f, 1.0f, 1.0f);

    glColor3f(0.8f, 0.04f, 0.16f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f, 0.0f);
        for (unsigned int i = 0; i < sizeof(vertices) / sizeof(vertices[0]); ++i)
        {
            glVertex2f(vertices[i][0], vertices[i][1]);
        }
    glEnd();

    glColor3f(1.0f, 0.35f, 0.45f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        for (unsigned int i = 0; i < sizeof(vertices) / sizeof(vertices[0]); ++i)
        {
            glVertex2f(vertices[i][0], vertices[i][1]);
        }
    glEnd();

    glColor3f(1.0f, 0.75f, 0.8f);
    glPointSize(2.5f);
    DrawingAlgorithms::drawMidpointCircle(-6, 5, 2);

    glPopMatrix();
}

void Renderer::drawGoldenStar(float x, float y)
{
    const float pi = 3.14159265358979323846f;
    const float outerRadius = 0.16f;
    const float innerRadius = 0.072f;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(12.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.08f, 1.08f, 1.0f);

    glColor3f(1.0f, 0.72f, 0.05f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f, 0.0f);
        for (int i = 0; i <= 10; ++i)
        {
            const float radius = (i % 2 == 0) ? outerRadius : innerRadius;
            const float angle = pi * 0.5f + static_cast<float>(i) * pi / 5.0f;
            glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
        }
    glEnd();

    glColor3f(1.0f, 0.94f, 0.55f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 10; ++i)
        {
            const float radius = (i % 2 == 0) ? outerRadius : innerRadius;
            const float angle = pi * 0.5f + static_cast<float>(i) * pi / 5.0f;
            glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
        }
    glEnd();

    glPopMatrix();
}

void Renderer::drawAsteroid(float x, float y)
{
    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glRotatef(18.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.1f, 0.9f, 1.0f);

    // Draw an asteroid using GL_POLYGON.
    glColor3f(0.55f, 0.35f, 0.3f);

    glBegin(GL_POLYGON);

        glVertex2f(-0.10f, 0.08f);
        glVertex2f(-0.04f, 0.12f);
        glVertex2f(0.07f, 0.10f);
        glVertex2f(0.12f, 0.02f);
        glVertex2f(0.08f, -0.09f);
        glVertex2f(-0.02f, -0.12f);
        glVertex2f(-0.11f, -0.05f);

    glEnd();
    // Draw asteroid crater using Midpoint Circle Algorithm.
    glColor3f(1.0f, 0.7f, 0.3f);
    glPointSize(2.5f);

    DrawingAlgorithms::drawMidpointCircle(0, 0, 4);

    glPopMatrix();
}
