#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindAssistedVoyage.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/WindAssistedVoyage.hpp.html
#include "detail/TransportTree.hpp"
#include <string>
#include <optional>
#include <utility>
namespace eez::daily {
// Each day the cyclic wind moves the ship one unit and the captain may add one cardinal step or stay.
inline std::optional<std::int64_t> wind_assisted_voyage(int sx, int sy, int tx, int ty,
                                                        const std::string &wind) {
    using namespace transport_detail;
    using I = std::int64_t;
    check(!wind.empty());
    if (wind.size() > 1000000)
        throw std::length_error("wind period");
    int n = int(wind.size());
    std::vector<std::pair<I, I>> p{{0, 0}};
    for (char c : wind) {
        auto [x, y] = p.back();
        if (c == 'U')
            ++y;
        else if (c == 'D')
            --y;
        else if (c == 'L')
            --x;
        else if (c == 'R')
            ++x;
        else
            check(false);
        p.emplace_back(x, y);
    }
    I dx = I(tx) - sx, dy = I(ty) - sy;
    auto abs = [](I x) { return x < 0 ? -x : x; };
    auto can = [&](I t) {
        auto [x, y] = p[t % n];
        return abs(dx - x - t / n * p[n].first) + abs(dy - y - t / n * p[n].second) <= t;
    };
    I hi = (abs(dx) + abs(dy) + 1) * n, lo = -1;
    if (!can(hi))
        return std::nullopt;
    while (hi - lo > 1) {
        I md = lo + (hi - lo) / 2;
        if (can(md))
            hi = md;
        else
            lo = md;
    }
    return hi;
}
} // namespace eez::daily
