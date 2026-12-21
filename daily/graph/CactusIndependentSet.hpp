#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusIndependentSet.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CactusIndependentSet.hpp.html
#include "BlockCutForest.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct CactusIndependentSet { long long weight = 0; std::vector<int> vertices; };

// A pin is -1 (free), 0 (excluded), or 1 (selected).
inline std::optional<CactusIndependentSet> maximum_cactus_independent_set(
    std::span<const long long> weights,std::span<const std::pair<int,int>> edges,
    std::span<const int> pins = {}) {
    using I = long long;
    using U = unsigned long long;
    using Id = std::size_t;
    using Pair = std::array<I,2>;
    constexpr I absent = std::numeric_limits<I>::min();
    constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());
    if (weights.size() > static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("cactus independent set size");
    if (!pins.empty() && pins.size() != weights.size())
        throw std::invalid_argument("cactus independent set pins size");
    const int n = static_cast<int>(weights.size());
    std::vector<bool> loop(n);
    std::vector<std::pair<int,int>> nonloop;
    for (auto [u,v] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("cactus independent set vertex");
        if (u == v) loop[u] = true;
        else nonloop.emplace_back(u,v);
    }
    U absolute = 0;
    std::vector<Pair> dp(n);
    for (int v = 0; v < n; ++v) {
        const I w = weights[v];
        const U mag = w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w);
        if (mag > limit-absolute) throw std::overflow_error("sum of absolute cactus weights");
        absolute += mag;
        const int pin = pins.empty() ? -1 : pins[v];
        if (pin < -1 || pin > 1) throw std::invalid_argument("invalid cactus independent set pin");
        dp[v] = {pin == 1 ? absent : 0, pin == 0 || loop[v] ? absent : w};
    }

    const BlockCutForest cut(n,nonloop);
    const auto& blocks = cut.blocks();
    std::vector<std::vector<int>> block_edges(blocks.size());
    for (Id e = 0; e < nonloop.size(); ++e)
        block_edges[cut.edge_blocks()[e]].push_back(static_cast<int>(e));
    std::vector<std::vector<Id>> incident(n);
    for (Id b = 0; b < blocks.size(); ++b) if (!block_edges[b].empty())
        for (int v : blocks[b]) incident[v].push_back(b);
    std::vector<std::vector<int>> child(blocks.size());
    std::vector<int> parent(blocks.size(),-1), order, roots;
    std::vector<std::array<int,2>> adjacent(n);
    std::vector<int> degree(n);
    std::vector<bool> seen(n);
    auto other = [&](int e,int v) {
        const auto [u,w] = nonloop[e]; return v == u ? w : u;
    };
    auto bad = [] { throw std::invalid_argument("expected a cactus graph"); };

    for (int r = 0; r < n; ++r) if (!seen[r]) {
        Id i = order.size();
        roots.push_back(r); order.push_back(r); seen[r] = true;
        while (i < order.size()) {
            const int u = order[i++];
            for (Id b : incident[u]) if (parent[b] < 0) {
                parent[b] = u;
                if (block_edges[b].size() == 1) child[b].push_back(other(block_edges[b][0],u));
                else {
                    if (blocks[b].size() != block_edges[b].size()) bad();
                    for (int v : blocks[b]) degree[v] = 0;
                    for (int e : block_edges[b]) {
                        auto [x,y] = nonloop[e];
                        for (int v : {x,y}) {
                            if (degree[v] == 2) bad();
                            adjacent[v][degree[v]++] = e;
                        }
                    }
                    for (int v : blocks[b]) if (degree[v] != 2) bad();
                    int v = u,prev = -1;
                    do {
                        const int e = adjacent[v][adjacent[v][0] == prev];
                        v = other(e,v); prev = e;
                        if (v != u) child[b].push_back(v);
                    } while (v != u);
                    if (child[b].size()+1 != blocks[b].size()) bad();
                }
                for (int v : child[b]) {
                    if (seen[v]) bad();
                    seen[v] = true; order.push_back(v);
                }
            }
        }
    }

    auto add = [&](I a,I b) { return a == absent || b == absent ? absent : a+b; };
    std::vector<bool> best_prev;
    auto solve_block = [&](Id b,int fixed,std::vector<int>* chosen) {
        Pair row{absent,absent};
        row[fixed] = 0;
        if (chosen) best_prev.clear();
        for (int v : child[b]) {
            const bool prior = row[1] > row[0];
            if (chosen) best_prev.push_back(prior);
            row = {add(row[prior],dp[v][0]),add(row[0],dp[v][1])};
        }
        int use = !fixed && row[1] > row[0];
        const I result = row[use];
        if (chosen) {
            chosen->resize(child[b].size());
            for (Id i = child[b].size(); i-- > 0;) {
                (*chosen)[i] = use;
                use = use ? 0 : best_prev[i];
            }
        }
        return result;
    };
    for (auto i = order.rbegin(); i != order.rend(); ++i) {
        const int u = *i;
        for (Id b : incident[u]) if (parent[b] == u)
            for (int use = 0; use < 2; ++use)
                dp[u][use] = add(dp[u][use],solve_block(b,use,nullptr));
    }

    CactusIndependentSet ans;
    std::vector<std::pair<int,int>> todo;
    for (int r : roots) {
        const int use = dp[r][1] > dp[r][0];
        if (dp[r][use] == absent) return std::nullopt;
        ans.weight += dp[r][use]; todo.emplace_back(r,use);
    }
    std::vector<int> chosen;
    while (!todo.empty()) {
        const auto [u,use] = todo.back(); todo.pop_back();
        if (use) ans.vertices.push_back(u);
        for (Id b : incident[u]) if (parent[b] == u) {
            solve_block(b,use,&chosen);
            for (Id i = 0; i < child[b].size(); ++i) todo.emplace_back(child[b][i],chosen[i]);
        }
    }
    return ans;
}

} // namespace eez::daily
