#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardStackMargin.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardStackMargin.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <optional>
namespace eez::daily {
struct GuardCrate {
    std::uint32_t height, weight, strength;
};
struct GuardStack {
    std::uint64_t margin;
    std::vector<int> bottom_to_top;
};
inline std::optional<GuardStack> guard_stack_margin(std::span<const GuardCrate> boxes,
                                                    std::uint64_t required) {
    using namespace transport_detail;
    int n = size(boxes.size());
    check(required > 0);
    if (n > 20)
        throw std::length_error("guard stack maximum 20");
    int s = 1 << n;
    std::vector<std::int64_t> d(s, -1);
    d[0] = std::numeric_limits<std::int64_t>::max();
    std::vector<U> height(s);
    std::vector<int> add(s, -1);
    int best = -1;
    for (int m = 1; m < s; ++m) {
        int bit = std::countr_zero(unsigned(m));
        height[m] = height[m ^ (1 << bit)] + boxes[bit].height;
        for (int j = 0; j < n; ++j)
            if (m >> j & 1) {
                auto slack = d[m ^ (1 << j)];
                if (slack < boxes[j].weight)
                    continue;
                auto val = std::min<std::int64_t>(slack - boxes[j].weight, boxes[j].strength);
                if (val > d[m]) {
                    d[m] = val;
                    add[m] = j;
                }
            }
        if (height[m] >= required && d[m] >= 0 && (best < 0 || d[best] < d[m]))
            best = m;
    }
    if (best < 0)
        return std::nullopt;
    GuardStack out{U(d[best]), {}};
    for (int m = best; m;) {
        int j = add[m];
        out.bottom_to_top.push_back(j);
        m ^= 1 << j;
    }
    std::reverse(out.bottom_to_top.begin(), out.bottom_to_top.end());
    return out;
}
} // namespace eez::daily
