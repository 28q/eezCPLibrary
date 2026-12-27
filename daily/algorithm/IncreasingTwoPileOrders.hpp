#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTwoPileOrders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTwoPileOrders.hpp.html
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {
struct IncreasingPileRemainder {
    std::uint64_t orders, left, right;
};
inline IncreasingPileRemainder increasing_two_pile_orders(std::uint64_t l, std::uint64_t r) {
    using U = std::uint64_t;
    if (l > 1000000000000000000ULL || r > 1000000000000000000ULL)
        throw std::out_of_range("pile <= 1e18");
    auto last = [](auto ok) {
        U a = 0, b = 2000000001;
        while (b - a > 1) {
            U m = (a + b) / 2;
            if (ok(m))
                a = m;
            else
                b = m;
        }
        return a;
    };
    U d = l >= r ? l - r : r - l, k = last([&](U n) { return n * (n + 1) / 2 <= d; });
    (l >= r ? l : r) -= k * (k + 1) / 2;
    bool left_first = l >= r;
    U a = left_first ? l : r, b = left_first ? r : l;
    auto use = [&](U n) {
        U h = (n + 1) / 2, j = n / 2;
        return std::pair<U, U>{h * (k + h), j * (k + j + 1)};
    };
    U n = last([&](U n) {
        auto [x, y] = use(n);
        return x <= a && y <= b;
    });
    auto [x, y] = use(n);
    return {k + n, l - (left_first ? x : y), r - (left_first ? y : x)};
}
} // namespace eez::daily
