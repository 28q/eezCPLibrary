#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoBundleFactory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoBundleFactory.hpp.html
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace eez::daily {
struct TwoBundleFactoryPlan {
    std::uint64_t cost, singles, bundles_a, bundles_b;
};
inline TwoBundleFactoryPlan exact_two_bundle_factory(std::uint64_t n, std::uint64_t unit, std::uint64_t a,
                                                     std::uint64_t ca, std::uint64_t b, std::uint64_t cb) {
    using U = std::uint64_t;
    if (!a || !b || std::max({n, unit, a, ca, b, cb}) > 1000000000)
        throw std::out_of_range("factory bounds");
    bool flip = ca * b > cb * a;
    if (flip) {
        std::swap(a, b);
        std::swap(ca, cb);
    }
    TwoBundleFactoryPlan best{unit * n, n, 0, 0};
    auto tryit = [&](U x, U y) {
        U left = n - x * a - y * b, v = left * unit + x * ca + y * cb;
        if (v < best.cost)
            best = {v, left, flip ? y : x, flip ? x : y};
    };
    U bound = std::min(n / b, a / std::gcd(a, b) - 1);
    if (n / a < bound) {
        for (U x = 0; x <= n / a; ++x)
            tryit(x, cb < b * unit ? (n - x * a) / b : 0);
    } else {
        for (U y = 0; y <= bound; ++y)
            tryit(ca < a * unit ? (n - y * b) / a : 0, y);
    }
    return best;
}
} // namespace eez::daily
