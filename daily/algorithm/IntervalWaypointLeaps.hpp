#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWaypointLeaps.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWaypointLeaps.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>
namespace eez::daily {
struct IntervalLeapPlan {
    std::int64_t step;
    std::vector<std::int64_t> positions;
};
inline IntervalLeapPlan interval_waypoint_leaps(int start,
                                                std::span<const std::pair<int, int>> windows) {
    using I = std::int64_t;
    for (auto [a, b] : windows)
        transport_detail::check(a <= b);
    auto run = [&](I k, std::vector<std::pair<I, I>> *hist) {
        I a = start, b = start;
        for (auto [l, r] : windows) {
            a = std::max<I>(l, a - k);
            b = std::min<I>(r, b + k);
            if (a > b)
                return false;
            if (hist)
                hist->emplace_back(a, b);
        }
        return true;
    };
    I lo = -1, hi = I(std::numeric_limits<int>::max()) - std::numeric_limits<int>::min();
    while (hi - lo > 1) {
        I m = (lo + hi) / 2;
        if (run(m, nullptr))
            hi = m;
        else
            lo = m;
    }
    std::vector<std::pair<I, I>> hist;
    run(hi, &hist);
    std::vector<I> x(hist.size());
    for (std::size_t i = hist.size(); i-- > 0;)
        x[i] = i + 1 == x.size() ? hist[i].first : std::clamp(x[i + 1], hist[i].first, hist[i].second);
    return {hi, std::move(x)};
}
} // namespace eez::daily
