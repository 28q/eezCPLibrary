#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Tournament.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html
#include "TournamentHamiltonian.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {

// A complete orientation, with vertices 0..size()-1 and no self-loops.
class Tournament {
public:
    struct Decomposition {
        std::vector<int> id;
        // Every vertex in groups[i] beats every vertex in groups[j] for i < j.
        std::vector<std::vector<int>> groups;
    };

private:
    std::vector<std::vector<bool>> adj_;
    std::vector<int> out_;
    mutable bool ready_ = false;
    mutable Decomposition components_;

    static int checked_size(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("Tournament size");
        return static_cast<int>(n);
    }
    void check(int v) const {
        if (v < 0 || v >= size()) throw std::out_of_range("Tournament vertex");
    }
    std::optional<std::array<int, 3>> triangle_in(const std::vector<int>& vertices) const {
        const int n = static_cast<int>(vertices.size());
        const auto order = tournament_hamiltonian_path(n, [&](int u, int v) {
            return adj_[vertices[u]][vertices[v]];
        });
        // A backward edge of minimum span closes a triangle with its predecessor.
        for (int span = 2; span < n; ++span) for (int i = 0; i < n - span; ++i) {
            const int a = vertices[order[i]], b = vertices[order[i + span - 1]];
            const int c = vertices[order[i + span]];
            if (adj_[c][a]) return std::array<int, 3>{a, b, c};
        }
        return std::nullopt;
    }
    void build_scc() const {
        if (ready_) return;
        const int n = size();
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int a, int b) {
            return out_[a] != out_[b] ? out_[a] > out_[b] : a < b;
        });
        Decomposition result;
        result.id.resize(n);
        std::int64_t sum = 0;
        int first = 0;
        for (int i = 0; i < n; ++i) {
            sum += out_[order[i]];
            const std::int64_t k = static_cast<std::int64_t>(i) + 1;
            // Equality holds exactly when this prefix has no incoming arc.
            if (sum != k * (k - 1) / 2 + k * (n - k)) continue;
            const int id = static_cast<int>(result.groups.size());
            result.groups.emplace_back(order.begin() + first, order.begin() + i + 1);
            for (int j = first; j <= i; ++j) result.id[order[j]] = id;
            first = i + 1;
        }
        components_ = std::move(result);
        ready_ = true;
    }

