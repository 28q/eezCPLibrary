#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedCycleReorientation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedCycleReorientation.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Reverse all arcs of a currently directed simple cycle. Parallel-edge 2-cycles allowed.
inline std::optional<std::vector<std::vector<int>>>
directed_cycle_reorient(int n, std::span<const std::pair<int, int>> arcs,
                        std::span<const int> reverse) {
    using namespace transport_detail;
    check(n >= 0 && arcs.size() == reverse.size());
    int m = size(arcs.size());
    bits(reverse);
    std::vector<std::vector<int>> out(n), cycles;
    std::vector<int> imbalance(n), at(n, -1);
    for (int i = 0; i < m; ++i) {
        auto [u, v] = arcs[i];
        check(0 <= u && u < n && 0 <= v && v < n && u != v);
        if (reverse[i]) {
            out[u].push_back(i);
            ++imbalance[u];
            --imbalance[v];
        }
    }
    for (int x : imbalance)
        if (x != 0)
            return std::nullopt;
    for (int start = 0; start < n; ++start)
        if (!out[start].empty()) {
            std::vector<int> verts{start}, path;
            at[start] = 0;
            while (!out[verts.back()].empty()) {
                int u = verts.back(), id = out[u].back();
                out[u].pop_back();
                int v = arcs[id].second;
                path.push_back(id);
                if (at[v] < 0) {
                    at[v] = static_cast<int>(verts.size());
                    verts.push_back(v);
                    continue;
                }
                const auto cut = std::size_t(at[v]);
                cycles.emplace_back(path.begin() + at[v], path.end());
                path.resize(cut);
                while (verts.size() > cut + 1) {
                    at[verts.back()] = -1;
                    verts.pop_back();
                }
            }
            at[start] = -1;
        }
    return cycles;
}
} // namespace eez::daily
