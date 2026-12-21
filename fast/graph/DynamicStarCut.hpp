#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicStarCut.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/DynamicStarCut.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Undirected nonnegative graph with one extra hub. Only spokes may change.
// Static candidates via Nagamochi's minimum degree ordering (TR 2007-006, Thm 7).
class DynamicStarCut {
public:
    struct Edge { int u, v; long long weight; };
    using Wide = __int128_t;

private:
    struct Node {
        int parent = -1, heavy = -1, light = -1;
        int leaves = 1, head = -1, in = -1;
    };
    struct Best { Wide cost; int id; };
    std::vector<long long> spoke_;
    std::vector<Node> nodes_;
    std::vector<int> order_;
    std::vector<Best> best_;
    std::vector<Wide> lazy_;

    // Indexed heap on residual weighted degree. Only decrease-key and pop.
    struct Peeling {
        std::vector<Wide> d;
        std::vector<int> q, pos, head, next;
        Peeling(int n,int m): d(2*n), pos(2*n), head(2*n), next(2*m) {}
        void place(int i,int v) { q[i] = v; pos[v] = i; }
        void down(int i,int v) {
            for (int j = i*2+1; j < int(q.size()); j = i*2+1) {
                if (j+1 < int(q.size()) && d[q[j+1]] < d[q[j]]) ++j;
                if (d[v] <= d[q[j]]) break;
                place(i,q[j]);
                i = j;
            }
            place(i,v);
        }
        void decrease(int v,long long w) {
            d[v] -= w;
            int i = pos[v];
            while (i && d[v] < d[q[(i-1)/2]]) {
                place(i,q[(i-1)/2]);
                i = (i-1)/2;
            }
            place(i,v);
        }
        std::pair<int,int> flat_pair(const std::vector<int>& live,
                                     const std::vector<Edge>& edges,
                                     const std::vector<Wide>& cut) {
            q = live;
            for (int i = 0; i < int(q.size()); ++i) {
                int v = q[i];
                d[v] = cut[v];
                pos[v] = i;
                head[v] = -1;
            }
            for (int i = 0; i < int(edges.size()); ++i) {
                auto [u,v,w] = edges[i];
                next[2*i] = std::exchange(head[u],2*i);
                next[2*i+1] = std::exchange(head[v],2*i+1);
            }
            for (int i = int(q.size())/2; i-- > 0;) down(i,q[i]);
            while (q.size() > 2) {
                int x = q[0], last = q.back();
                q.pop_back();
                pos[x] = -1;
                down(0,last);
                for (int i = head[x]; i >= 0; i = next[i]) {
                    auto [u,v,w] = edges[i/2];
                    int y = i%2 ? u : v;
                    if (pos[y] >= 0) decrease(y,w);
                }
            }
            return {q[0],q[1]};
        }
    };

    // Every smallest optimal shore lies in one positive-edge component.
    // A flat pair cannot split a nonsingleton extreme shore in the quotient.
    std::vector<Wide> candidates(const std::vector<Edge>& edges) {
        const int n = int(spoke_.size());
        std::vector<int> p(n,-1);
        auto root = [&](int v) {
            while (p[v] >= 0) {
                if (p[p[v]] >= 0) p[v] = p[p[v]];
                v = p[v];
            }
            return v;
        };
        std::vector<Wide> cut(2*n), value(spoke_.begin(),spoke_.end());
        for (auto [u,v,w] : edges) {
            check(u); check(v);
            if (w < 0) throw std::invalid_argument("negative edge");
            if (!w || u == v) continue;
            cut[u] += w;
            cut[v] += w;
            u = root(u); v = root(v);
            if (u == v) continue;
            if (p[u] > p[v]) std::swap(u,v);
            p[u] += p[v];
            p[v] = u;
        }
        std::vector<std::vector<int>> groups(n);
        std::vector<std::vector<Edge>> buckets(n);
        for (int i = 0; i < n; ++i) groups[root(i)].push_back(i);
        for (auto e : edges) if (e.weight && e.u != e.v)
            buckets[root(e.u)].push_back(e);

        nodes_.resize(n);
        Peeling peel(n,int(edges.size()));
        for (int i = 0; i < n; ++i) {
            auto& live = groups[i];
            auto& es = buckets[i];
            while (live.size() > 1) {
                auto [a,b] = peel.flat_pair(live,es,cut);
                if (nodes_[a].leaves < nodes_[b].leaves) std::swap(a,b);
                int t = int(nodes_.size());
                nodes_[a].parent = nodes_[b].parent = t;
                nodes_.push_back({-1,a,b,nodes_[a].leaves+nodes_[b].leaves});
                value.push_back(value[a]+value[b]);
                // In the last two-vertex graph d[a] is the weight between a,b.
                cut[t] = cut[a]+cut[b]-2*peel.d[a];
                std::size_t h = 0;
                for (int x : live) if (x != a && x != b) live[h++] = x;
                live.resize(h);
                live.push_back(t);
                h = 0;
                for (auto e : es) {
                    if (e.u == a || e.u == b) e.u = t;
                    if (e.v == a || e.v == b) e.v = t;
                    if (e.u != e.v) es[h++] = e;
                }
                es.resize(h);
            }
        }
        for (std::size_t i = 0; i < nodes_.size(); ++i) value[i] += cut[i];
        return value;
    }

