#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleCornerFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleCornerFlips.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

struct RectangleCornerFlip {
    std::size_t top, bottom, left, right;  // inclusive corner cells; top < bottom, left < right
};
struct RectangleCornerFlipPlan {
    std::vector<RectangleCornerFlip> moves;
    std::size_t lower_bound = 0;          // ceil(number of mismatches / 4)
    bool certified_minimum() const { return moves.size() == lower_bound; }
};

namespace rectangle_corner_detail {
using U = std::size_t;

template<class Grid>
std::pair<U,U> shape(const Grid& g) {
    const U h = g.size(), w = h ? g[0].size() : 0;
    for (const auto& row : g)
        if (row.size() != w) throw std::invalid_argument("ragged rectangle corner grid");
    return {h,w};
}

template<class Row>
bool read(const Row& r, U j) {
    using Cell = std::ranges::range_value_t<Row>;
    static_assert(std::integral<Cell>);
    const Cell v = r[j];
    if constexpr (std::same_as<Cell,char>) {
        if (v == '0' || v == '1') return v == '1';
    }
    if (v == 0 || v == 1) return v != 0;
    throw std::invalid_argument("rectangle corner grid requires binary cells");
}

struct Stats {
    U h = 0, w = 0, mismatches = 0, row = 0, col = 0, row_max = 0, col_max = 0;
};
template<class P, class Q>
std::optional<Stats> scan(const P& p, const Q& q) {
    const auto [h,w] = shape(p);
    if (shape(q) != std::pair{h,w}) return std::nullopt;
    Stats out;
    out.h = h; out.w = w;
    std::vector<U> columns(w);
    bool even = true;
    for (U i = 0; i < h; ++i) {
        U row = 0;
        for (U j = 0; j < w; ++j) if (read(p[i], j) != read(q[i], j)) {
            ++row; ++columns[j];
        }
        even &= row % 2 == 0;
        if (row > out.row_max) { out.row = i; out.row_max = row; }
        if (row > std::numeric_limits<U>::max() - out.mismatches)
            throw std::overflow_error("rectangle corner mismatch count");
        out.mismatches += row;
    }
    for (U j = 0; j < w; ++j) {
        even &= columns[j] % 2 == 0;
        if (columns[j] > out.col_max) { out.col = j; out.col_max = columns[j]; }
    }
    if (!even) return std::nullopt;
    return out;
}

// An adjacent 2x2 square at (i,j) must be used with the parity of the
// inclusive 2D prefix of mismatches ending at (i,j).
template<class P, class Q, class Emit>
bool adjacent(const P& p, const Q& q, Emit emit) {
    const auto [h,w] = shape(p);
    if (shape(q) != std::pair{h,w}) return false;
    std::vector<bool> column_prefix(w);
    bool feasible = true;
    for (U i = 0; i < h; ++i) {
        bool prefix = false;
        for (U j = 0; j < w; ++j) {
            if (read(p[i], j) != read(q[i], j)) column_prefix[j].flip();
            prefix ^= column_prefix[j];
            if (prefix) {
                if (i + 1 < h && j + 1 < w) emit(i,j);
                else feasible = false;
            }
        }
    }
    return feasible;
}
}  // namespace rectangle_corner_detail

// Both arbitrary rectangle corners and adjacent 2x2 flips have exactly this reachability test.
template<class P, class Q>
bool rectangle_corner_flips_reachable(const P& p, const Q& q) {
    return rectangle_corner_detail::scan(p, q).has_value();
}

// Uses one common pivot row or column. Always a feasible witness when present;
// not generally shortest. At most twice the optimum, exact when certified_minimum().
template<class P, class Q>
std::optional<RectangleCornerFlipPlan> rectangle_corner_flip_plan(const P& p, const Q& q) {
    using namespace rectangle_corner_detail;
    const auto s = scan(p, q);
    if (!s) return std::nullopt;
    RectangleCornerFlipPlan result;
    if (!s->mismatches) return result;
    result.lower_bound = s->mismatches / 4 + (s->mismatches % 4 != 0);
    result.moves.reserve((s->mismatches - std::max(s->row_max, s->col_max)) / 2);
    if (s->row_max >= s->col_max) {
        for (U i = 0; i < s->h; ++i) if (i != s->row) {
            U left = s->w;
            for (U j = 0; j < s->w; ++j) if (read(p[i], j) != read(q[i], j)) {
                if (left == s->w) left = j;
                else {
                    result.moves.push_back({std::min(i,s->row), std::max(i,s->row), left, j});
                    left = s->w;
                }
            }
        }
    } else {
        std::vector<U> top(s->w, s->h);
        for (U i = 0; i < s->h; ++i) for (U j = 0; j < s->w; ++j)
            if (j != s->col && read(p[i], j) != read(q[i], j)) {
                if (top[j] == s->h) top[j] = i;
                else {
                    result.moves.push_back({top[j], i, std::min(j,s->col), std::max(j,s->col)});
                    top[j] = s->h;
                }
            }
    }
    return result;
}

// Exactly the minimum count when only adjacent 2x2 squares are allowed.
template<class P, class Q>
std::optional<std::size_t> adjacent_square_corner_flip_count(const P& p, const Q& q) {
    std::size_t count = 0;
    if (!rectangle_corner_detail::adjacent(p, q, [&](std::size_t, std::size_t) {
        if (count == std::numeric_limits<std::size_t>::max())
            throw std::overflow_error("adjacent corner flip count");
        ++count;
    })) return std::nullopt;
    return count;
}
template<class P, class Q>
std::optional<std::vector<RectangleCornerFlip>> adjacent_square_corner_flip_plan(const P& p, const Q& q) {
    std::vector<RectangleCornerFlip> moves;
    if (!rectangle_corner_detail::adjacent(p, q, [&](std::size_t i, std::size_t j) {
        moves.push_back({i, i+1, j, j+1});
    })) return std::nullopt;
    return moves;
}

}  // namespace eez::daily
