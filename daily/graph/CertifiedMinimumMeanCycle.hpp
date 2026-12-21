#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CertifiedMinimumMeanCycle.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CertifiedMinimumMeanCycle.hpp.html

#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MeanCycleEdge {
    int from, to;
    std::int64_t weight;
};

struct MinimumMeanCycleCertificate {
    __int128 numerator;
    int denominator;
    std::vector<int> cycle;  // Original directed edge IDs, in traversal order.
    std::vector<__int128> potential;
};

inline std::optional<MinimumMeanCycleCertificate> certified_minimum_mean_cycle(
    int n, std::span<const MeanCycleEdge> edges,
    std::uint64_t max_relaxation_work = std::numeric_limits<std::uint64_t>::max()) {
    using Wide = __int128;
    if (n < 0 || edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::invalid_argument("invalid mean-cycle graph size");
    const int m = static_cast<int>(edges.size());
    std::vector<std::vector<int>> out(n), in(n);
    for (int i = 0; i < m; ++i) {
        const auto [u, v, w] = edges[i];
        if (u < 0 || v < 0 || u >= n || v >= n)
            throw std::out_of_range("invalid mean-cycle edge endpoint");
        out[u].push_back(i);
        in[v].push_back(i);
    }
    std::vector<int> order;
    std::vector<unsigned char> seen(n);
    std::vector<std::pair<int, std::size_t>> stack;
    for (int s = 0; s < n; ++s) if (!seen[s]) {
        seen[s] = 1;
        stack.emplace_back(s, 0);
        while (!stack.empty()) {
            auto& [u, next] = stack.back();
            if (next == out[u].size()) {
                order.push_back(u);
                stack.pop_back();
            } else {
                const int v = edges[out[u][next++]].to;
                if (!seen[v]) {
                    seen[v] = 1;
                    stack.emplace_back(v, 0);
                }
            }
        }
    }

    // Kosaraju enumerates SCCs in topological order.
    struct Component { std::vector<int> vertices, internal; };
    std::vector<Component> components;
    std::vector<int> comp(n, -1);
    std::vector<int> todo;
    for (auto s = order.rbegin(); s != order.rend(); ++s) if (comp[*s] < 0) {
        const int c = static_cast<int>(components.size());
        auto& part = components.emplace_back();
        comp[*s] = c;
        todo.push_back(*s);
        while (!todo.empty()) {
            const int v = todo.back();
            todo.pop_back();
            part.vertices.push_back(v);
            for (int e : in[v]) {
                const int u = edges[e].from;
                if (comp[u] < 0) {
                    comp[u] = c;
                    todo.push_back(u);
                }
                if (comp[u] == c) part.internal.push_back(e);
            }
        }
    }

    struct Rational { Wide p; int q; };
    const auto less = [](Rational a, Rational b) { return a.p * b.q < b.p * a.q; };
    std::optional<Rational> best;
    int best_comp = -1;
    std::vector<Wide> dp(n), next(n), final(n);
    std::vector<Rational> maxima(n);
    // No sentinel is needed: every vertex in a cyclic SCC has an internal predecessor.
    std::vector<int> first_in(n, -1);
    for (int c = 0; c < static_cast<int>(components.size()); ++c) {
        const auto& [vertices, internal] = components[c];
        if (internal.empty()) continue;
        const auto w = edges[internal.front()].weight;
        Rational value{w, 1};
        if (!std::all_of(internal.begin(), internal.end(), [&](int e) { return edges[e].weight == w; })) {
            const int k = static_cast<int>(vertices.size());
            const auto work = static_cast<__uint128_t>(5) * k * internal.size();
            if (work > max_relaxation_work) throw std::length_error("mean-cycle work budget exceeded");
            max_relaxation_work -= static_cast<std::uint64_t>(work);
            for (int e : internal) first_in[edges[e].to] = e;
            const auto advance = [&] {
                for (int v : vertices) {
                    const auto& e = edges[first_in[v]];
                    next[v] = dp[e.from] + e.weight;
                }
                for (int id : internal) {
                    const auto& e = edges[id];
                    next[e.to] = std::min(next[e.to], dp[e.from] + e.weight);
                }
                dp.swap(next);
            };
            for (int v : vertices) dp[v] = 0;
            for (int j = 0; j < k; ++j) advance();
            for (int v : vertices) {
                final[v] = dp[v];
                maxima[v] = {dp[v], k};
                dp[v] = 0;
            }
            for (int j = 1; j < k; ++j) {
                advance();
                for (int v : vertices) {
                    const Rational x{final[v] - dp[v], k - j};
                    if (less(maxima[v], x)) maxima[v] = x;
                }
            }
            value = maxima[vertices.front()];
            for (int v : vertices) if (less(maxima[v], value)) value = maxima[v];
        }
        if (!best || less(value, *best)) {
            best = value;
            best_comp = c;
        }
    }
    if (!best) return std::nullopt;
    auto [p, q] = *best;
    const int g = std::gcd(static_cast<int>(p % q), q);
    p /= g;
    q /= g;
    const auto reduced = [&](int id) { return Wide(q) * edges[id].weight - p; };

    std::vector<Wide> potential(n), shift(components.size());
    // Local shortest distances from a zero-cost source reaching every SCC vertex.
    for (const auto& [vertices, internal] : components) {
        if (std::all_of(internal.begin(), internal.end(), [&](int e) { return reduced(e) >= 0; }))
            continue;
        for (std::size_t j = 1; j < vertices.size(); ++j) {
            bool changed = false;
            for (int id : internal) {
                const auto& e = edges[id];
                const Wide candidate = potential[e.from] + reduced(id);
                if (candidate < potential[e.to]) {
                    potential[e.to] = candidate;
                    changed = true;
                }
            }
            if (!changed) break;
        }
    }
    for (int c = 0; c < static_cast<int>(components.size()); ++c) {
        for (int u : components[c].vertices) {
            potential[u] += shift[c];
            for (int id : out[u]) {
                const int v = edges[id].to;
                if (comp[v] != c)
                    shift[comp[v]] = std::min(shift[comp[v]], potential[u] + reduced(id) - potential[v]);
            }
        }
    }

    std::fill(seen.begin(), seen.end(), 0);
    std::vector<int> parent_edge(n, -1);
    for (int s : components[best_comp].vertices) if (!seen[s]) {
        seen[s] = 1;
        stack.emplace_back(s, 0);
        while (!stack.empty()) {
            auto& [u, i] = stack.back();
            if (i == out[u].size()) {
                seen[u] = 2;
                stack.pop_back();
                continue;
            }
            const int id = out[u][i++];
            const int v = edges[id].to;
            if (comp[v] != best_comp || potential[v] != potential[u] + reduced(id)) continue;
            if (seen[v] == 1) {
                std::vector<int> cycle{id};
                for (int x = u; x != v; x = edges[parent_edge[x]].from)
                    cycle.push_back(parent_edge[x]);
                std::reverse(cycle.begin(), cycle.end());
                return MinimumMeanCycleCertificate{p, q, std::move(cycle), std::move(potential)};
            }
            if (!seen[v]) {
                seen[v] = 1;
                parent_edge[v] = id;
                stack.emplace_back(v, 0);
            }
        }
    }
    throw std::logic_error("minimum mean cycle has no tight witness");
}

} // namespace eez::daily
