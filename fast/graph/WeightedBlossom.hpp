#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WeightedBlossom.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/WeightedBlossom.hpp.html
#include <algorithm>
#include <climits>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::weighted_blossom {

using Wide = __int128_t;
struct Edge { int u,v; long long weight; };
struct OddSet { std::vector<int> vertices; Wide price; };
struct Result {
    std::vector<int> ids;
    Wide weight = 0;
    std::vector<Wide> frontier, vertex_price;
    std::vector<OddSet> odd_sets;
    Wide cardinality_price = 0;
};

namespace detail {

class Search {
    struct Arc {
        int u = -1, v = -1;
        Arc reversed() const { return {v,u}; }
    };
    // Children form an odd cycle. Child 0 owns the base, cycle[i] points
    // from child i to i+1; odd-indexed arcs belong to the matching.
    struct Block {
        int parent = -1, base = -1, state = 0; // +1 outer, -1 inner
        Wide price = 0;
        Arc previous, crossing;
        std::vector<int> children, leaves;
        std::vector<Arc> cycle;
    };

    int n_;
    const std::vector<Edge>& edges_;
    Wide bonus_ = 0;
    std::vector<std::vector<int>> id_, from_;
    std::vector<int> owner_, mate_;
    std::vector<Wide> y_;
    std::vector<Block> node_;
    std::vector<Arc> entry_;

    bool top(int b) const { return node_[b].base >= 0 && node_[b].parent < 0; }
    Wide slack(Arc e) const {
        // Only for distinct top-level blocks. No common odd-set dual.
        return y_[e.u]+y_[e.v]-2*(bonus_+edges_[id_[e.u][e.v]].weight);
    }
    void improve(Arc& best, Arc e) const {
        if (best.u < 0 || slack(e) < slack(best)) best = e;
    }

    // from_[b][v] is the cheapest edge from outer block b to vertex v.
    // Future dual steps shift all those slacks equally. On contraction
    // combine the old outer rows and scan only the newly outer vertices.
    void activate(int b, Arc parent, bool contraction=false) {
        auto& q = node_[b];
        q.state = 1;
        q.previous = parent;
        q.crossing = {};
        auto& row = from_[b];
        row.assign(n_,-1);
        auto relax = [&](int u,int v) {
            if (u < 0 || owner_[v] == b) return;
            int& best = row[v];
            if (best < 0 || slack({u,v}) < slack({best,v})) best = u;
        };
        auto scan = [&](int u) {
            for (int v=0; v<n_; ++v) if (id_[u][v] >= 0) relax(u,v);
        };
        if (!contraction) {
            for (int u : q.leaves) scan(u);
        } else {
            for (int c : q.children) {
                if (node_[c].state == 1) {
                    for (int v=0; v<n_; ++v) relax(from_[c][v],v);
                } else for (int u : node_[c].leaves) scan(u);
            }
        }
        for (int v=0; v<n_; ++v) if (row[v] >= 0) {
            Arc e{row[v],v};
            auto& other = node_[owner_[v]];
            if (other.state == 1) {
                improve(q.crossing,e);
                improve(other.crossing,e.reversed());
            } else improve(entry_[v],e);
        }
    }

