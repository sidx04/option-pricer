#include "../../include/pricers/black_scholes.hpp"
#include "../../include/math/normal.hpp"

#include <cmath>

namespace op
{
    Real BlackScholesPricer::price(
        const Option &option,
        const MarketData &market) const
    {
        const Real S = market.spot;
        const Real K = option.strike();
        const Real T = option.maturity();
        const Real r = market.rate;
        const Real q = market.dividend;
        const Real sigma = market.volatility;

        // handle zero volatility
        if (sigma == 0)
        {
            Real forward = S * std::exp((r - q) * T);
            Real intrinsic = std::max(static_cast<int>(option.type()) * (forward - K), 0.0);

            return std::exp(-r * T) * intrinsic;
        }
        const Real sqrtT = std::sqrt(T);

        const Real d1 = (std::log(S / K) +
                         (r - q + 0.5 * sigma * sigma) * T) /
                        (sigma * sqrtT);

        const Real d2 = d1 - sigma * sqrtT;

        // const Real phi = static_cast<int>(option.type());

        const Real discounted_spot = S * std::exp(-q * T);
        const Real discounted_strike = K * std::exp(-r * T);

        switch (option.type())
        {
        case OptionType::Call:
            return discounted_spot * math::normal_cdf(d1) - discounted_strike * math::normal_cdf(d2);
            break;
        case OptionType::Put:
            return discounted_strike * math::normal_cdf(-d2) - discounted_spot * math::normal_cdf(-d1);
        default:
            break;
        }
        throw std::logic_error("Unhandled OptionType");
    }
} // namespace op
