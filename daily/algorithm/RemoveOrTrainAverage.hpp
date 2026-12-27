#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RemoveOrTrainAverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RemoveOrTrainAverage.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RemoveTrainAverage {
    std::uint64_t numerator, denominator;
    std::size_t removed;
};
inline RemoveTrainAverage remove_or_train_average(std::span<const std::uint32_t> a, std::uint32_t cap,
                                                  std::uint32_t budget) {
    using U = std::uint64_t;
    if (a.empty() || a.size() > 100000 || cap > 100000000 || budget > 1000000000)
        throw std::out_of_range("training limits");
    std::vector<std::uint32_t> p(a.begin(), a.end());
    U sum = 0;
    for (auto x : p) {
        if (x > 100000000)
            throw std::out_of_range("power limit");
        sum += x;
    }
    std::sort(p.begin(), p.end());
    RemoveTrainAverage z{0, 1, 0};
    for (std::size_t r = 0; r < p.size() && r <= budget; ++r) {
        U n = p.size() - r, v = sum + std::min<U>(n * cap, budget - r);
        if (!r || v * z.denominator > z.numerator * n)
            z = {v, n, r};
        sum -= p[r];
    }
    auto g = std::gcd(z.numerator, z.denominator);
    z.numerator /= g;
    z.denominator /= g;
    return z;
}
} // namespace eez::daily
