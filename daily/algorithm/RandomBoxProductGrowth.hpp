#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomBoxProductGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomBoxProductGrowth.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

#include "../math/ModInt.hpp"

namespace eez::daily {
inline std::uint32_t random_box_product_growth(std::span<const std::uint32_t> initial,
                                               std::span<const std::uint32_t> weights, std::uint64_t k) {
    using M = ModInt<998244353>;
    if (initial.empty() || initial.size() > 3000 || initial.size() != weights.size())
        throw std::invalid_argument("boxes");
    M w = 0;
    for (auto x : weights)
        w += M(x);
    if (!w.value())
        throw std::invalid_argument("noninvertible total weight");
    M inv = w.inv();
    auto lim = static_cast<unsigned>(std::min<std::uint64_t>(initial.size(), k));
    std::vector<M> d(lim + 1);
    d[0] = 1;
    for (unsigned i = 0; i < initial.size(); ++i) {
        auto p = M(weights[i]) * inv;
        for (unsigned j = std::min(lim, i + 1); j > 0; --j)
            d[j] = d[j] * M(initial[i]) + d[j - 1] * p;
        d[0] *= M(initial[i]);
    }
    M sum = d[0], fall = 1;
    for (unsigned j = 1; j <= lim; ++j) {
        fall *= M(k - j + 1);
        sum += fall * d[j];
    }
    return sum.value();
}
} // namespace eez::daily
