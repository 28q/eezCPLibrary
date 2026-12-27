#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorPairDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorPairDistance.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t three_color_pair_distance(std::span<const std::pair<unsigned, std::int64_t>> a) {
    if (a.size() % 2)
        throw std::invalid_argument("even item count");
    std::array<std::vector<std::int64_t>, 3> v;
    for (auto [c, x] : a) {
        if (c >= 3)
            throw std::out_of_range("color");
        v[c].push_back(x);
    }
    std::array<unsigned, 2> odd{};
    unsigned n = 0;
    for (unsigned c = 0; c < 3; ++c) {
        std::sort(v[c].begin(), v[c].end());
        if (v[c].size() % 2)
            odd[n++] = c;
    }
    if (!n)
        return 0;
    using U = std::uint64_t;
    auto dist = [&](unsigned c, unsigned d) {
        U best = std::numeric_limits<U>::max();
        std::size_t i = 0, j = 0;
        while (i < v[c].size() && j < v[d].size()) {
            std::int64_t x = v[c][i], y = v[d][j];
            best = std::min(best, (x >= y ? U(x) - U(y) : U(y) - U(x)));
            if (x < y)
                ++i;
            else
                ++j;
        }
        return best;
    };
    auto x = odd[0], y = odd[1], z = 3 - x - y;
    auto direct = dist(x, y), left = dist(x, z), right = dist(y, z);
    return left >= direct || right >= direct - left ? direct : left + right;
}
} // namespace eez::daily
