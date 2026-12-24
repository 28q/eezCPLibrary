#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoTilingFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DominoTilingFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace eez::daily {

// Each row uses LR for a horizontal domino; U directly above D is a vertical one.
using DominoTilingView = std::span<const std::string>;

inline bool is_domino_tiling(DominoTilingView board) {
    const std::size_t h = board.size(), w = h ? board.front().size() : 0;
    constexpr auto limit = static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max());
    if (h > limit || w > limit) throw std::length_error("domino tiling dimensions");
    for (const auto& row : board) if (row.size() != w) return false;
    for (std::size_t i = 0; i < h; ++i)
        for (std::size_t j = 0; j < w; ++j) {
            switch (board[i][j]) {
                case 'L': if (j + 1 == w || board[i][j+1] != 'R') return false; break;
                case 'R': if (!j || board[i][j-1] != 'L') return false; break;
                case 'U': if (i + 1 == h || board[i+1][j] != 'D') return false; break;
                case 'D': if (!i || board[i-1][j] != 'U') return false; break;
                default: return false;
            }
        }
    return true;
}

namespace domino_flips_detail {
template<class Visit>
void scan(DominoTilingView p, DominoTilingView q, Visit visit) {
    const std::size_t h = p.size(), w = h ? p.front().size() : 0;
    for (std::size_t r = 0; r <= h; ++r) {
        std::int64_t a = (r & 1) ? -1 : 0, b = a; // left edge has no crossed dominoes
        visit(r, 0, a, b);
        for (std::size_t c = 0; c < w; ++c) {
            const int sign = ((r+c)&1) ? -1 : 1;
            const bool crossed_p = r < h && p[r][c] == 'D';
            const bool crossed_q = r < h && q[r][c] == 'D';
            a += sign * (crossed_p ? -3 : 1);
            b += sign * (crossed_q ? -3 : 1);
            visit(r,c+1,a,b);
        }
    }
}
} // namespace domino_flips_detail

// Invalid boards or different shapes: nullopt. Otherwise all tilings are connected.
inline std::optional<std::uint64_t> domino_tiling_flip_distance(DominoTilingView p, DominoTilingView q) {
    if (p.size() != q.size() || !is_domino_tiling(p) || !is_domino_tiling(q) ||
        (!p.empty() && p.front().size() != q.front().size())) return std::nullopt;
    std::uint64_t d = 0;
    domino_flips_detail::scan(p,q,[&](std::size_t, std::size_t, std::int64_t a, std::int64_t b) {
        const auto step = static_cast<std::uint64_t>((a > b ? a-b : b-a) / 4);
        if (step > std::numeric_limits<std::uint64_t>::max() - d)
            throw std::overflow_error("domino tiling flip distance");
        d += step;
    });
    return d;
}

struct DominoTilingFlip { std::size_t row, col; }; // top-left cell of a 2 x 2 block, zero-based
struct DominoTilingFlipRun { std::uint64_t minimum, emitted; };

// Calls emit(move) successively on a shortest path, without storing the output.
// limit=0 still returns the exact full distance; inputs are never mutated.
template<class Emit>
std::optional<DominoTilingFlipRun> for_each_domino_tiling_flip(
        DominoTilingView p, DominoTilingView q, Emit&& emit,
        std::uint64_t limit = std::numeric_limits<std::uint64_t>::max()) {
    const auto d = domino_tiling_flip_distance(p,q);
    if (!d) return std::nullopt;
    DominoTilingFlipRun result{*d,0};
    const auto goal = std::min(*d,limit);
    if (!goal) return result;
    const std::size_t h = p.size(), stride = p.front().size()+1;
    if ((h+1) > std::numeric_limits<std::size_t>::max() / stride)
        throw std::length_error("domino tiling height grid");
    const std::size_t n = (h+1)*stride;
    std::vector<std::int64_t> a(n), b(n);
    domino_flips_detail::scan(p,q,[&](std::size_t r, std::size_t c, std::int64_t x, std::int64_t y) {
        a[r*stride+c]=x; b[r*stride+c]=y;
    });

    // Boundary heights always match, so boundary vertices return before neighbor accesses.
    auto change = [&](std::size_t v) {
        const auto x = a[v];
        if (x > b[v] && x > a[v-1] && x > a[v+1] && x > a[v-stride] && x > a[v+stride]) return -4;
        if (x < b[v] && x < a[v-1] && x < a[v+1] && x < a[v-stride] && x < a[v+stride]) return 4;
        return 0;
    };
    std::vector<unsigned char> queued(n,0);
    std::vector<std::size_t> todo;
    auto offer = [&](std::size_t v) {
        if (!queued[v] && change(v)) { todo.push_back(v); queued[v]=1; }
    };
    for (std::size_t r=1; r<h; ++r)
        for (std::size_t c=1; c+1<stride; ++c) offer(r*stride+c);
    while (result.emitted < goal) {
        if (todo.empty()) throw std::logic_error("domino tiling descent invariant");
        const auto v=todo.back(); todo.pop_back(); queued[v]=0;
        const int dx=change(v);
        if (!dx) continue;  // a neighbor may already have flipped
        a[v] += dx;
        emit(DominoTilingFlip{v/stride-1,v%stride-1});
        ++result.emitted;
        offer(v-1); offer(v+1); offer(v-stride); offer(v+stride);
        // After moving by 4 a strict maximum becomes a strict minimum (or vice versa).
        // v itself cannot continue in the same direction until a neighbor changes.
    }
    return result;
}

} // namespace eez::daily
