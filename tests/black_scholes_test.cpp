#include <cassert>
#include <cmath>
#include <iostream>

#include "../include/pricers/black_scholes.hpp"

using namespace op;

static constexpr double TOL = 1e-6;

bool approx_equal(double a, double b, double tolerance = TOL)
{
    return std::fabs(a - b) < tolerance;
}

// Benchmark Value Test (ATM Call)
void test_atm_call()
{
    Option option(OptionType::Call, 100.0, 1.0);
    MarketData market(100.0, 0.05, 0.2);

    BlackScholesPricer pricer;

    double price = pricer.price(option, market);

    std::cout << "Option priced by the engine: " << price << std::endl;

    // Known reference value ≈ 10.4506
    assert(approx_equal(price, 10.450583572185565, TOL));
}

// Put-Call Parity
// C - P = S e^{-qT} - K e^{-rT}

void test_put_call_parity()
{
    Option call(OptionType::Call, 100.0, 1.0);
    Option put(OptionType::Put, 100.0, 1.0);

    MarketData market(100.0, 0.05, 0.2);

    BlackScholesPricer pricer;

    double C = pricer.price(call, market);
    double P = pricer.price(put, market);

    double lhs = C - P;
    double rhs =
        market.spot * std::exp(-market.dividend * 1.0) - 100.0 * std::exp(-market.rate * 1.0);

    std::cout << "Call side: " << lhs << std::endl;
    std::cout << "Put side: " << rhs << std::endl;

    assert(approx_equal(lhs, rhs, 1e-6));
}

// Zero Volatility
// Should equal discounted intrinsic forward value

void test_zero_volatility()
{
    Option option(OptionType::Call, 100.0, 1.0);
    MarketData market(100.0, 0.05, 0.0);

    BlackScholesPricer pricer;

    double price = pricer.price(option, market);

    double forward = 100.0 * std::exp(0.05);
    double expected =
        std::exp(-0.05) * std::max(forward - 100.0, 0.0);

    assert(approx_equal(price, expected));
}

// Deep ITM / OTM Sanity
void test_deep_itm_otm()
{
    BlackScholesPricer pricer;

    // Deep ITM Call
    {
        Option call(OptionType::Call, 50.0, 1.0);
        MarketData market(100.0, 0.05, 0.2);

        double price = pricer.price(call, market);

        assert(price > 45.0); // should be large
    }

    // Deep OTM Call
    {
        Option call(OptionType::Call, 200.0, 1.0);
        MarketData market(100.0, 0.05, 0.2);

        double price = pricer.price(call, market);

        assert(price < 1.0); // near zero
    }
}

// Monotonicity in Volatility
// Option price increases with volatility

void test_volatility_monotonicity()
{
    Option option(OptionType::Call, 100.0, 1.0);

    BlackScholesPricer pricer;

    MarketData low_vol(100.0, 0.05, 0.1);
    MarketData high_vol(100.0, 0.05, 0.5);

    double p_low = pricer.price(option, low_vol);
    double p_high = pricer.price(option, high_vol);

    assert(p_high > p_low);
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------

int main()
{
    test_atm_call();
    test_put_call_parity();
    test_zero_volatility();
    test_deep_itm_otm();
    test_volatility_monotonicity();

    std::cout << "All Black–Scholes tests passed.\n";
    return 0;
}
