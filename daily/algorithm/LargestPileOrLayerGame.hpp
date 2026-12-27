#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestPileOrLayerGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestPileOrLayerGame.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace eez::daily {
inline bool largest_pile_or_layer_game(std::span<const std::uint32_t> piles) {
    std::vector<std::uint32_t> a(piles.begin(), piles.end());
    std::sort(a.begin(), a.end(), std::greater<>());
    std::size_t d = 0;
    while (d < a.size() && a[d] > d)
        ++d;
    if (!d)
        return true;
    auto i = d - 1;
    std::size_t h = d;
    while (h < a.size() && a[h] > i)
        ++h;
    return (a[i] - d) % 2 || (h - d) % 2;
}
} // namespace eez::daily
