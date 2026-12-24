#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndRemovalTargetSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalTargetSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
struct TargetEndRemovals {
    std::size_t left_count, right_count;
};
// Remove from either end so the sum REMOVED equals target; minimize the number removed.
inline std::optional<TargetEndRemovals> end_removal_target_sum(std::span<const int> p,
                                                               std::int64_t target) {
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("end removal length");
    std::int64_t positive = 0, negative = 0;
    for (int x : p) {
        if (x >= 0)
            positive += x;
        else
            negative += x;
    }
    if (target < negative || target > positive)
        return std::nullopt;
    const auto need = positive + negative - target;
    std::map<std::int64_t, std::size_t> first;
    std::optional<TargetEndRemovals> ans;
    std::size_t best = 0;
    std::int64_t sum = 0;
    for (std::size_t r = 0;; ++r) {
        first.try_emplace(sum, r);
        auto it = first.find(sum - need);
        if (it != first.end() && (!ans || r - it->second > best)) {
            best = r - it->second;
            ans = TargetEndRemovals{it->second, p.size() - r};
        }
        if (r == p.size())
            break;
        sum += p[r];
    }
    return ans;
}
} // namespace eez::daily
