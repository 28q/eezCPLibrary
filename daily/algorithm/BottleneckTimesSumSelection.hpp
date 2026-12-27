#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckTimesSumSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckTimesSumSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BottleneckSumSelection {
    std::uint64_t value;
    std::vector<std::size_t> items;
};
inline std::optional<BottleneckSumSelection>
bottleneck_times_sum_selection(std::span<const std::pair<std::uint32_t, std::uint32_t>> a, std::size_t k) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("selection size");
    if (k > a.size())
        return std::nullopt;
    if (!k)
        return BottleneckSumSelection{0, {}};
    std::vector<std::size_t> ix(a.size());
    std::iota(ix.begin(), ix.end(), std::size_t(0));
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return a[i].first < a[j].first; });
    std::priority_queue<std::uint32_t> h;
    U sum = 0;
    std::optional<U> best;
    std::size_t end = 0;
    for (std::size_t i = 0; i < ix.size(); ++i) {
        auto [x, y] = a[ix[i]];
        h.push(y);
        sum += y;
        if (h.size() > k) {
            sum -= h.top();
            h.pop();
        }
        if (h.size() == k && (!x || sum <= std::numeric_limits<U>::max() / x)) {
            U v = sum * x;
            if (!best || v < *best) {
                best = v;
                end = i + 1;
            }
        }
    }
    if (!best)
        throw std::overflow_error("bottleneck objective");
    ix.resize(end);
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return a[i].second < a[j].second; });
    ix.resize(k);
    return BottleneckSumSelection{*best, std::move(ix)};
}
} // namespace eez::daily