    // Rotate the near-perfect internal matching to expose leaf v as base.
    void rebase(int b, int v) {
        auto& q = node_[b];
        if (q.base == v) return;
        int c = v;
        while (node_[c].parent != b) c = node_[c].parent;
        int i = int(std::find(q.children.begin(),q.children.end(),c)-q.children.begin());
        std::rotate(q.children.begin(),q.children.begin()+i,q.children.end());
        std::rotate(q.cycle.begin(),q.cycle.begin()+i,q.cycle.end());
        q.base = v;
        rebase(c,v);
        for (int j=1; j<int(q.children.size()); j+=2) {
            auto [u,w] = q.cycle[j];
            rebase(q.children[j],u);
            rebase(q.children[j+1],w);
            mate_[u] = w;
            mate_[w] = u;
        }
    }
    void match(Arc e) {
        rebase(owner_[e.u],e.u);
        rebase(owner_[e.v],e.v);
        mate_[e.u] = e.v;
        mate_[e.v] = e.u;
    }
    std::vector<int> ancestors(int x) const {
        std::vector<int> p;
        for (;;) {
            p.push_back(x);
            int u = node_[x].previous.u;
            if (u < 0) return p;
            x = owner_[u];
        }
    }
    int fresh() {
        for (int b=n_; b<2*n_; ++b) if (node_[b].base < 0) return b;
        throw std::logic_error("weighted_blossom block capacity");
    }
    // A tight outer-outer edge either joins two trees or closes an odd cycle.
    bool connect(Arc e) {
        auto a = ancestors(owner_[e.u]), b = ancestors(owner_[e.v]);
        if (a.back() != b.back()) {
            match(e);
            for (const auto* path : {&a,&b})
                for (int i=1; i<int(path->size()); i+=2)
                    match(node_[(*path)[i]].previous);
            return true;
        }
        int root = a.back();
        while (!a.empty() && !b.empty() && a.back() == b.back()) {
            root = a.back();
            a.pop_back();
            b.pop_back();
        }
        int x = fresh();
        auto& q = node_[x];
        q.base = node_[root].base;
        q.children.push_back(root);
        for (auto i=a.rbegin(); i!=a.rend(); ++i) {
            q.children.push_back(*i);
            q.cycle.push_back(node_[*i].previous);
        }
        q.cycle.push_back(e);
        for (int c : b) {
            q.children.push_back(c);
            q.cycle.push_back(node_[c].previous.reversed());
        }
        for (int c : q.children) {
            node_[c].parent = x;
            for (int u : node_[c].leaves) {
                owner_[u] = x;
                q.leaves.push_back(u);
            }
        }
        activate(x,node_[root].previous,true);
        return false;
    }

    // Recover the even alternating path inside a zero-price inner blossom.
    // Children off that route are matched in pairs but become unlabelled.
    void expand(int b) {
        auto& q = node_[b];
        const int k = int(q.children.size());
        for (int c : q.children) {
            auto& child = node_[c];
            child.parent = -1;
            child.state = 0;
            child.previous = child.crossing = {};
            for (int u : child.leaves) owner_[u] = c;
        }
        Arc enter = q.previous;
        const int first = owner_[enter.v];
        int i = int(std::find(q.children.begin(),q.children.end(),first)-q.children.begin());
        const int step = i%2 ? 1 : -1;
        for (int h=0;;++h) {
            const int c = q.children[i];
            if (h%2) activate(c,enter);
            else {
                node_[c].state = -1;
                node_[c].previous = enter;
            }
            if (i == 0) break;
            int j = (i+step+k)%k;
            enter = step>0 ? q.cycle[i] : q.cycle[j].reversed();
            i = j;
        }
        q = Block{};
    }

