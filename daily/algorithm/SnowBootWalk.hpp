#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SnowBootWalk.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/SnowBootWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
struct SnowBoot {
    int depth, step;
};
// Each later boot can replace the current one at a tile supported by BOTH boots.
inline std::optional<int> snow_boot_walk(std::span<const int> tiles, std::span<const SnowBoot> boots) {
    using namespace transport_detail;
    int n = size(tiles.size()), b = size(boots.size());
    check(n > 0);
    for (int a : tiles)
        check(a >= 0);
    for (auto boot : boots)
        check(boot.depth >= 0 && boot.step >= 0);
    if (!b || tiles[0] > boots[0].depth)
        return std::nullopt;
    std::vector<bool> reached(n);
    reached[0] = true;
    for (int h = 0; h < b; ++h) {
        auto boot = boots[h];
        int last = -1;
        for (int i = 0; i < n; ++i)
            if (tiles[i] <= boot.depth) {
                if (reached[i] || (last >= 0 && i - last <= boot.step)) {
                    last = i;
                    reached[i] = true;
                    if (i == n - 1)
                        return h;
                }
            }
    }
    return std::nullopt;
}
} // namespace eez::daily
