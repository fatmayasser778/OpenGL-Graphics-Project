#ifndef COLLISION_2D_H
#define COLLISION_2D_H

#include <cmath>

namespace Collision2D
{
    struct Bounds
    {
        float centerX;
        float centerY;
        float halfWidth;
        float halfHeight;
    };

    inline bool overlaps(const Bounds& first, const Bounds& second)
    {
        return std::fabs(first.centerX - second.centerX) <=
                   first.halfWidth + second.halfWidth &&
               std::fabs(first.centerY - second.centerY) <=
                   first.halfHeight + second.halfHeight;
    }
}

#endif
