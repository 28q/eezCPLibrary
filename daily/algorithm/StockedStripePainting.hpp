#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedStripePainting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedStripePainting.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct StripeRun {
    std::size_t color;
    int begin, end;
}; // half-open interval along selected axis
struct StripePlan {
    bool horizontal;
    std::vector<StripeRun> runs;
};
// Each used color paints exactly one full-width or full-height stripe of thickness >=2, using stock per cell.
inline std::optional<StripePlan> stocked_stripe_painting(int h, int w,
                                                         const std::vector<std::uint64_t> &stock) {
    if (h < 0 || w < 0)
        throw std::invalid_argument("negative board size");
    if (!h || !w)
        return StripePlan{true, {}};
    for (bool horizontal : {true, false}) {
        int span = horizontal ? w : h, target = horizontal ? h : w;
        std::vector<std::pair<int, std::size_t>> caps;
        for (std::size_t i = 0; i < stock.size(); ++i) {
            int v = static_cast<int>(std::min<std::uint64_t>(target, stock[i] / span));
            if (v >= 2)
                caps.emplace_back(v, i);
        }
        std::sort(caps.rbegin(), caps.rend());
        std::int64_t sum = 0;
        std::size_t k = 0;
        while (k < caps.size() && sum < target)
            sum += caps[k++].first;
        if (sum < target || k > static_cast<std::size_t>(target / 2))
            continue;
        StripePlan out{horizontal, {}};
        int extra = target - 2 * static_cast<int>(k), pos = 0;
        for (std::size_t i = 0; i < k; ++i) {
            int d = std::min(extra, caps[i].first - 2), nxt = pos + 2 + d;
            extra -= d;
            out.runs.push_back({caps[i].second, pos, nxt});
            pos = nxt;
        }
        return out;
    }
    return {};
}
} // namespace eez::daily::board
