#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoIsolatedRowFlipPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoIsolatedRowFlipPlan.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct IsolateRowPlan {
    std::uint64_t cost;
    std::vector<int> rows;
};
// Every original cell needs at least one orthogonal neighbour of the same final bit.
inline std::optional<IsolateRowPlan> no_isolated_row_flip_plan(const Bits &p,
                                                               const std::vector<std::uint32_t> &price = {}) {
    auto [h, w] = detail::bits(p);
    if (!price.empty() && price.size() != static_cast<std::size_t>(h))
        throw std::invalid_argument("row prices shape");
    if (!h || !w)
        return IsolateRowPlan{0, {}};
    auto val = [&](int i) -> std::uint64_t { return price.empty() ? 1 : price[i]; };
    auto ok = [&](int i, int prev, int cur, int next) {
        for (int j = 0; j < w; ++j) {
            if ((j && p[i][j] == p[i][j - 1]) || (j + 1 < w && p[i][j] == p[i][j + 1]))
                continue;
            if (i && int(p[i][j] != p[i - 1][j]) == (cur ^ prev))
                continue;
            if (i + 1 < h && int(p[i][j] != p[i + 1][j]) == (cur ^ next))
                continue;
            return false;
        }
        return true;
    };
    using U = std::uint64_t;
    constexpr U inf = UINT64_MAX;
    std::array<U, 4> d = {0, val(0), inf, inf};
    std::vector<std::array<int, 4>> par(h);
    for (int i = 0; i + 1 < h; ++i) {
        std::array<U, 4> e = {inf, inf, inf, inf};
        for (int s = 0; s < 4; ++s)
            if (d[s] != inf)
                for (int b : {0, 1})
                    if (ok(i, s / 2, s % 2, b)) {
                        int t = 2 * (s % 2) + b;
                        auto cost = d[s] + (b ? val(i + 1) : 0);
                        if (cost < e[t]) {
                            e[t] = cost;
                            par[i + 1][t] = s;
                        }
                    }
        d = e;
    }
    int s = -1;
    U best = inf;
    for (int a = 0; a < 4; ++a)
        if (d[a] < best && ok(h - 1, a / 2, a % 2, 0)) {
            s = a;
            best = d[a];
        }
    if (s < 0)
        return {};
    IsolateRowPlan out{best, {}};
    for (int i = h - 1; i >= 0; --i) {
        if (s % 2)
            out.rows.push_back(i);
        if (i)
            s = par[i][s];
    }
    std::reverse(out.rows.begin(), out.rows.end());
    return out;
}
} // namespace eez::daily::board
