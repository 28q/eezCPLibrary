#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeTerminalMulticut.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeTerminalMulticut.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TerminalMulticutEdge { int u, v; long long cost; };
struct TerminalMulticut { long long cost = 0; std::vector<std::size_t> removed_edges; };

// A label of -1 denotes a nonterminal. Terminals of one label need not be connected.
inline TerminalMulticut minimum_tree_terminal_multicut(
    std::span<const int> labels, std::span<const TerminalMulticutEdge> edges) {
    if (labels.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("tree terminal multicut too large");
    const int n = static_cast<int>(labels.size());
    const long long inf = std::numeric_limits<long long>::max();
    long long total = 0;
    std::vector<std::vector<std::pair<int,std::size_t>>> neighbors(n);
    for (std::size_t e = 0; e < edges.size(); ++e) {
        const auto [u,v,w] = edges[e];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("tree terminal multicut endpoint");
        if (w < 0) throw std::invalid_argument("negative tree terminal multicut cost");
        if (w >= inf - total) throw std::overflow_error("tree terminal multicut cost sum");
        total += w;
        neighbors[u].emplace_back(v,e);
        neighbors[v].emplace_back(u,e);
    }
    std::map<int,int> distinct;
    std::vector<int> label(n,-1), parent(n,-2), order, roots;
    for (int v = 0; v < n; ++v) {
        const int x = labels[v];
        if (x < -1) throw std::invalid_argument("invalid tree terminal multicut label");
        if (x >= 0) label[v] = distinct.try_emplace(x,static_cast<int>(distinct.size())).first->second;
    }
    const int k = static_cast<int>(std::max<std::size_t>(1,distinct.size()));
    const auto width = static_cast<std::size_t>(k);
    if (labels.size() > std::vector<long long>().max_size()/width)
        throw std::length_error("tree terminal multicut table too large");
    std::vector<std::size_t> incoming(n,edges.size());
    for (int root = 0; root < n; ++root) if (parent[root] == -2) {
        parent[root] = -1;
        roots.push_back(root);
        std::size_t i = order.size();
        order.push_back(root);
        while (i < order.size()) {
            const int u = order[i++];
            for (auto [v,e] : neighbors[u]) if (e != incoming[u]) {
                if (parent[v] != -2) throw std::invalid_argument("expected a forest");
                parent[v] = u;
                incoming[v] = e;
                order.push_back(v);
            }
        }
    }

    std::vector<long long> table(labels.size()*width), best(n);
    std::vector<int> best_label(n), chosen(n);
    auto dp = [&](int u,int c) -> long long& { return table[static_cast<std::size_t>(u)*width+c]; };
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const int u = *it;
        best[u] = inf;
        for (int c = 0; c < k; ++c) {
            long long value = label[u] >= 0 && c != label[u] ? inf : 0;
            if (value != inf) for (auto [v,e] : neighbors[u]) if (parent[v] == u)
                value += std::min(dp(v,c),best[v]+edges[e].cost);
            dp(u,c) = value;
            if (value < best[u]) { best[u] = value; best_label[u] = c; }
        }
    }

    TerminalMulticut answer;
    for (int v : roots) { answer.cost += best[v]; chosen[v] = best_label[v]; }
    for (int v : order) if (parent[v] != -1) {
        const int c = chosen[parent[v]];
        const auto e = incoming[v];
        if (dp(v,c) > best[v]+edges[e].cost) {
            chosen[v] = best_label[v];
            answer.removed_edges.push_back(e);
        } else {
            chosen[v] = c;
        }
    }
    return answer;
}

} // namespace eez::daily
