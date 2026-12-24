#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteTokenSwapDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTokenSwapDistance.hpp.html
#include "detail/YardRanks.hpp"
namespace eez::daily {
// Distinct labels; swaps must connect opposite fixed shores of a complete bipartite graph.
inline std::optional<std::int64_t> bipartite_token_swap_distance(std::span<const int> p,
                                                                 std::span<const int> q,
                                                                 std::span<const int> shore) {
    using namespace transport_detail;
    check(shore.size() == p.size());
    bits(shore);
    auto a = ranks(p, q);
    if (!a)
        return std::nullopt;
    int n = size(p.size()), mono[2] = {0, 0};
    std::int64_t cost = 0;
    std::vector<bool> visited(n);
    for (int i = 0; i < n; ++i)
        if (!visited[i]) {
            int seen = 0, len = 0;
            for (int j = i; !visited[j]; j = (*a)[j]) {
                visited[j] = true;
                seen |= 1 << shore[j];
                ++len;
            }
            cost += len - 1;
            if (len > 1 && seen != 3)
                ++mono[seen == 1 ? 0 : 1];
        }
    if (cost && (std::find(shore.begin(), shore.end(), 0) == shore.end() ||
                 std::find(shore.begin(), shore.end(), 1) == shore.end()))
        return std::nullopt;
    return cost + 2LL * std::max(mono[0], mono[1]);
}
} // namespace eez::daily
