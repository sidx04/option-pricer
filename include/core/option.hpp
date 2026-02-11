#pragma once

#include "types.hpp"
#include <algorithm>
#include <stdexcept>

namespace op
{
    class Option
    {
    private:
        OptionType type_;
        Real strike_;
        Real maturity_;
        ExerciseStyle style_;

    public:
        Option(OptionType t,
               Real s,
               Real m,
               ExerciseStyle es = ExerciseStyle::European)
            : type_(t),
              strike_(s),
              maturity_(m),
              style_(es)
        {
            if (s <= 0.0)
                throw std::invalid_argument("Strike cannot be negative!");
            if (m <= 0.0)
                throw std::invalid_argument("Maturity cannot be negative!");
        }

        // --- Accessors ---
        OptionType type() const noexcept { return type_; }
        Real strike() const noexcept { return strike_; }
        Real maturity() const noexcept { return maturity_; }
        ExerciseStyle style() const noexcept { return style_; }

        // --- Payoff ---
        Real payoff(Real spot) const noexcept
        {
            const int phi = static_cast<int>(type_);
            return std::max(phi * (spot - strike_), 0.0);
        }
    };

} // namespace op
