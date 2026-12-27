#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WarehouseStallSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseStallSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct WarehouseStallPlan {
    std::int64_t total_cost;
    std::size_t warehouse;
};
inline std::optional<WarehouseStallPlan>
warehouse_stall_selection(std::span<const std::pair<std::int32_t, std::uint32_t>> sites, std::size_t k) {
    if (sites.size() > 1000000)
        throw std::length_error("site count");
    std::size_t n = sites.size();
    if (k >= n)
        return std::nullopt;
    using L = std::int64_t;
    std::vector<std::size_t> p(n);
    std::iota(p.begin(), p.end(), std::size_t(0));
    std::sort(p.begin(), p.end(),
              [&](auto i, auto j) { return std::tie(sites[i].first, i) < std::tie(sites[j].first, j); });
    std::vector<L> left(n), right(n);
    auto side = [&](bool rev, std::size_t need, auto &out) {
        std::priority_queue<L> h;
        L sum = 0;
        for (std::size_t z = 0; z < n; ++z) {
            auto i = rev ? n - 1 - z : z;
            auto [x, c] = sites[p[i]];
            L pos = rev ? L(x) : -L(x);
            out[i] = sum - pos * static_cast<L>(need);
            auto v = L(c) + pos;
            h.push(v);
            sum += v;
            if (h.size() > need) {
                sum -= h.top();
                h.pop();
            }
        }
    };
    std::size_t a = k / 2, b = k - a;
    side(false, a, left);
    side(true, b, right);
    WarehouseStallPlan best{std::numeric_limits<L>::max(), 0};
    for (std::size_t i = a; i < n - b; ++i) {
        L val = left[i] + right[i] + sites[p[i]].second;
        if (val < best.total_cost)
            best = {val, p[i]};
    }
    return best;
}
} // namespace eez::daily
