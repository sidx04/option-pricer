#pragma once

#include "pricer.hpp"

namespace op
{

    class BlackScholesPricer : public Pricer
    {
    public:
        BlackScholesPricer() = default;
        ~BlackScholesPricer() override = default;

        Real price(
            const Option &option,
            const MarketData &data) const override;
    };
}