#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintExactNeighborhoodCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PaintExactNeighborhoodCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct NeighborhoodPaintPlan {
    std::int64_t cost;
    std::vector<int> colors;
};
// Unpainted entries (-1) choose one of C colors at their own prices, locked entries stay free.
inline std::optional<NeighborhoodPaintPlan>
paint_exact_neighborhood_count(std::span<const int> p, int colors, int groups,
                               std::span<const int> price, std::size_t cells = 8'000'000) {
    if (colors <= 0 || groups < 0 || p.size() > std::size_t(std::numeric_limits<int>::max()))
        return std::nullopt;
    const int n = int(p.size());
    if (groups > n || (n && !groups))
        return std::nullopt;
    if (p.size() > std::numeric_limits<std::size_t>::max() / std::size_t(colors) ||
        price.size() != p.size() * std::size_t(colors))
        return std::nullopt;
    for (int v : p)
        if (v < -1 || v >= colors)
            return std::nullopt;
    for (int v : price)
        if (v < 0)
            return std::nullopt;
    if (!n)
        return NeighborhoodPaintPlan{0, {}};
    const auto rows = std::size_t(groups) + 1;
    if (rows > cells / p.size() / std::size_t(colors))
        throw std::length_error("paint DP budget");
    const std::size_t w = rows * colors;
    constexpr auto inf = std::uint64_t(std::numeric_limits<std::int64_t>::max());
    std::vector<std::uint64_t> prev(w, inf), next(w);
    std::vector<int> link(p.size() * w, -1);
    auto ix = [&](int g, int c) { return std::size_t(g) * colors + c; };
    for (int c = 0; c < colors; ++c)
        if (p[0] == -1 || p[0] == c)
            prev[ix(1, c)] = p[0] < 0 ? std::uint64_t(price[c]) : 0;
    for (int i = 1; i < n; ++i) {
        std::fill(next.begin(), next.end(), inf);
        for (int g = 1; g <= std::min(groups, i + 1); ++g) {
            int a = -1, b = -1;
            for (int c = 0; c < colors; ++c) {
                const auto s = prev[ix(g - 1, c)];
                if (s == inf)
                    continue;
                if (a < 0 || s < prev[ix(g - 1, a)]) {
                    b = a;
                    a = c;
                } else if (b < 0 || s < prev[ix(g - 1, b)])
                    b = c;
            }
            for (int c = 0; c < colors; ++c)
                if (p[i] == -1 || p[i] == c) {
                    auto s = prev[ix(g, c)];
                    int from = c;
                    const int other = a == c ? b : a;
                    if (other >= 0 && prev[ix(g - 1, other)] < s) {
                        s = prev[ix(g - 1, other)];
                        from = other;
                    }
                    if (s == inf)
                        continue;
                    next[ix(g, c)] =
                        s + (p[i] < 0 ? std::uint64_t(price[std::size_t(i) * colors + c]) : 0);
                    link[std::size_t(i) * w + ix(g, c)] = from;
                }
        }
        prev.swap(next);
    }
    int best = 0;
    for (int c = 1; c < colors; ++c)
        if (prev[ix(groups, c)] < prev[ix(groups, best)])
            best = c;
    if (prev[ix(groups, best)] == inf)
        return std::nullopt;
    NeighborhoodPaintPlan out{std::int64_t(prev[ix(groups, best)]), std::vector<int>(p.size())};
    for (int i = n - 1, g = groups; i >= 0; --i) {
        out.colors[i] = best;
        if (i) {
            const int old = link[std::size_t(i) * w + ix(g, best)];
            g -= old != best;
            best = old;
        }
    }
    return out;
}
} // namespace eez::daily
