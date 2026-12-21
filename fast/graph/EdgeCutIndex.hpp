#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeCutIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/EdgeCutIndex.hpp.html
#include <climits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Static undirected multigraph. A nonempty signature consists of the fundamental
// cycles through an edge. The algorithm compares these sets exactly, without hashing.
class EdgeCutIndex {
    struct DSU {
        std::vector<int> p;
        explicit DSU(int n) : p(n,-1) {}
        int find(int v) { return p[v] < 0 ? v : p[v] = find(p[v]); }
        int unite(int x, int y) {
            x = find(x);
            y = find(y);
            if (x == y) return x;
            if (p[x] > p[y]) std::swap(x,y);
            p[x] += p[y];
            p[y] = x;
            return x;
        }
    };
    std::vector<int> tin_, out_, root_, label_, child_, key_;
    std::vector<std::vector<int>> classes_;
    int parts_ = 0, groups_ = 0;

    void vertex(int v) const {
        if (v < 0 || v >= int(tin_.size())) throw std::out_of_range("EdgeCutIndex vertex");
    }
    void edge(int e) const {
        if (e < 0 || e >= int(key_.size())) throw std::out_of_range("EdgeCutIndex edge");
    }
    bool inside(int v, int u) const { return tin_[v] <= tin_[u] && tin_[u] < out_[v]; }
    bool crosses(int u, int v, int e) const {
        int x = child_[e];
        return x >= 0 && (inside(x,u) != inside(x,v));
    }

public:
    EdgeCutIndex(int n, const std::vector<std::pair<int,int>>& edges) {
        if (n < 0) throw std::invalid_argument("EdgeCutIndex size");
        if (edges.size() >= INT_MAX) throw std::length_error("EdgeCutIndex edges");
        int m = int(edges.size());
        tin_.assign(n,-1);
        out_.resize(n);
        root_.resize(n);
        child_.assign(m,-1);
        key_.resize(m);
        std::iota(key_.begin(),key_.end(),0);
        std::vector<int> par(n), up(n,-1), order, card(n), singleton(n), top(n,-1);
        order.reserve(n);
        {
            std::vector<std::vector<int>> adj(n), down(n);
            for (int e=0; e<m; ++e) {
                auto [u,v] = edges[e];
                vertex(u);
                vertex(v);
                if (u != v) {
                    adj[u].push_back(e);
                    adj[v].push_back(e);
                }
            }
            // DFS differences: each back edge covers its path up to but not
            // including its upper endpoint. XOR is used ONLY on singleton sets.
            std::vector<int> stack, cursor(n);
            for (int r=0; r<n; ++r) if (tin_[r] < 0) {
                ++parts_;
                par[r] = root_[r] = r;
                tin_[r] = int(order.size());
                order.push_back(r);
                stack.push_back(r);
                while (!stack.empty()) {
                    int v = stack.back();
                    if (cursor[v] == int(adj[v].size())) {
                        out_[v] = int(order.size());
                        if (v != r) {
                            card[par[v]] += card[v];
                            singleton[par[v]] ^= singleton[v];
                        }
                        stack.pop_back();
                        continue;
                    }
                    int e = adj[v][cursor[v]++];
                    if (e == up[v]) continue;
                    int w = edges[e].first ^ edges[e].second ^ v;
                    if (tin_[w] < 0) {
                        par[w] = v;
                        up[w] = e;
                        child_[e] = w;
                        root_[w] = r;
                        tin_[w] = int(order.size());
                        order.push_back(w);
                        stack.push_back(w);
                    } else if (tin_[w] < tin_[v]) {
                        down[w].push_back(v);
                        ++card[v];
                        --card[w];
                        singleton[v] ^= e;
                        singleton[w] ^= e;
                    }
                }
            }
            // Paint from deepest upper endpoints first. Each child edge is
            // painted once; the DSU skips runs already painted on the way up.
            DSU skip(n);
            std::vector<int> next(n);
            std::iota(next.begin(),next.end(),0);
            for (int i=n-1; i>=0; --i) {
                int u = order[i];
                for (int x : down[u]) {
                    int v = next[skip.find(x)];
                    while (tin_[v] > i) {
                        top[v] = i;
                        int w = next[skip.find(par[v])];
                        next[skip.unite(v,w)] = w;
                        v = w;
                    }
                }
            }
        }

        std::vector<int> head(m+1,-1), prev(n,-1), bottom(m,-1);
        for (int v : order) if (up[v] >= 0) {
            int e = up[v], c = card[v];
            if (!c) key_[e] = -1;
            else if (c == 1) key_[e] = singleton[v];
            else {
                // For the nearest ancestor w with equal cardinality, containment
                // S(v) subset S(w) is equivalent to top[v] < tin[w].
                int& w = head[c];
                while (w >= 0 && !inside(w,v)) w = prev[w];
                if (w >= 0 && top[v] < tin_[w]) key_[e] = key_[up[w]];
                bottom[key_[e]] = v;
                prev[v] = w;
                w = v;
            }
        }
        // Repeated tree edges of one class are nested. Identify only the outer
        // endpoints, NOT the interior vertices of the chain between them.
        DSU uf(n);
        for (int e=0; e<m; ++e) if (bottom[e] >= 0)
            uf.unite(par[child_[e]],bottom[e]);
        label_.resize(n);
        std::vector<int> id(n,-1);
        for (int v=0; v<n; ++v) {
            int& x = id[uf.find(v)];
            if (x < 0) x = groups_++;
            label_[v] = x;
        }

        std::vector<int> count(m), pos(m,-1);
        for (int k : key_) if (k >= 0) ++count[k];
        for (int e=0; e<m; ++e) {
            int k = key_[e];
            if (k < 0 || count[k] < 2) continue;
            if (pos[k] < 0) {
                pos[k] = int(classes_.size());
                classes_.emplace_back();
            }
            classes_[pos[k]].push_back(e);
        }
    }

    int component_count() const { return groups_; }
    int component(int v) const { vertex(v); return label_[v]; }
    const std::vector<std::vector<int>>& cut_classes() const { return classes_; }

    bool bridge(int e) const { edge(e); return key_[e] < 0; }
    bool cut_pair(int e, int f) const {
        edge(e);
        edge(f);
        return e != f && key_[e] >= 0 && key_[e] == key_[f];
    }
    bool connected(int u, int v) const {
        vertex(u);
        vertex(v);
        return root_[u] == root_[v];
    }
    // Same ID twice deletes only that edge.
    int parts_after(int e, int f) const {
        edge(e);
        edge(f);
        return parts_+int(bridge(e))+int(e != f && bridge(f))+int(cut_pair(e,f));
    }
    bool connected_after(int u, int v, int e, int f) const {
        edge(e);
        edge(f);
        if (!connected(u,v)) return false;
        bool x = crosses(u,v,e), y = crosses(u,v,f);
        return !(x && bridge(e)) && !(y && bridge(f)) && !(x != y && cut_pair(e,f));
    }
};

} // namespace eez::fast
