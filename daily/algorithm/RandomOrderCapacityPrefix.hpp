#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomOrderCapacityPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomOrderCapacityPrefix.hpp.html
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CapacityPrefixDistribution {
    std::vector<long double> tail;
    long double mean;
};
inline CapacityPrefixDistribution random_order_capacity_prefix(std::span<const std::uint32_t> weights,
                                                               unsigned cap) {
    using U = std::uint64_t;
    auto n = weights.size();
    if (n > 60 || cap > 5000)
        throw std::length_error("capacity profile");
    std::vector<std::vector<U>> d(n + 1, std::vector<U>(cap + 1));
    std::vector<U> bin(n + 1);
    d[0][0] = bin[0] = 1;
    std::size_t seen = 0;
    for (auto w : weights) {
        ++seen;
        for (auto k = seen; k > 0; --k) {
            bin[k] += bin[k - 1];
            if (w <= cap)
                for (unsigned s = w; s <= cap; ++s)
                    d[k][s] += d[k - 1][s - w];
        }
    }
    CapacityPrefixDistribution z{{1}, 0};
    for (std::size_t k = 1; k <= n; ++k) {
        auto count = std::accumulate(d[k].begin(), d[k].end(), U{});
        z.tail.push_back(static_cast<long double>(count) / bin[k]);
        z.mean += z.tail.back();
    }
    return z;
}
} // namespace eez::daily
