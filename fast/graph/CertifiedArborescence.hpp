#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CertifiedArborescence.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/CertifiedArborescence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::arborescence {
using Wide = __int128_t;
struct Edge { int from,to; long long cost; };
struct Result {
    bool feasible;
    Wide cost;
    std::vector<int> incoming, parent;
    std::vector<Wide> price;
    std::vector<int> blocked;
};

namespace detail {
struct Heap {
    struct Node { Wide key = 0, shift = 0; int l = 0, r = 0, rank = 0; };
    std::vector<Node> a;
    explicit Heap(std::size_t m): a(m+1) {}
    void add(int v,Wide change) {
        if (v) { a[v].key += change; a[v].shift += change; }
    }
    void push(int v) {
        add(a[v].l,a[v].shift);
        add(a[v].r,a[v].shift);
        a[v].shift = 0;
    }
    int meld(int x,int y) {
        if (!x || !y) return x ? x : y;
        if (a[x].key > a[y].key || (a[x].key == a[y].key && x > y))
            std::swap(x,y);
        push(x);
        auto& t = a[x];
        t.r = meld(t.r,y);
        if (a[t.l].rank < a[t.r].rank) std::swap(t.l,t.r);
        t.rank = a[t.r].rank+1;
        return x;
    }
    int pop(int x) {
        push(x);
        return meld(a[x].l,a[x].r);
    }
};

// Original vertices use union-by-size. A representative records the
// current node of the laminar contraction forest, not its DSU index.
struct Components {
    std::vector<int> p, owner, rep;
    explicit Components(int n): p(n,-1), owner(n), rep(2*n) {
        for (int v = 0; v < n; ++v) owner[v] = rep[v] = v;
    }
    int current(int x) {
        while (p[x] >= 0) {
            if (p[p[x]] >= 0) p[x] = p[p[x]];
            x = p[x];
        }
        return owner[x];
    }
    void unite(int node,int child,bool first) {
        int b = rep[child];
        if (!first) {
            int a = rep[node];
            if (p[b] > p[a]) std::swap(a,b);
            p[b] += p[a];
            p[a] = b;
        }
        rep[node] = b;
        owner[b] = node;
    }
};
} // namespace detail

// Out-arborescence rooted at root. Loops and edges to root are ignored,
// including in the dual certificate. Internal IDs represent contracted cycles.
inline Result solve(int n,int root,const std::vector<Edge>& edges) {
    if (n <= 0) throw std::invalid_argument("empty graph");
    if (root < 0 || root >= n) throw std::out_of_range("root");
    if (n > std::numeric_limits<int>::max()/2 ||
        edges.size() >= std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("graph too large");

    detail::Heap pq(edges.size());
    detail::Components dsu(n);
    std::vector<int> heap(2*n), parent(2*n,-1), pick(2*n,-1);
    std::vector<int> head(2*n,-1), next(2*n,-1), size(2*n), seen(2*n);
    std::vector<Wide> price(2*n);
    for (int v = 0; v < n; ++v) size[v] = 1;
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u,v,w] = edges[i];
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("edge endpoint");
        if (u == v || v == root) continue;
        pq.a[i+1].key = w;
        pq.a[i+1].rank = 1;
        heap[v] = pq.meld(heap[v],i+1);
    }

    seen[root] = -1;
    int count = n;
    std::vector<int> path;
    for (int start = 0; start < n; ++start) {
        int v = dsu.current(start);
        path.clear();
        while (!seen[v]) {
            path.push_back(v);
            seen[v] = start+1;
            // Each discarded arc is permanently internal to a contraction.
            int h = heap[v];
            while (h && dsu.current(edges[h-1].from) == v) h = pq.pop(h);
            if (!h) {
                std::vector<int> blocked;
                for (int x = 0; x < n; ++x)
                    if (dsu.current(x) == v) blocked.push_back(x);
                return {false,0,{},{},{},std::move(blocked)};
            }
            pick[v] = h-1;
            price[v] = pq.a[h].key;
            heap[v] = pq.pop(h);
            pq.add(heap[v],-price[v]);
            int u = dsu.current(edges[h-1].from);
            if (seen[u] != start+1) {
                v = u;
                continue;
            }
            // The selected incoming arcs close a cycle on the path suffix.
            int c = count++;
            while (true) {
                int x = path.back();
                path.pop_back();
                dsu.unite(c,x,head[c] < 0);
                parent[x] = c;
                next[x] = head[c];
                head[c] = x;
                size[c] += size[x];
                heap[c] = pq.meld(heap[c],heap[x]);
                if (x == u) break;
            }
            v = c;
        }
    }

    // Number each tree's leaves consecutively. The incoming arc of a cycle
    // replaces precisely the selected arc at the child containing its target.
    std::vector<int> lo(count);
    for (int x = count-1; x >= n; --x) {
        int pos = lo[x];
        for (int y = head[x]; y >= 0; y = next[y]) {
            lo[y] = pos;
            pos += size[y];
        }
    }
    for (int x = count-1; x >= n; --x) {
        int target = lo[edges[pick[x]].to];
        for (int y = head[x]; y >= 0; y = next[y])
            if (lo[y] <= target && target < lo[y]+size[y]) {
                pick[y] = pick[x];
                break;
            }
    }
    pick.resize(n);
    parent.resize(count);
    price.resize(count);
    Wide cost = 0;
    for (int id : pick) if (id >= 0) cost += edges[id].cost;
    return {true,cost,std::move(pick),std::move(parent),std::move(price),{}};
}
} // namespace eez::fast::arborescence
