#include "Transform2D.h"
#include <stdexcept>

Transform2D::Point Transform2D::applyMatrix(
    const float matrix[3][3],
    const Point& point)
{
    const float transformedX =
        matrix[0][0] * point.x + matrix[0][1] * point.y + matrix[0][2];
    const float transformedY =
        matrix[1][0] * point.x + matrix[1][1] * point.y + matrix[1][2];
    const float homogeneousW =
        matrix[2][0] * point.x + matrix[2][1] * point.y + matrix[2][2];

    if (homogeneousW == 0.0f)
    {
        throw std::domain_error("2D transformation maps point to infinity");
    }

    return {
        transformedX / homogeneousW,
        transformedY / homogeneousW
    };
}
