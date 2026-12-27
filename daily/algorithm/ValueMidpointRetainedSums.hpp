#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueMidpointRetainedSums.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueMidpointRetainedSums.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> value_midpoint_retained_sums(std::span<const std::int32_t> v) {
    using S = std::int64_t;
    if (v.size() > 1000000)
        throw std::length_error("sum limit");
    if (v.empty())
        return {};
    std::vector<std::int32_t> a(v.begin(), v.end());
    std::sort(a.begin(), a.end());
    std::vector<S> sum(a.size() + 1), ans;
    for (std::size_t i = 0; i < a.size(); ++i)
        sum[i + 1] = sum[i] + a[i];
    using P = std::pair<std::size_t, std::size_t>;
    std::vector<P> stack{P{0, a.size()}};
    while (!stack.empty()) {
        auto [l, r] = stack.back();
        stack.pop_back();
        ans.push_back(sum[r] - sum[l]);
        if (a[l] == a[r - 1])
            continue;
        auto mid = S(a[l]) + (S(a[r - 1]) - a[l]) / 2;
        auto at = static_cast<std::size_t>(std::upper_bound(a.begin() + l, a.begin() + r, mid) - a.begin());
        stack.emplace_back(l, at);
        stack.emplace_back(at, r);
    }
    std::sort(ans.begin(), ans.end());
    ans.erase(std::unique(ans.begin(), ans.end()), ans.end());
    return ans;
}
} // namespace eez::daily
