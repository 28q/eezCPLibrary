#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiversityBonusSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiversityBonusSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace maximum_diversity_square_score_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_diversity_square_score_detail
inline std::optional<std::uint64_t>
maximum_diversity_square_score(std::span<const std::uint32_t> label,
                               std::span<const std::uint32_t> value, std::uint32_t k) {
    using namespace maximum_diversity_square_score_detail;

    check(label.size());
    check(value.size());
    if (label.size() != value.size())
        throw std::invalid_argument("different lengths");
    if (k > label.size())
        return std::nullopt;
    std::vector<std::pair<U, U>> items;
    for (std::size_t i = 0; i < label.size(); ++i)
        items.emplace_back(value[i], label[i]);
    std::sort(items.rbegin(), items.rend());
    std::map<U, bool> seen;
    std::vector<U> spare;
    U sum = 0;
    for (std::size_t i = 0; i < k; ++i) {
        auto [v, t] = items[i];
        sum += v;
        if (!seen.emplace(t, true).second)
            spare.push_back(v);
    }
    auto score = [&]() {
        U c = seen.size(), w = c * c;
        if (w > std::numeric_limits<U>::max() - sum)
            throw std::overflow_error("diversity score overflow");
        return sum + w;
    };
    U best = score();
    for (std::size_t i = k; i < items.size() && !spare.empty(); ++i) {
        auto [v, t] = items[i];
        if (!seen.emplace(t, true).second)
            continue;
        sum -= spare.back();
        spare.pop_back();
        sum += v;
        best = std::max(best, score());
    }
    return best;
}
} // namespace eez::daily
