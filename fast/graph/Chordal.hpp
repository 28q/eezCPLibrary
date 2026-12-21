#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/Chordal.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class Chordal {
    using V = std::vector<int>;
    using Graph = std::vector<V>;
    V order_, hole_, color_, clique_, parent_;
    Graph bags_;

    // Only used on failure. Components of the as yet unchosen subgraph
    // at selection time v are subtrees of a reverse union forest.
    static V obstruction(const Graph& g, const V& seq, const V& pos) {
        int n = int(seq.size());
        V dsu(n,-1), rep(n), size(n);
        auto find = [&](int v) {
            while (dsu[v]>=0) {
                if (dsu[dsu[v]]>=0) dsu[v] = dsu[dsu[v]];
                v = dsu[v];
            }
            return v;
        };
        Graph child(n);
        for (int i=n-1; i>=0; --i) {
            int v = seq[i], a = v;
            for (int w : g[v]) if (pos[w] > i) {
                int b = find(w);
                if (a == b) continue;
                child[v].push_back(rep[b]);
                if (dsu[a] > dsu[b]) std::swap(a,b);
                dsu[a] += dsu[b]; dsu[b] = a;
            }
            rep[a] = v;
            size[v] = -dsu[a];
        }

        // Distinct earlier neighbors of a subtree, minus internal vertices
        // having a later neighbor, gives its external boundary cardinality.
        V stack, post;
        for (int v=0; v<n; ++v) if (dsu[v]<0) stack.push_back(rep[v]);
        while (!stack.empty()) {
            int v = stack.back(); stack.pop_back();
            post.push_back(v);
            for (int w : child[v]) stack.push_back(w);
        }
        std::reverse(post.begin(),post.end());
        V bit(n+1), last(n), inside(n+1);
        auto add = [&](int i,int d){ for (; i<=n; i+=i&-i) bit[i]+=d; };
        auto sum = [&](int i){ int s=0; for (; i; i-=i&-i) s+=bit[i]; return s; };
        int first = n;
        for (int i=1; i<=n; ++i) {
            int v = post[i-1], earlier = 0;
            for (int w : g[v]) if (pos[w]<pos[v]) {
                ++earlier;
                if (last[w]) add(last[w],-1);
                add(i,1);
                last[w] = i;
            }
            inside[i] = inside[i-1]+(earlier < int(g[v].size()));
            int j = i-size[v];
            int boundary = sum(i)-sum(j)-(inside[i]-inside[j]);
            if (boundary > earlier) first = std::min(first,pos[v]);
        }
        if (first == n) throw std::logic_error("Chordal boundary");
        int p = seq[first], w = -1, u = -1;
        V pred(n,-1), adj(n), queue{p};
        for (int v : g[p]) adj[v] = 1;
        pred[p] = p;
        for (int i=0; i<int(queue.size()) && u<0; ++i) {
            int v = queue[i];
            for (int x : g[v]) {
                if (pos[x]<first) {
                    if (!adj[x]) { w = v; u = x; break; }
                } else if (pred[x]<0) {
                    pred[x] = v;
                    queue.push_back(x);
                }
            }
        }
        if (u<0) throw std::logic_error("Chordal path");

        // Here u is not adjacent to p but belongs to the clique boundary.
        // MCS guarantees some earlier neighbor x of p is not adjacent to w.
        std::fill(adj.begin(),adj.end(),0);
        for (int v : g[w]) adj[v] = 1;
        int x = -1;
        for (int v : g[p]) if (pos[v]<first && !adj[v]) { x = v; break; }
        if (x<0) throw std::logic_error("Chordal witness");
        std::fill(adj.begin(),adj.end(),0);
        for (int v : g[x]) adj[v] = 1;
        V cycle{u};
        for (int v=w;; v=pred[v]) {
            cycle.push_back(v);
            if (adj[v]) break;
        }
        cycle.push_back(x);
        return cycle;
    }