public:
    // Initially u -> v exactly when u < v. There are no missing edges.
    explicit Tournament(int n = 0) {
        if (n < 0) throw std::invalid_argument("negative Tournament size");
        adj_.assign(n, std::vector<bool>(n));
        out_.resize(n);
        for (int u = 0; u < n; ++u) {
            out_[u] = n - 1 - u;
            for (int v = u + 1; v < n; ++v) adj_[u][v] = true;
        }
    }
    // Both directions are queried and checked, but beats(v,v) is never called.
    template<class Beats>
    Tournament(int n, Beats beats) : Tournament(n) {
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) {
            const bool uv = static_cast<bool>(beats(u, v));
            const bool vu = static_cast<bool>(beats(v, u));
            if (uv == vu) throw std::invalid_argument("not a Tournament");
            if (!uv) flip_edge(u, v);
        }
    }
    // Square '0'/'1' matrix, zero diagonal, exactly one 1 per unordered pair.
    explicit Tournament(const std::vector<std::string>& matrix)
        : Tournament(checked_size(matrix.size())) {
        const int n = size();
        for (int u = 0; u < n; ++u) {
            if (matrix[u].size() != matrix.size())
                throw std::invalid_argument("Tournament matrix shape");
            for (char c : matrix[u]) if (c != '0' && c != '1')
                throw std::invalid_argument("Tournament matrix entry");
            if (matrix[u][u] != '0') throw std::invalid_argument("Tournament self-loop");
        }
        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) {
            if (matrix[u][v] == matrix[v][u])
                throw std::invalid_argument("not a Tournament");
            if (matrix[u][v] == '0') flip_edge(u, v);
        }
    }

    int size() const { return static_cast<int>(adj_.size()); }
    bool beats(int u, int v) const { check(u); check(v); return adj_[u][v]; }
    int out_degree(int v) const { check(v); return out_[v]; }
    int in_degree(int v) const { check(v); return size() - 1 - out_[v]; }
    const std::vector<int>& out_degrees() const { return out_; }
    std::vector<int> in_degrees() const {
        auto result = out_;
        for (int& d : result) d = size() - 1 - d;
        return result;
    }
    std::vector<int> out_neighbors(int v) const {
        check(v);
        std::vector<int> result;
        result.reserve(out_[v]);
        for (int u = 0; u < size(); ++u) if (adj_[v][u]) result.push_back(u);
        return result;
    }
    std::vector<int> in_neighbors(int v) const {
        check(v);
        std::vector<int> result;
        result.reserve(size() - 1 - out_[v]);
        for (int u = 0; u < size(); ++u) if (adj_[u][v]) result.push_back(u);
        return result;
    }
    std::optional<int> source() const {
        for (int v = 0; v < size(); ++v) if (out_[v] == size() - 1) return v;
        return std::nullopt;
    }
    std::optional<int> sink() const {
        for (int v = 0; v < size(); ++v) if (out_[v] == 0) return v;
        return std::nullopt;
    }
    void flip_edge(int u, int v) {
        check(u); check(v);
        if (u == v) throw std::invalid_argument("Tournament self-loop");
        const bool uv = adj_[u][v];
        adj_[u][v] = !uv; adj_[v][u] = uv;
        out_[u] += uv ? -1 : 1;
        out_[v] += uv ? 1 : -1;
        ready_ = false;
    }
    // Copies of this value are independent snapshots; references are not.
    const Decomposition& scc() const { build_scc(); return components_; }
    bool reachable(int u, int v) const {
        check(u); check(v);
        const auto& ids = scc().id;
        return ids[u] <= ids[v];  // Includes the length-zero path u == v.
    }
    bool is_strongly_connected() const {
        return size() != 0 && scc().groups.size() == 1;
    }
    bool is_transitive() const {
        return scc().groups.size() == adj_.size();
    }
    std::optional<std::vector<int>> topological_order() const {
        if (!is_transitive()) return std::nullopt;
        std::vector<int> result;
        result.reserve(size());
        for (const auto& group : scc().groups) result.push_back(group.front());
        return result;
    }
    std::vector<int> hamiltonian_path() const {
        return tournament_hamiltonian_path(size(), [&](int u, int v) { return adj_[u][v]; });
    }
    // A simple directed path containing exactly vertex_count vertices.
    // The empty path exists; an oversized request has no solution.
    std::optional<std::vector<int>> path(int vertex_count) const {
        if (vertex_count < 0) throw std::invalid_argument("negative Tournament path size");
        if (vertex_count > size()) return std::nullopt;
        return tournament_hamiltonian_path(vertex_count, [&](int u, int v) { return adj_[u][v]; });
    }
    // Length counts edges, so this path has edge_count + 1 vertices.
    std::optional<std::vector<int>> path_of_length(int edge_count) const {
        if (edge_count < 0) throw std::invalid_argument("negative Tournament path length");
        if (edge_count >= size()) return std::nullopt;
        return path(edge_count + 1);
    }
    std::optional<std::vector<int>> shortest_path(int source, int target) const {
        check(source); check(target);
        std::vector<int> parent(size(), -1), queue{source};
        parent[source] = source;
        for (std::size_t i = 0; i < queue.size() && parent[target] == -1; ++i) {
            const int v = queue[i];
            for (int u = 0; u < size(); ++u) if (adj_[v][u] && parent[u] == -1) {
                parent[u] = v; queue.push_back(u);
                if (u == target) break;
            }
        }
        if (parent[target] == -1) return std::nullopt;
        std::vector<int> result;
        for (int v = target;; v = parent[v]) {
            result.push_back(v);
            if (v == source) break;
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
    std::optional<std::array<int, 3>> directed_triangle() const {
        std::vector<int> vertices(size());
        std::iota(vertices.begin(), vertices.end(), 0);
        return triangle_in(vertices);
    }
    // Exactly vertex_count distinct vertices (and equally many edges).
    // Cycles have at least three vertices and do not repeat the first at the end.
    std::optional<std::vector<int>> cycle(int vertex_count) const {
        if (vertex_count < 0) throw std::invalid_argument("negative Tournament cycle size");
        if (vertex_count < 3 || vertex_count > size()) return std::nullopt;
        const auto& groups = scc().groups;
        const auto found = std::find_if(groups.begin(), groups.end(), [&](const auto& group) {
            return group.size() >= static_cast<std::size_t>(vertex_count);
        });
        if (found == groups.end()) return std::nullopt;
        const auto& vertices = *found;
        const auto triangle = triangle_in(vertices);
        std::vector<int> result(triangle->begin(), triangle->end());
        result.reserve(vertex_count);
        std::vector<bool> inside(size());
        for (int v : result) inside[v] = true;
        while (result.size() < static_cast<std::size_t>(vertex_count)) {
            const int length = static_cast<int>(result.size());
            std::vector<int> above, below;
            bool inserted = false;
            for (int v : vertices) if (!inside[v]) {
                for (int i = 0; i < length; ++i)
                    if (adj_[result[i]][v] && adj_[v][result[(i + 1) % length]]) {
                        result.insert(result.begin() + i + 1, v);
                        inside[v] = true; inserted = true; break;
                    }
                if (inserted) break;
                // No insertion position means that all incident cycle edges agree.
                (adj_[v][result.front()] ? above : below).push_back(v);
            }
            if (inserted) continue;
            int a = -1, b = -1;
            for (int u : below) {
                for (int v : above) if (adj_[u][v]) { a = u; b = v; break; }
                if (a != -1) break;
            }
            // Strong connectivity guarantees a below -> above edge.
            // Replace one cycle vertex by the two outside vertices, growing by one.
            inside[result[1]] = false;
            result[1] = a;
            result.insert(result.begin() + 2, b);
            inside[a] = inside[b] = true;
        }
        return result;
    }
    std::optional<std::vector<int>> hamiltonian_cycle() const {
        if (size() < 3 || !is_strongly_connected()) return std::nullopt;
        return tournament_hamiltonian_cycle(size(), [&](int u, int v) { return adj_[u][v]; });
    }
    // New vertex i is the old vertex vertices[i]; duplicate IDs are rejected.
    Tournament induced(const std::vector<int>& vertices) const {
        const int n = checked_size(vertices.size());
        std::vector<bool> seen(size());
        for (int v : vertices) {
            check(v);
            if (seen[v]) throw std::invalid_argument("duplicate Tournament vertex");
            seen[v] = true;
        }
        return Tournament(n, [&](int u, int v) { return adj_[vertices[u]][vertices[v]]; });
    }
    Tournament reversed() const {
        return Tournament(size(), [&](int u, int v) { return adj_[v][u]; });
    }
};

} // namespace eez::daily
