#pragma once
#include <stdint.h>

enum class ShadowShiftError : uint32_t
{
    NotWaterOnSurface,
    InvalidLevel,
    Count
};

static const char* const kShadowShiftErrorTexts[(size_t)ShadowShiftError::Count] =
{
    "Shadow shift requires water tile.",
    "Cannot shadow shift from this map level.",
};