public:
    struct Solution {
        __int128_t weight = 0;
        V ids;
        std::vector<long long> cover; // multiplicity of each elimination clique
    };

    Chordal(int n,const std::vector<std::pair<int,int>>& edges) {
        if (n<0) throw std::invalid_argument("Chordal size");
        if (n>INT_MAX/4) throw std::length_error("Chordal size");
        Graph g(n);
        for (auto [u,v] : edges) {
            if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range("Chordal endpoint");
            if (u!=v) { g[u].push_back(v); g[v].push_back(u); }
        }
        V mark(n,-1);
        for (int v=0; v<n; ++v) {
            int k = 0;
            for (int w : g[v]) if (mark[w]!=v) {
                mark[w] = v;
                g[v][k++] = w;
            }
            g[v].resize(k);
        }
        // Maximum cardinality search with stale entries in lower buckets.
        Graph bucket(n), children(n), bag(n);
        V seq, degree(n), pos(n,-1), parent(n,-1);
        int best = 0;
        for (int i=0; i<n; ++i) bucket[0].push_back(i);
        for (int i=0; i<n; ++i) {
            while (bucket[best].empty() || pos[bucket[best].back()]>=0) {
                if (bucket[best].empty()) --best;
                else bucket[best].pop_back();
            }
            int v = bucket[best].back();
            bucket[best].pop_back();
            seq.push_back(v);
            pos[v] = i;
            bag[v].push_back(v);
            for (int w : g[v]) {
                if (pos[w]<0) {
                    bucket[++degree[w]].push_back(w);
                    best = std::max(best,degree[w]);
                } else {
                    bag[v].push_back(w);
                    if (parent[v]<0 || pos[w]>pos[parent[v]]) parent[v] = w;
                }
            }
            if (parent[v]>=0) children[parent[v]].push_back(v);
        }
        // The earlier neighbors of v must lie in the clique of the
        // latest such neighbor. Group by that parent for a linear check.
        std::fill(mark.begin(),mark.end(),-1);
        for (int p : seq) {
            for (int x : bag[p]) mark[x] = p;
            for (int v : children[p]) for (int x : bag[v]) if (x!=v && mark[x]!=p) {
                hole_ = obstruction(g,seq,pos);
                return;
            }
        }
        color_.assign(n,-1);
        std::fill(mark.begin(),mark.end(),-1);
        int largest = -1;
        for (int v : seq) {
            if (largest<0 || bag[v].size()>bag[largest].size()) largest = v;
            for (int w : bag[v]) if (w!=v) mark[color_[w]] = v;
            int c = 0;
            while (mark[c]==v) ++c;
            color_[v] = c;
        }
        if (largest>=0) clique_ = bag[largest];
        order_.assign(seq.rbegin(),seq.rend());
        parent_ = std::move(parent);
        bags_ = std::move(bag);
    }
    bool chordal() const { return hole_.empty(); }
    const V& order() const { return order_; }
    const V& hole() const { return hole_; }
    const V& color() const { return color_; }
    const V& clique() const { return clique_; }
    const Graph& bags() const { return bags_; }
    const V& parent() const { return parent_; }

    // Raise a clique price only when its first eliminated vertex is still
    // undercovered. In reverse, hit every positive-price clique exactly once.
    Solution independent(const std::vector<long long>& weights) const {
        if (!chordal()) throw std::logic_error("Chordal hole");
        if (weights.size()!=order_.size()) throw std::invalid_argument("Chordal weights");
        Solution ans;
        ans.cover.assign(weights.size(),0);
        std::vector<__int128_t> need(weights.begin(),weights.end());
        for (int v : order_) if (need[v]>0) {
            auto d = static_cast<long long>(need[v]);
            ans.cover[v] = d;
            for (int w : bags_[v]) need[w]-=d;
        }
        std::vector<unsigned char> used(weights.size());
        for (auto it=order_.rbegin(); it!=order_.rend(); ++it) {
            int v = *it;
            if (!ans.cover[v]) continue;
            bool hit = false;
            for (int w : bags_[v]) if (used[w]) { hit = true; break; }
            if (!hit) {
                ans.ids.push_back(v);
                used[v] = 1;
                ans.weight += weights[v];
            }
        }
        return ans;
    }
};

} // namespace eez::fast
