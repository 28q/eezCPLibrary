#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CollinearTripleCount.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CollinearTripleCount.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct CollinearTripleCounts {
    std::uint64_t collinear = 0, noncollinear = 0;
    std::vector<std::uint64_t> collinear_through;

    std::uint64_t noncollinear_through(std::size_t i) const {
        const auto equal = collinear_through.at(i);
        const auto n = std::uint64_t(collinear_through.size());
        return n < 3 ? 0 : (n - 1) * (n - 2) / 2 - equal;
    }
};

inline CollinearTripleCounts collinear_triple_counts(std::span<const IntPoint> points) {
    using U = std::uint64_t;
    using I = std::size_t;
    const I n = points.size();
    if (n > 4800000) throw std::length_error("collinear triple count needs at most 4800000 points");
    for (const auto p : points)
        if (p.x < -1000000000LL || p.x > 1000000000LL ||
            p.y < -1000000000LL || p.y > 1000000000LL)
            throw std::invalid_argument("collinear triple count coordinate outside [-1e9,1e9]");
    CollinearTripleCounts out;
    out.collinear_through.resize(n);
    if (n < 3) return out;

    std::vector<I> order(n);
    std::iota(order.begin(), order.end(), I(0));
    std::sort(order.begin(), order.end(), [&](I a, I b) { return points[a] < points[b]; });
    std::vector<I> first{0};
    for (I i = 1; i < n; ++i)
        if (points[order[i-1]] != points[order[i]]) first.push_back(i);
    first.push_back(n);

    const auto choose2 = [](U x) -> U { return x < 2 ? 0 : x * (x - 1) / 2; };
    using Entry = std::tuple<std::int64_t, std::int64_t, U>;
    const I unique = first.size() - 1;
    std::vector<Entry> dirs;
    dirs.reserve(unique - 1);
    U quotient = 0, remainder = 0;
    for (I i = 0; i < unique; ++i) {
        const U same = first[i+1] - first[i];
        const auto p = points[order[first[i]]];
        dirs.clear();
        for (I j = 0; j < unique; ++j) {
            if (i == j) continue;
            const auto q = points[order[first[j]]];
            const auto dx = q.x - p.x, dy = q.y - p.y;
            auto g = std::gcd(dx, dy);
            if (dx < 0 || (dx == 0 && dy < 0)) g = -g;
            dirs.emplace_back(dx/g, dy/g, first[j+1] - first[j]);
        }
        U through = choose2(same - 1) + (same - 1) * (n - same);
        std::sort(dirs.begin(), dirs.end());
        for (I j = 0; j < dirs.size();) {
            auto [x,y,weight] = dirs[j++];
            while (j < dirs.size() && std::get<0>(dirs[j]) == x && std::get<1>(dirs[j]) == y)
                weight += std::get<2>(dirs[j++]);
            through += choose2(weight);
        }
        for (I j = first[i]; j < first[i+1]; ++j) out.collinear_through[order[j]] = through;
        // Each triple has three pivot IDs; divide before aggregation to avoid overflow.
        quotient += (through / 3) * same;
        remainder += (through % 3) * same;
    }
    out.collinear = quotient + remainder / 3;
    U a = n, b = n - 1, c = n - 2;
    if (a % 2 == 0) a /= 2; else b /= 2;
    if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;
    out.noncollinear = a * b * c - out.collinear;
    return out;
}

} // namespace eez::daily
