#pragma once

#include "../core/option.hpp"
#include "../core/market.hpp"

namespace op
{
    class Pricer
    {
    public:
        virtual Real price(
            const Option &option,
            const MarketData &data) const = 0;

        virtual ~Pricer() = default;
    };

}