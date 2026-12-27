#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexRemovalCostPath.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MexRemovalCostPath.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MexRemovalPath {
    std::uint64_t cost;
    std::vector<unsigned> exhausted;
};
inline MexRemovalPath mex_removal_cost_path(std::span<const std::uint32_t> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("mex count");
    std::vector<unsigned> f(a.size() + 1);
    for (auto v : a)
        if (v < f.size())
            ++f[v];
    unsigned m = 0;
    while (f[m])
        ++m;
    if (!m)
        return {0, {}};
    struct Line {
        U slope, base;
        unsigned id;
        U at(unsigned x) const { return slope * x + base; }
    };
    std::vector<std::optional<Line>> tr(4 * std::size_t(m) + 4);
    auto add = [&](auto &&rec, std::size_t i, unsigned l, unsigned r, Line v) -> void {
        if (!tr[i]) {
            tr[i] = v;
            return;
        }
        auto t = l + (r - l) / 2;
        auto &old = *tr[i];
        if (v.at(t) < old.at(t))
            std::swap(v, old);
        if (l == r)
            return;
        if (v.at(l) < old.at(l))
            rec(rec, 2 * i, l, t, v);
        else if (v.at(r) < old.at(r))
            rec(rec, 2 * i + 1, t + 1, r, v);
    };
    auto get = [&](unsigned x) {
        std::pair<U, unsigned> best{std::numeric_limits<U>::max(), 0};
        unsigned l = 1, r = m;
        std::size_t i = 1;
        for (;;) {
            if (tr[i])
                best = std::min(best, std::pair{tr[i]->at(x), tr[i]->id});
            if (l == r)
                break;
            auto t = l + (r - l) / 2;
            if (x <= t) {
                i *= 2;
                r = t;
            } else {
                i = 2 * i + 1;
                l = t + 1;
            }
        }
        return best;
    };
    std::vector<unsigned> parent(m + 1);
    U cost = 0;
    add(add, 1, 1, m, {f[0] - 1, 0, 0});
    for (unsigned x = 1; x <= m; ++x) {
        auto [val, j] = get(x);
        cost = val;
        parent[x] = j;
        if (x < m)
            add(add, 1, 1, m, {f[x] - 1, U(x) + val, x});
    }
    MexRemovalPath z{cost, {}};
    while (m) {
        m = parent[m];
        z.exhausted.push_back(m);
    }
    return z;
}
} // namespace eez::daily