    bool stage() {
        std::fill(entry_.begin(),entry_.end(),Arc{});
        for (auto& q : node_) {
            q.state = 0;
            q.previous = q.crossing = {};
        }
        int free = -1;
        for (int b=0; b<2*n_; ++b) if (top(b) && mate_[node_[b].base] < 0) {
            free = node_[b].base;
            activate(b,{});
        }
        if (free < 0) return false;
        for (;;) {
            // All unmatched vertices have an equal, minimum vertex price.
            enum { stop, grow, join, split } event = stop;
            Wide delta = y_[free];
            Arc e;
            int blossom = -1;
            for (int v=0; v<n_; ++v) if (!node_[owner_[v]].state && entry_[v].u >= 0) {
                Wide d = slack(entry_[v]);
                if (d < delta) { delta = d; event = grow; e = entry_[v]; }
            }
            for (int b=0; b<2*n_; ++b) if (top(b)) {
                const auto& q = node_[b];
                if (q.state == 1 && q.crossing.u >= 0) {
                    Wide d = slack(q.crossing)/2;
                    if (d < delta) { delta = d; event = join; e = q.crossing; }
                } else if (b >= n_ && q.state == -1 && q.price/2 < delta) {
                    delta = q.price/2;
                    event = split;
                    blossom = b;
                }
            }
            for (int v=0; v<n_; ++v) y_[v] -= delta*node_[owner_[v]].state;
            for (int b=n_; b<2*n_; ++b)
                if (top(b)) node_[b].price += 2*delta*node_[b].state;
            if (event == stop) return false;
            if (event == grow) {
                auto& q = node_[owner_[e.v]];
                q.state = -1;
                q.previous = e;
                int v = mate_[q.base];
                activate(owner_[v],{q.base,v});
            } else if (event == join) {
                if (connect(e)) return true;
            } else expand(blossom);
        }
    }

public:
    Search(int n, const std::vector<Edge>& edges, bool capped)
        : n_(n), edges_(edges), id_(n,std::vector<int>(n,-1)), from_(2*n),
          owner_(n), mate_(n,-1), y_(n), node_(2*n), entry_(n) {
        Wide norm = 0;
        for (auto [u,v,w] : edges) {
            if (u < 0 || v < 0 || u >= n || v >= n)
                throw std::out_of_range("weighted_blossom endpoint");
            norm = std::max(norm,w < 0 ? -Wide(w) : Wide(w));
        }
        if (capped) bonus_ = (n+1)*norm + 1;
        Wide initial = 0;
        for (int i=0; i<int(edges.size()); ++i) {
            auto [u,v,w] = edges[i];
            if (u == v || w+bonus_ <= 0) continue;
            int old = id_[u][v];
            if (old < 0 || edges[old].weight < w) id_[u][v] = id_[v][u] = i;
            initial = std::max(initial,w+bonus_);
        }
        for (int i=0; i<n; ++i) {
            y_[i] = initial;
            owner_[i] = node_[i].base = i;
            node_[i].leaves.push_back(i);
        }
    }

    Result run(int cap) {
        Result ans;
        ans.frontier.push_back(0);
        while ((cap < 0 || int(ans.frontier.size())-1 < cap) && stage()) {
            Wide w = 0;
            for (int u=0; u<n_; ++u) if (mate_[u] > u)
                w += edges_[id_[u][mate_[u]]].weight;
            ans.frontier.push_back(w);
        }
        for (int u=0; u<n_; ++u) if (mate_[u] > u)
            ans.ids.push_back(id_[u][mate_[u]]);
        ans.weight = ans.frontier.back();
        // Remove the temporary cardinality bonus. In fixed-size mode an
        // equal shift of both endpoints can be absorbed by a free dual.
        Wide shift = n_ && cap >= 0 && int(ans.ids.size()) == cap
            ? *std::min_element(y_.begin(),y_.end()) : 0;
        ans.cardinality_price = 2*(shift-bonus_);
        for (Wide x : y_) ans.vertex_price.push_back(x-shift);
        for (int b=n_; b<2*n_; ++b) if (node_[b].price > 0) {
            auto& q = node_[b];
            std::sort(q.leaves.begin(),q.leaves.end());
            ans.odd_sets.push_back({std::move(q.leaves),q.price});
        }
        return ans;
    }
};

} // namespace detail

// cap = -1: maximum weight, allowing the empty matching.
// cap >= 0: attain as many pairs as possible up to cap, then maximize weight.
inline Result solve(int n, const std::vector<Edge>& edges, int cap=-1) {
    if (n < 0 || cap < -1) throw std::invalid_argument("weighted_blossom size");
    if (n > 4096 || edges.size() > INT_MAX) throw std::length_error("weighted_blossom size");
    return detail::Search(n,edges,cap >= 0).run(cap);
}

} // namespace eez::fast::weighted_blossom
