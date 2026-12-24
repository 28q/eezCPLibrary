#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowThresholdRaises.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowThresholdRaises.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <utility>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ThresholdWindowRaises {
    std::uint64_t units;
    std::vector<std::size_t> raised;
};
// Raise points by unit increments until EVERY width-w window has a point >= threshold.
inline std::optional<ThresholdWindowRaises>
every_window_threshold_raises(std::span<const int> p, std::size_t w, int threshold) {
    if (!w)
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("window length");
    if (w > p.size())
        return ThresholdWindowRaises{0, {}};
    const int n = int(p.size()), k = int(w);
    std::deque<std::pair<int, std::uint64_t>> dq{{-1, 0}};
    std::vector<int> previous(n);
    ThresholdWindowRaises out{0, {}};
    for (int i = 0;; ++i) {
        while (dq.front().first < i - k)
            dq.pop_front();
        const auto [prev, best] = dq.front();
        if (i == n) {
            out.units = best;
            for (int x = prev; x >= 0; x = previous[x])
                if (p[x] < threshold)
                    out.raised.push_back(std::size_t(x));
            break;
        }
        const auto val =
            best + std::uint64_t(std::max<std::int64_t>(0, std::int64_t(threshold) - p[i]));
        previous[i] = prev;
        while (!dq.empty() && dq.back().second >= val)
            dq.pop_back();
        dq.emplace_back(i, val);
    }
    std::reverse(out.raised.begin(), out.raised.end());
    return out;
}
} // namespace eez::daily
