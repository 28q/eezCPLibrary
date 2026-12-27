#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotientPairRemovalScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotientPairRemovalScore.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct QuotientRemovalPlan {
    std::uint64_t score;
    std::vector<std::pair<std::size_t, std::size_t>> pairs;
};
inline QuotientRemovalPlan quotient_pair_removal_score(std::span<const std::uint32_t> a, std::size_t k) {
    if (a.size() > 1000000 || k > a.size() / 2)
        throw std::invalid_argument("pair count");
    std::vector<std::pair<unsigned, std::size_t>> p;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (!a[i])
            throw std::invalid_argument("positive divisor");
        p.emplace_back(a[i], i);
    }
    std::sort(p.begin(), p.end());
    QuotientRemovalPlan z{0, {}};
    auto off = a.size() - 2 * k;
    for (std::size_t i = 0; i < off; ++i)
        z.score += p[i].first;
    for (std::size_t j = 0; j < k; ++j) {
        auto [u, i] = p[off + j];
        auto [v, h] = p[off + j + k];
        z.score += u / v;
        z.pairs.emplace_back(i, h);
    }
    return z;
}
} // namespace eez::daily
