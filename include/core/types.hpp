#pragma once

#include <cstddef>

namespace op
{
    using Real = double;
    using Size = size_t;

    // --- Option type ---
    enum class OptionType
    {
        Call = 1,
        Put = -1
    };

    enum class ExerciseStyle
    {
        European
    };
} // namespace op
