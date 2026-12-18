#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ForestRadiusSite {
    std::int64_t cost;
    bool required = true;
    enum class Placement { Optional, Forbidden, Forced };
    Placement placement = Placement::Optional;
};

struct WeightedForestRadiusCover {
    std::int64_t cost = 0;
    std::vector<int> centers;
};

inline std::optional<WeightedForestRadiusCover> minimum_weight_forest_radius_cover(
    std::span<const ForestRadiusSite> sites, std::span<const std::pair<int,int>> edges, int radius) {
    constexpr auto max_int = std::numeric_limits<int>::max();
    constexpr auto max_cost = std::numeric_limits<std::int64_t>::max();
    constexpr auto min_cost = std::numeric_limits<std::int64_t>::min();
    if (radius < 0 || sites.size() > static_cast<std::size_t>(max_int))
        throw std::invalid_argument("forest radius cover: invalid size or radius");
    const int n = static_cast<int>(sites.size());
    radius = std::min(radius, std::max(0, n-1));
    const int far = radius+1;
    std::int64_t positive = 0, negative = 0;
    for (auto s : sites) if (s.placement != ForestRadiusSite::Placement::Forbidden) {
        if (s.cost >= 0) {
            if (s.cost > max_cost-positive) throw std::overflow_error("forest radius cover: cost budget");
            positive += s.cost;
        } else {
            if (s.cost < min_cost-negative) throw std::overflow_error("forest radius cover: cost budget");
            negative += s.cost;
        }
    }

    std::vector<std::vector<std::pair<int,std::size_t>>> adj(n);
    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto [u,v] = edges[i];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::invalid_argument("forest radius cover: vertex out of range");
        adj[u].emplace_back(v,i);
        adj[v].emplace_back(u,i);
    }
    std::vector<int> parent(n,-2), order, roots;
    std::vector<std::size_t> parent_edge(n,edges.size());
    std::vector<std::vector<int>> children(n);
    for (int r = 0; r < n; ++r) if (parent[r] == -2) {
        parent[r] = -1;
        roots.push_back(r);
        auto q = order.size();
        order.push_back(r);
        for (; q < order.size(); ++q) {
            const int v = order[q];
            for (const auto& [u,id] : adj[v]) {
                if (id == parent_edge[v]) continue;
                if (parent[u] != -2) throw std::invalid_argument("forest radius cover: not a forest");
                parent[u] = v;
                parent_edge[u] = id;
                children[v].push_back(u);
                order.push_back(u);
            }
        }
    }

    // nearest chosen center (capped), deepest still uncovered demand (-1 if none)
    struct State { int near, uncovered; std::int64_t cost; std::size_t left = 0, right = 0; };
    std::vector<std::vector<std::vector<State>>> trace(n);
    using Placement = ForestRadiusSite::Placement;
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        const int v = *it;
        auto& stages = trace[v];
        stages.emplace_back();
        if (sites[v].placement != Placement::Forced)
            stages.back().push_back({far, sites[v].required ? 0 : -1, 0});
        if (sites[v].placement != Placement::Forbidden)
            stages.back().push_back({0, -1, sites[v].cost});

        for (int u : children[v]) {
            const auto& lhs = stages.back();
            const auto& rhs = trace[u].back();
            std::map<std::pair<int,int>,std::size_t> index;
            std::vector<State> next;
            for (std::size_t j = 0; j < rhs.size(); ++j) {
                const auto b = rhs[j];
                if (b.uncovered == radius) continue;
                const int b_near = b.near == far ? far : b.near+1;
                const int b_uncovered = b.uncovered < 0 ? -1 : b.uncovered+1;
                for (std::size_t i = 0; i < lhs.size(); ++i) {
                    const auto a = lhs[i];
                    const int near = std::min(a.near,b_near);
                    const int ua = a.uncovered >= 0 && b_near <= radius-a.uncovered ? -1 : a.uncovered;
                    const int ub = b_uncovered >= 0 && a.near <= radius-b_uncovered ? -1 : b_uncovered;
                    const int uncovered = std::max(ua,ub);
                    const auto cost = a.cost+b.cost;
                    const auto [entry, fresh] = index.try_emplace({near,uncovered},next.size());
                    if (fresh) next.push_back({near,uncovered,cost,i,j});
                    else if (cost < next[entry->second].cost) next[entry->second] = {near,uncovered,cost,i,j};
                }
            }
            stages.push_back(std::move(next));
        }
    }

    WeightedForestRadiusCover result;
    std::vector<std::pair<int,std::size_t>> queue;
    for (int r : roots) {
        const auto& states = trace[r].back();
        auto best = states.size();
        for (std::size_t i = 0; i < states.size(); ++i)
            if (states[i].uncovered < 0 && (best == states.size() || states[i].cost < states[best].cost))
                best = i;
        if (best == states.size()) return std::nullopt;
        result.cost += states[best].cost;
        queue.emplace_back(r,best);
    }
    while (!queue.empty()) {
        auto [v,i] = queue.back();
        queue.pop_back();
        for (auto j = children[v].size(); j > 0; --j) {
            const auto s = trace[v][j][i];
            queue.emplace_back(children[v][j-1],s.right);
            i = s.left;
        }
        if (trace[v][0][i].near == 0) result.centers.push_back(v);
    }
    return result;
}

} // namespace eez::daily
