#include "ColorSystem.h"
#include <cmath>
#include <cstddef>

namespace
{
    struct ColorStage
    {
        float elapsedSeconds;
        ColorSystem::Color color;
    };

    const ColorStage BACKGROUND_STAGES[] = {
        {0.0f,  {0.02f, 0.02f, 0.12f}},
        {20.0f, {0.10f, 0.02f, 0.18f}},
        {40.0f, {0.01f, 0.08f, 0.24f}},
        {60.0f, {0.015f, 0.16f, 0.20f}},
        {80.0f, {0.02f, 0.02f, 0.12f}}
    };

    const float COLOR_CYCLE_SECONDS = 80.0f;
}

ColorSystem::Color ColorSystem::backgroundAt(float elapsedSeconds)
{
    if (elapsedSeconds < 0.0f)
    {
        elapsedSeconds = 0.0f;
    }

    const float cycleTime = std::fmod(elapsedSeconds, COLOR_CYCLE_SECONDS);
    const std::size_t stageCount =
        sizeof(BACKGROUND_STAGES) / sizeof(BACKGROUND_STAGES[0]);

    for (std::size_t i = 0; i + 1 < stageCount; ++i)
    {
        const ColorStage& start = BACKGROUND_STAGES[i];
        const ColorStage& end = BACKGROUND_STAGES[i + 1];
        if (cycleTime <= end.elapsedSeconds)
        {
            float amount =
                (cycleTime - start.elapsedSeconds) /
                (end.elapsedSeconds - start.elapsedSeconds);
            amount = amount * amount * (3.0f - 2.0f * amount);

            return {
                start.color.red + (end.color.red - start.color.red) * amount,
                start.color.green + (end.color.green - start.color.green) * amount,
                start.color.blue + (end.color.blue - start.color.blue) * amount
            };
        }
    }

    return BACKGROUND_STAGES[stageCount - 1].color;
}
