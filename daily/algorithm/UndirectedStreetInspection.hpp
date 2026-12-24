#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UndirectedStreetInspection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UndirectedStreetInspection.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/SmallTerminalTJoin.hpp"
namespace eez::daily {
struct StreetInspectionPlan {
    std::uint64_t cost;
    std::vector<std::size_t> edges;
};
// Traverse every given undirected edge >=1 time, from depot to requested finish.
inline std::optional<StreetInspectionPlan>
undirected_street_inspection(int n, std::span<const TJoinEdge> edges, int depot, int finish) {
    using namespace transport_detail;
    auto valid = [&](int v) { return v >= 0 && v < n; };
    check(valid(depot) && valid(finish));
    std::vector<int> odd(n);
    odd[depot] ^= 1;
    odd[finish] ^= 1;
    std::vector<std::vector<std::size_t>> adj(n);
    std::vector<std::size_t> original;
    U base = 0;
    auto put = [&](std::size_t e) {
        auto [u, v, w] = edges[e];
        (void)w;
        auto id = original.size();
        original.push_back(e);
        adj[u].push_back(id);
        adj[v].push_back(id);
    };
    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto [u, v, w] = edges[i];
        check(valid(u) && valid(v) && w >= 0);
        odd[u] ^= 1;
        odd[v] ^= 1;
        base = add(base, U(w));
        put(i);
    }
    std::vector<int> term;
    for (int v = 0; v < n; ++v)
        if (odd[v])
            term.push_back(v);
    auto join = minimum_small_terminal_t_join(n, edges, term);
    if (!join)
        return std::nullopt;
    for (auto e : join->edges)
        put(e);
    std::vector<bool> used(original.size());
    std::vector<int> verts{depot};
    std::vector<std::size_t> stack, back;
    while (!verts.empty()) {
        int u = verts.back();
        auto &list = adj[u];
        while (!list.empty() && used[list.back()])
            list.pop_back();
        if (list.empty()) {
            verts.pop_back();
            if (!stack.empty()) {
                back.push_back(original[stack.back()]);
                stack.pop_back();
            }
            continue;
        }
        auto id = list.back();
        list.pop_back();
        used[id] = true;
        auto [a, b, w] = edges[original[id]];
        (void)w;
        verts.push_back(u == a ? b : a);
        stack.push_back(id);
    }
    if (back.size() != original.size())
        return std::nullopt;
    std::reverse(back.begin(), back.end());
    return StreetInspectionPlan{add(base, U(join->weight)), std::move(back)};
}
} // namespace eez::daily
