#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TubePairUnload.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TubePairUnload.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Each colour occurs exactly twice. Tubes are listed top first.
inline std::optional<std::vector<std::pair<int, int>>>
tube_pair_unload(const std::vector<std::vector<int>> &tubes, int colors) {
    using namespace transport_detail;
    check(colors >= 0);
    int k = size(tubes.size());
    std::vector<int> freq(colors), waiting(colors, -1), pos(k);
    for (auto &t : tubes) {
        (void)size(t.size());
        for (int c : t) {
            check(0 <= c && c < colors);
            check(++freq[c] <= 2);
        }
    }
    for (int a : freq)
        check(a == 2);
    std::vector<std::pair<int, int>> done;
    auto expose = [&](int i) {
        if (pos[i] == int(tubes[i].size()))
            return;
        int c = tubes[i][pos[i]];
        if (waiting[c] < 0)
            waiting[c] = i;
        else {
            done.emplace_back(waiting[c], i);
            waiting[c] = -1;
        }
    };
    for (int i = 0; i < k; i++)
        expose(i);
    for (std::size_t t = 0; t < done.size(); ++t) {
        auto [u, v] = done[t];
        ++pos[u];
        ++pos[v];
        expose(u);
        expose(v);
    }
    if (done.size() != std::size_t(colors))
        return std::nullopt;
    return done;
}
} // namespace eez::daily
