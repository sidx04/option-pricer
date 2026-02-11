#pragma once

#include "types.hpp"
#include <stdexcept>

namespace op
{

    struct MarketData
    {

        Real spot;
        Real rate;
        Real volatility;
        Real dividend;

        MarketData(
            Real spot_,
            Real rate_,
            Real volatility_,
            Real dividend_ = 0.0)
            : spot(spot_),
              rate(rate_),
              volatility(volatility_),
              dividend(dividend_)
        {
            if (spot <= 0.0)
                throw std::invalid_argument("Spot must be positive");

            if (volatility < 0.0)
                throw std::invalid_argument("Volatility cannot be negative");
        }
    };

} // namespace op
