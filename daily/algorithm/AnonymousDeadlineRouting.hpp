#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnonymousDeadlineRouting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AnonymousDeadlineRouting.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/MaxFlow.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
using AnonymousMoves = std::vector<std::vector<std::pair<int, int>>>;
// Wait or move by one undirected edge; no shared destination and no head-on swap.
inline std::optional<AnonymousMoves>
anonymous_deadline_routing(std::span<const int> p, std::span<const int> q,
                           std::span<const std::pair<int, int>> edges, int rounds,
                           std::size_t max_cells = 100000) {
    using namespace transport_detail;
    check(p.size() == q.size() && rounds >= 0);
    int n = size(p.size());
    bits(p);
    bits(q);
    for (auto [u, v] : edges)
        check(u >= 0 && u < n && v >= 0 && v < n && u != v);
    const auto layer_count = std::size_t(rounds) + 1;
    if (layer_count > max_cells || (n && layer_count > max_cells / std::size_t(n)) ||
        (n && layer_count > std::size_t(std::numeric_limits<int>::max() - 2) / 2 / std::size_t(n)))
        throw std::length_error("routing time grid");
    int agents = 0, goals = 0;
    for (int i = 0; i < n; ++i) {
        agents += p[i];
        goals += q[i];
    }
    if (agents != goals)
        return std::nullopt;
    AnonymousMoves ans(rounds);
    if (!agents)
        return ans;
    int s = 2 * int(layer_count * std::size_t(n)), t = s + 1;
    MaxFlow net(t + 1);
    auto vin = [n](int h, int v) { return 2 * (h * n + v); };
    struct Step {
        int round, u, v;
        std::size_t id;
    };
    std::vector<Step> tr;
    for (int h = 0; h <= rounds; ++h) {
        for (int v = 0; v < n; ++v) {
            int z = vin(h, v);
            net.add_edge(z, z + 1, 1);
            if (!h && p[v])
                net.add_edge(s, z, 1);
            if (h == rounds && q[v])
                net.add_edge(z + 1, t, 1);
            if (h < rounds)
                net.add_edge(z + 1, vin(h + 1, v), 1);
        }
        if (h < rounds)
            for (auto [u, v] : edges) {
                auto a = net.add_edge(vin(h, u) + 1, vin(h + 1, v), 1),
                     b = net.add_edge(vin(h, v) + 1, vin(h + 1, u), 1);
                tr.push_back({h, u, v, a});
                tr.push_back({h, v, u, b});
            }
    }
    if (net.flow(s, t, agents) != agents)
        return std::nullopt;
    std::vector<int> to(n, -1), touched;
    std::size_t j = 0;
    for (int h = 0; h < rounds; ++h) {
        while (j < tr.size() && tr[j].round == h) {
            auto [when, u, v, id] = tr[j++];
            (void)when;
            if (net.edge(id).flow) {
                to[u] = v;
                touched.push_back(u);
            }
        }
        for (int u : touched)
            if (to[to[u]] != u)
                ans[h].emplace_back(u, to[u]);
        for (int u : touched)
            to[u] = -1;
        touched.clear();
    }
    return ans;
}
} // namespace eez::daily
