#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RangeEdgeGraph.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/RangeEdgeGraph.hpp.html

#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Directed Cartesian interval edges. Original vertices retain IDs [0,n).
// Preserves paths' weights between original vertices, not arc capacities.
class RangeEdgeGraph {
public:
    using Graph = std::vector<std::vector<std::pair<int,long long>>>;

private:
    int n;
    Graph edges;

    int up(int i) const { return i >= n ? i-n : n+i-1; }
    int down(int i) const { return i >= n ? i-n : 2*n+i-2; }

    template<class F>
    void cover(int l, int r, F use) const {
        for (l+=n, r+=n; l<r; l/=2, r/=2) {
            if (l%2) use(l++);
            if (r%2) use(--r);
        }
    }

public:
    explicit RangeEdgeGraph(int vertices) : n(vertices) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        if (n > std::numeric_limits<int>::max()/3)
            throw std::length_error("too many vertices");
        if (n == 0) return;
        edges.resize(3*n-2);
        for (int i=1; i<n; ++i) {
            for (int c : {2*i, 2*i+1}) {
                edges[up(c)].emplace_back(up(i),0);
                edges[down(i)].emplace_back(down(c),0);
            }
        }
    }

    // Add u -> v of weight w for every u in [l0,r0) and v in [l1,r1).
    // Signed weights are supported by the representation, not by Dijkstra.
    void add(int l0, int r0, int l1, int r1, long long w) {
        if (l0 < 0 || r0 < l0 || r0 > n || l1 < 0 || r1 < l1 || r1 > n)
            throw std::out_of_range("invalid range");
        if (l0 == r0 || l1 == r1) return;
        if (edges.size() >= std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many auxiliary vertices");
        const int hub = int(edges.size());
        edges.emplace_back();
        cover(l0,r0,[&](int i) { edges[up(i)].emplace_back(hub,0); });
        cover(l1,r1,[&](int i) { edges[hub].emplace_back(down(i),w); });
    }

    int original_vertices() const { return n; }
    const Graph& graph() const { return edges; }
};

} // namespace eez::daily
