#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloodSeedCompletion.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/FloodSeedCompletion.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/StronglyConnectedComponents.hpp"
#include <optional>
namespace eez::daily {
inline std::optional<std::vector<int>> flood_seed_completion(const std::vector<std::vector<int>> &g,
                                                             std::span<const int> p,
                                                             std::span<const int> q) {
    using namespace transport_detail;
    int n = size(g.size());
    check(g.size() == p.size() && g.size() == q.size());
    bits(p);
    bits(q);
    for (auto &v : g)
        for (int u : v)
            check(u >= 0 && u < n);
    for (int i = 0; i < n; ++i) {
        if (p[i] && !q[i])
            return std::nullopt;
        for (int v : g[i])
            if (q[i] && !q[v])
                return std::nullopt;
    }
    auto s = scc_ids(g);
    std::vector<int> rep(s.count, -1);
    std::vector<bool> pre(s.count);
    for (int i = 0; i < n; ++i)
        if (q[i]) {
            int a = s.id[i];
            rep[a] = i;
            if (p[i])
                pre[a] = true;
            for (int v : g[i])
                if (s.id[v] != a)
                    pre[s.id[v]] = true;
        }
    std::vector<int> out;
    for (int i = 0; i < s.count; ++i)
        if (rep[i] >= 0 && !pre[i])
            out.push_back(rep[i]);
    return out;
}
} // namespace eez::daily
