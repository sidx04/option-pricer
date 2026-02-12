#pragma once

#include <cmath>
#include "../core/types.hpp"

namespace op::math
{
    // --- Constants ---
    constexpr Real INV_SQRT_2PI = 0.3989422804014327; // 1 / sqrt(2π)
    constexpr Real INV_SQRT_2 = 0.7071067811865475;   // 1 / sqrt(2)

    // --- Standard Normal PDF φ(x) ---
    inline Real normal_pdf(Real x) noexcept
    {
        return INV_SQRT_2PI * std::exp(-0.5 * x * x);
    }

    // Standard Normal CDF Φ(x)
    inline Real normal_cdf(Real x) noexcept
    {
        return 0.5 * (1.0 + std::erfc(x * INV_SQRT_2));
    }

    // Complementary CDF 1 - Φ(x)
    // Useful for tail stability
    inline Real normal_cdf_complement(Real x) noexcept
    {
        return 0.5 * std::erfc(x * INV_SQRT_2);
    }
} // namespace op::math