    void check(int v) const {
        if (v < 0 || v >= int(spoke_.size())) throw std::out_of_range("vertex");
    }
    void pull(int p) {
        Best x = best_[2*p], y = best_[2*p+1];
        if (x.cost > y.cost ||
            (x.cost == y.cost && nodes_[x.id].leaves > nodes_[y.id].leaves)) x = y;
        x.cost += lazy_[p];
        best_[p] = x;
    }
    void build(int p,int l,int r,const std::vector<Wide>& value) {
        if (l+1 == r) {
            int id = order_[l];
            best_[p] = {value[id],id};
            return;
        }
        int m = (l+r)/2;
        build(2*p,l,m,value);
        build(2*p+1,m,r,value);
        pull(p);
    }
    // An unpushed uniform shift does not change a segment's winner.
    void add(int p,int l,int r,int a,int b,Wide delta) {
        if (a <= l && r <= b) {
            best_[p].cost += delta;
            lazy_[p] += delta;
            return;
        }
        int m = (l+r)/2;
        if (a < m) add(2*p,l,m,a,b,delta);
        if (b > m) add(2*p+1,m,r,a,b,delta);
        pull(p);
    }

public:
    DynamicStarCut(const std::vector<long long>& spokes,const std::vector<Edge>& edges) {
        if (spokes.empty()) throw std::invalid_argument("empty graph");
        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());
        if (spokes.size() > lim/8 || edges.size() > lim/2)
            throw std::length_error("graph too large");
        for (long long x : spokes) if (x < 0) throw std::invalid_argument("negative spoke");
        spoke_ = spokes;
        auto value = candidates(edges);
        int count = int(nodes_.size());
        std::vector<int> pending;
        for (int i = 0; i < count; ++i) if (nodes_[i].parent < 0) pending.push_back(i);
        while (!pending.empty()) {
            int head = pending.back();
            pending.pop_back();
            for (int v = head; v >= 0; v = nodes_[v].heavy) {
                nodes_[v].in = int(order_.size());
                nodes_[v].head = head;
                order_.push_back(v);
                if (nodes_[v].light >= 0) pending.push_back(nodes_[v].light);
            }
        }
        best_.resize(4*count);
        lazy_.resize(4*count);
        build(1,0,count,value);
    }

    void set(int v,long long weight) {
        check(v);
        if (weight < 0) throw std::invalid_argument("negative spoke");
        Wide delta = weight-spoke_[v];
        if (!delta) return;
        spoke_[v] = weight;
        while (v >= 0) {
            int head = nodes_[v].head;
            add(1,0,int(nodes_.size()),nodes_[head].in,nodes_[v].in+1,delta);
            v = nodes_[head].parent;
        }
    }
    Wide minimum() const { return best_[1].cost; }
    int shore_size() const { return nodes_[best_[1].id].leaves; }
    // One minimum-cardinality optimum, opposite the hub. Order unspecified.
    std::vector<int> shore() const {
        std::vector<int> ans;
        ans.reserve(shore_size());
        int l = nodes_[best_[1].id].in;
        for (int i = l; i < l+2*shore_size()-1; ++i)
            if (order_[i] < int(spoke_.size())) ans.push_back(order_[i]);
        return ans;
    }
};
} // namespace eez::fast
