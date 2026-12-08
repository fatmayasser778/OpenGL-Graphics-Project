#ifndef COLOR_SYSTEM_H
#define COLOR_SYSTEM_H

namespace ColorSystem
{
    struct Color
    {
        float red;
        float green;
        float blue;
    };

    Color backgroundAt(float elapsedSeconds);
}

#endif
