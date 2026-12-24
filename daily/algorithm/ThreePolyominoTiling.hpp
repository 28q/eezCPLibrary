#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePolyominoTiling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePolyominoTiling.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct PolyominoPlacement {
    int quarter_turns, dr, dc;
}; // rotate within the original 4x4, then translate
// Three 4x4 bitmaps; tile exactly the target cells without overlap. Rotation allowed, reflection forbidden.
inline std::optional<std::array<PolyominoPlacement, 3>>
three_polyomino_tiling(const std::array<Bits, 3> &pieces, const Bits &target) {
    auto mask = [](const Bits &a) {
        if (detail::bits(a) != detail::Shape{4, 4})
            throw std::invalid_argument("polyomino grid not 4x4");
        unsigned m = 0;
        for (int i = 0; i < 16; ++i)
            if (a[i / 4][i % 4] == '1')
                m |= 1U << i;
        return m;
    };
    unsigned goal = mask(target);
    using Opt = std::pair<unsigned, PolyominoPlacement>;
    std::array<std::vector<Opt>, 3> opts;
    int cells = 0;
    for (int z = 0; z < 3; ++z) {
        unsigned v = mask(pieces[z]);
        cells += std::popcount(v);
        if (!v) {
            opts[z].push_back({0, {0, 0, 0}});
            continue;
        }
        std::vector<unsigned> seen;
        for (int t = 0; t < 4; ++t) {
            for (int dr = -3; dr <= 3; ++dr)
                for (int dc = -3; dc <= 3; ++dc) {
                    bool ok = true;
                    unsigned placed = 0;
                    for (int k = 0; k < 16; ++k)
                        if ((v >> k) & 1) {
                            int r = k / 4 + dr, c = k % 4 + dc;
                            if (r < 0 || r > 3 || c < 0 || c > 3) {
                                ok = false;
                                break;
                            }
                            placed |= 1U << (4 * r + c);
                        }
                    if (ok && (placed & ~goal) == 0 &&
                        std::find(seen.begin(), seen.end(), placed) == seen.end()) {
                        seen.push_back(placed);
                        opts[z].push_back({placed, {t, dr, dc}});
                    }
                }
            unsigned n = 0;
            for (int k = 0; k < 16; ++k)
                if ((v >> k) & 1)
                    n |= 1U << (4 * (k % 4) + 3 - k / 4);
            v = n;
        }
    }
    if (cells != std::popcount(goal))
        return {};
    std::map<unsigned, PolyominoPlacement> last;
    for (auto v : opts[2])
        last.insert(v);
    for (auto a : opts[0])
        for (auto b : opts[1])
            if (!(a.first & b.first)) {
                auto it = last.find(goal ^ (a.first | b.first));
                if (it != last.end())
                    return std::array<PolyominoPlacement, 3>{a.second, b.second, it->second};
            }
    return {};
}
} // namespace eez::daily::board
