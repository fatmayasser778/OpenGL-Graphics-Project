#ifndef TRANSFORM_2D_H
#define TRANSFORM_2D_H

namespace Transform2D
{
    struct Point
    {
        float x;
        float y;
    };

    Point applyMatrix(const float matrix[3][3], const Point& point);
}

#endif
