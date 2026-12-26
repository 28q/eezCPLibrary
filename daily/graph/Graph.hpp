#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Graph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html
#include <cstddef>
#include <istream>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Each logical edge has one stable ID and one authoritative cost.
// An undirected self-loop has two adjacency entries, both with the same ID.
template<class Cost = long long, bool Directed = false>
class Graph {
public:
    using cost_type = Cost;
    static constexpr bool directed = Directed;
    struct Edge { int from, to; Cost cost; int id; };
    struct Arc { int to, id; };

private:
    std::vector<Edge> edges_;
    std::vector<std::vector<Arc>> adj_;

    void check(int v) const {
        if (v < 0 || v >= size()) throw std::out_of_range("Graph vertex");
    }

public:
    explicit Graph(int n = 0) {
        if (n < 0) throw std::invalid_argument("negative Graph size");
        adj_.resize(n);
    }
    int size() const { return static_cast<int>(adj_.size()); }
    int edge_count() const { return static_cast<int>(edges_.size()); }
    const std::vector<Arc>& operator[](int v) const { check(v); return adj_[v]; }
    const std::vector<Edge>& edges() const { return edges_; }
    const Edge& edge(int id) const { return edges_.at(id); }
    const Cost& cost(const Arc& a) const { return edge(a.id).cost; }
    void set_cost(int id, const Cost& cost) { edges_.at(id).cost = cost; }
    void reserve_edges(int m) {
        if (m < 0) throw std::invalid_argument("negative edge reservation");
        edges_.reserve(m);
    }
    int add_vertex() {
        if (size() == std::numeric_limits<int>::max()) throw std::length_error("Graph size");
        adj_.emplace_back();
        return size() - 1;
    }
    int add_edge(int u, int v, const Cost& cost = Cost{1}) {
        check(u); check(v);
        if (edge_count() == std::numeric_limits<int>::max()) throw std::length_error("Graph edges");
        int id = edge_count();
        // Roll back appended entries if an allocation or a Cost copy throws.
        edges_.push_back({u, v, cost, id});
        try {
            adj_[u].push_back({v, id});
            if constexpr (!Directed) {
                try { adj_[v].push_back({u, id}); }
                catch (...) { adj_[u].pop_back(); throw; }
            }
        } catch (...) { edges_.pop_back(); throw; }
        return id;
    }
    std::vector<std::size_t> out_degrees() const {
        std::vector<std::size_t> d(size());
        for (int v = 0; v < size(); ++v) d[v] = adj_[v].size();
        return d;
    }
    std::vector<std::size_t> in_degrees() const {
        if constexpr (!Directed) return out_degrees();
        std::vector<std::size_t> d(size());
        for (const auto& e : edges_) ++d[e.to];
        return d;
    }
    std::vector<std::pair<int, int>> endpoints() const {
        std::vector<std::pair<int, int>> result;
        result.reserve(edges_.size());
        for (const auto& e : edges_) result.emplace_back(e.from, e.to);
        return result;
    }
    std::vector<std::vector<int>> adjacency() const {
        std::vector<std::vector<int>> result(size());
        for (int v = 0; v < size(); ++v) {
            result[v].reserve(adj_[v].size());
            for (auto a : adj_[v]) result[v].push_back(a.to);
        }
        return result;
    }
    std::vector<std::vector<std::pair<int, Cost>>> weighted_adjacency() const {
        std::vector<std::vector<std::pair<int, Cost>>> result(size());
        for (int v = 0; v < size(); ++v) {
            result[v].reserve(adj_[v].size());
            for (auto a : adj_[v]) result[v].emplace_back(a.to, cost(a));
        }
        return result;
    }
    // CSR is an independent snapshot. Iterate csr[v] just like g[v].
    struct CSR {
        std::vector<std::size_t> offsets;
        std::vector<Arc> arcs;
        int size() const { return static_cast<int>(offsets.size()) - 1; }
        std::span<const Arc> operator[](int v) const {
            if (v < 0 || v >= size()) throw std::out_of_range("CSR vertex");
            return std::span<const Arc>(arcs).subspan(offsets[v], offsets[v+1]-offsets[v]);
        }
    };
    CSR csr() const {
        CSR result;
        result.offsets.push_back(0);
        for (const auto& row : adj_) result.offsets.push_back(result.offsets.back() + row.size());
        result.arcs.reserve(result.offsets.back());
        for (const auto& row : adj_) result.arcs.insert(result.arcs.end(), row.begin(), row.end());
        return result;
    }
    // Reversal and forgetting directions preserve logical edge IDs.
    Graph reversed() const {
        if constexpr (!Directed) return *this;
        Graph result(size()); result.reserve_edges(edge_count());
        for (const auto& e : edges_) result.add_edge(e.to, e.from, e.cost);
        return result;
    }
    Graph<Cost, false> as_undirected() const {
        Graph<Cost, false> result(size()); result.reserve_edges(edge_count());
        for (const auto& e : edges_) result.add_edge(e.from, e.to, e.cost);
        return result;
    }
    // The new vertex i corresponds to vertices[i]. New edge i maps to edge_ids[i].
    // Duplicate vertices are rejected; edge order follows the original IDs.
    Graph induced(std::span<const int> vertices, std::vector<int>& edge_ids) const {
        std::vector<int> index(size(), -1), mapping;
        for (std::size_t i = 0; i < vertices.size(); ++i) {
            int v = vertices[i]; check(v);
            if (index[v] != -1) throw std::invalid_argument("duplicate induced vertex");
            index[v] = static_cast<int>(i);
        }
        Graph result(static_cast<int>(vertices.size()));
        for (const auto& e : edges_) if (index[e.from] >= 0 && index[e.to] >= 0) {
            result.add_edge(index[e.from], index[e.to], e.cost);
            mapping.push_back(e.id);
        }
        edge_ids = std::move(mapping);
        return result;
    }
    // Reads exactly m edges; base is 0 or 1. Failure throws, with no partial graph returned.
    static Graph read(std::istream& in, int n, int m, bool weighted = false, int base = 1) {
        if (m < 0 || (base != 0 && base != 1)) throw std::invalid_argument("Graph input options");
        Graph result(n); result.reserve_edges(m);
        for (int i = 0; i < m; ++i) {
            long long u, v;
            Cost w{1};
            if (!(in >> u >> v) || (weighted && !(in >> w))) throw std::runtime_error("Graph input");
            if (u < base || v < base || u - base >= n || v - base >= n)
                throw std::out_of_range("Graph input vertex");
            result.add_edge(static_cast<int>(u - base), static_cast<int>(v - base), w);
        }
        return result;
    }
};

template<class Cost = long long> using DirectedGraph = Graph<Cost, true>;
template<class Cost = long long> using UndirectedGraph = Graph<Cost, false>;

} // namespace eez::daily
