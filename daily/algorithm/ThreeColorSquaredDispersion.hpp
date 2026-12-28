#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorSquaredDispersion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorSquaredDispersion.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ColorDispersionPlan {
    std::uint64_t score;
    std::array<std::size_t, 3> chosen;
};
inline std::optional<ColorDispersionPlan>
three_color_squared_dispersion(const std::array<std::vector<std::int32_t>, 3> &groups) {
    using T = std::pair<std::int32_t, std::size_t>;
    std::array<std::vector<T>, 3> p;
    for (unsigned c = 0; c < 3; ++c) {
        for (std::size_t i = 0; i < groups[c].size(); ++i) {
            auto x = groups[c][i];
            if (x < -1000000000 || x > 1000000000)
                throw std::out_of_range("gem value");
            p[c].emplace_back(x, i);
        }
        std::sort(p[c].begin(), p[c].end());
    }
    std::array<unsigned, 3> perm{0, 1, 2};
    std::optional<ColorDispersionPlan> best;
    auto sq = [](std::int64_t x) { return std::uint64_t(x * x); };
    do {
        auto [a, b, c] = perm;
        for (auto [x, j] : p[b]) {
            auto il = std::upper_bound(p[a].begin(), p[a].end(),
                                       T{x, std::numeric_limits<std::size_t>::max()}),
                 ir = std::lower_bound(p[c].begin(), p[c].end(), T{x, 0});
            if (il == p[a].begin() || ir == p[c].end())
                continue;
            --il;
            auto l = std::int64_t(il->first), r = std::int64_t(ir->first);
            auto s = sq(l - x) + sq(x - r) + sq(l - r);
            if (!best || s < best->score) {
                std::array<std::size_t, 3> ids{};
                ids[a] = il->second;
                ids[b] = j;
                ids[c] = ir->second;
                best = ColorDispersionPlan{s, ids};
            }
        }
    } while (std::next_permutation(perm.begin(), perm.end()));
    return best;
}
} // namespace eez::daily
