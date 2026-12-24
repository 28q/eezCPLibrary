#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChocolateFullLineCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ChocolateFullLineCuts.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
enum class ChocolateVerdict { solved, impossible, width_limit };
struct ChocolatePlan {
    ChocolateVerdict verdict;
    std::vector<int> rows, columns;
}; // cut immediately before index
// Entire horizontal/vertical cuts; at most k one-cells in EVERY resulting rectangle.
inline ChocolatePlan chocolate_full_line_cuts(const Bits &p, int k, int short_limit = 15) {
    if (k < 0 || short_limit < 0 || short_limit > 24)
        throw std::invalid_argument("invalid cut capacity or short_limit");
    auto [h, w] = detail::bits(p);
    int ones = 0;
    for (auto const &r : p)
        ones += static_cast<int>(std::count(r.begin(), r.end(), '1'));
    if (ones <= k)
        return {ChocolateVerdict::solved, {}, {}};
    if (!k)
        return {ChocolateVerdict::impossible, {}, {}};
    bool tr = h > w;
    if (tr)
        std::swap(h, w);
    if (h > short_limit)
        return {ChocolateVerdict::width_limit, {}, {}};
    ChocolatePlan best{ChocolateVerdict::impossible, {}, {}};
    for (std::uint32_t mask = 0; mask < (std::uint32_t(1) << (h - 1)); ++mask) {
        std::vector<int> cuts, other, group(h);
        for (int i = 1; i < h; ++i) {
            if ((mask >> (i - 1)) & 1)
                cuts.push_back(i);
            group[i] = static_cast<int>(cuts.size());
        }
        std::vector<int> sum(cuts.size() + 1), v(sum.size());
        bool good = true;
        for (int j = 0; j < w && good; ++j) {
            std::fill(v.begin(), v.end(), 0);
            for (int i = 0; i < h; ++i)
                v[group[i]] += (tr ? p[j][i] : p[i][j]) - '0';
            bool need = false;
            for (std::size_t x = 0; x < v.size(); ++x) {
                if (v[x] > k)
                    good = false;
                if (v[x] + sum[x] > k)
                    need = true;
            }
            if (!good)
                break;
            if (need) {
                other.push_back(j);
                sum = v;
            } else
                for (std::size_t x = 0; x < v.size(); ++x)
                    sum[x] += v[x];
        }
        if (good && (best.verdict != ChocolateVerdict::solved ||
                     cuts.size() + other.size() < best.rows.size() + best.columns.size())) {
            if (tr)
                std::swap(cuts, other);
            best = {ChocolateVerdict::solved, std::move(cuts), std::move(other)};
        }
    }
    return best;
}
} // namespace eez::daily::board
