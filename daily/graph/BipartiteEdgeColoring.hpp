#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteEdgeColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteEdgeColoring.hpp.html
#include "BipartiteMatchingAnalysis.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BipartiteEdgeColoring {
    int colors = 0;
    std::vector<int> edge_colors;
};

inline BipartiteEdgeColoring color_bipartite_edges(
    int left, int right, std::span<const std::pair<int, int>> edges) {
    using Size = std::size_t;
    using Edge = std::pair<int, int>;
    constexpr int max_id = std::numeric_limits<int>::max();
    if (left < 0 || right < 0) throw std::invalid_argument("negative bipartite side size");
    if (edges.size() > static_cast<Size>(max_id)) throw std::length_error("too many bipartite edges");
    if (edges.empty()) return {};

    std::vector<int> left_degree(left), right_degree(right);
    int delta = 0;
    for (const auto& [u, v] : edges) {
        if (u < 0 || u >= left || v < 0 || v >= right)
            throw std::out_of_range("bipartite coloring endpoint outside graph");
        delta = std::max(delta, std::max(++left_degree[u], ++right_degree[v]));
    }

    // Pack vertices without ever splitting the incidence list of a vertex.
    const auto pack = [&](std::vector<int>& degree) {
        std::vector<int> deficit;
        for (int& d : degree) {
            if (!d) continue;
            if (deficit.empty() || d > deficit.back()) deficit.push_back(delta);
            deficit.back() -= d;
            d = static_cast<int>(deficit.size() - 1);
        }
        return deficit;
    };
    auto ld = pack(left_degree), rd = pack(right_degree);
    const int k = static_cast<int>(std::max(ld.size(), rd.size()));
    if (k > (max_id - 2) / 2 || delta > max_id / k)
        throw std::length_error("regularized bipartite graph is too large");
    ld.resize(k, delta);
    rd.resize(k, delta);
    std::vector<Edge> regular;
    regular.reserve(static_cast<Size>(k) * delta);
    for (const auto& [a, b] : edges) regular.emplace_back(left_degree[a], right_degree[b]);
    for (int a = 0, b = 0; a < k && b < k;) {
        const int count = std::min(ld[a], rd[b]);
        for (int i = 0; i < count; ++i) regular.emplace_back(a, b);
        ld[a] -= count; rd[b] -= count;
        if (!ld[a]) ++a;
        if (!rd[b]) ++b;
    }

    BipartiteEdgeColoring result{delta, std::vector<int>(edges.size())};
    const auto paint = [&](int id, int color) {
        if (static_cast<Size>(id) < edges.size()) result.edge_colors[id] = color;
    };
    const auto solve = [&](const auto& self, std::vector<int> ids, int d, int first) -> void {
        if (d == 1) {
            for (int id : ids) paint(id, first);
            return;
        }
        if (d % 2) {
            std::vector<Edge> graph;
            graph.reserve(ids.size());
            for (int id : ids) graph.push_back(regular[id]);
            const auto matching = analyze_bipartite_matching(k, k, graph).matching;
            if (matching.size() != static_cast<Size>(k))
                throw std::logic_error("regular graph must admit a perfect matching");
            for (int id : matching) { paint(ids[id], first); ids[id] = -1; }
            ids.erase(std::remove(ids.begin(), ids.end(), -1), ids.end());
            ++first;
            --d;
        }
        std::array<std::vector<int>, 2> halves;
        {
            std::vector<std::array<int, 2>> mate(ids.size());
            for (int side : {0, 1}) {
                std::vector<int> pending(k, -1);
                for (int i = 0; i < static_cast<int>(ids.size()); ++i) {
                    const auto [a, b] = regular[ids[i]];
                    int& prev = pending[side ? b : a];
                    if (prev == -1) prev = i;
                    else { mate[i][side] = prev; mate[prev][side] = i; prev = -1; }
                }
            }
            for (auto& half : halves) half.reserve(ids.size() / 2);
            // Pairings form even alternating cycles. Split each pair between colors.
            for (int i = 0; i < static_cast<int>(ids.size()); ++i) {
                if (ids[i] == -1) continue;
                int j = i, side = 0;
                do {
                    halves[side].push_back(ids[j]);
                    ids[j] = -1;
                    j = mate[j][side];
                    side ^= 1;
                } while (j != i);
            }
        }
        std::vector<int>().swap(ids);
        self(self, std::move(halves[0]), d / 2, first);
        self(self, std::move(halves[1]), d / 2, first + d / 2);
    };
    std::vector<int> ids(regular.size());
    for (Size i = 0; i < ids.size(); ++i) ids[i] = static_cast<int>(i);
    solve(solve, std::move(ids), delta, 0);
    return result;
}

} // namespace eez::daily
