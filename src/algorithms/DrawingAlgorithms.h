#ifndef DRAWING_ALGORITHMS_H
#define DRAWING_ALGORITHMS_H

class DrawingAlgorithms
{
public:

    // Bresenham Line Drawing Algorithm
    static void drawBresenhamLine(
        int x1, int y1,
        int x2, int y2
    );

    // Midpoint Circle Drawing Algorithm
    static void drawMidpointCircle(
        int centerX, int centerY,
        int radius
    );
};

#endif
