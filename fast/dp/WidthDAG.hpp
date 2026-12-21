#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/WidthDAG.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {
// A fixed simple DAG in topological numbering, with an independent
// elimination order of small filled width. Multiplication follows the path.
template<class Semiring>
class WidthDAG {
public:
    using value_type = typename Semiring::value_type;
    struct Edge { int from, to; value_type weight; };

private:
    using T = value_type;
    static_assert(!std::is_same_v<T,bool>, "use an integer or wrapper for Boolean values");
    using V = std::vector<int>;
    using Row = std::vector<T>;
    using Triple = std::array<int,3>;
    struct Node {
        int parent = -1, depth = 0, head = -1;
        Triple child{-1,-1,-1};
        V bag, up; // bag[0..up.size()) = exported vertices, mapped to parent
        Row matrix;
        int size() const { return int(bag.size()); }
        int find(int u) const { return int(std::find(bag.begin(),bag.end(),u)-bag.begin()); }
        std::size_t at(int i,int j) const { return std::size_t(i)*size()+j; }
    };
    struct Local { int owner, next, i, j; };
    int n_, width_ = 0;
    Semiring op_;
    T zero_, one_;
    std::vector<Node> tree_;
    V home_;
    std::vector<unsigned char> active_;
    std::vector<Local> edges_;
    Row weight_;

    void check(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex index");
    }

    void accum(T& z,const T& x,const T& y) const {
        if (!(x == zero_) && !(y == zero_)) z = op_.add(z,op_.mul(x,y));
    }

    // R[i,j] counts nonempty paths inside this component. Only vertices
    // forgotten here or below may be internal; endpoints are not filtered.
    void pull(int a) {
        auto& t = tree_[a];
        const int d = t.size();
        auto& r = t.matrix;
        std::fill(r.begin(),r.end(),zero_);
        for (int e = t.head; e >= 0; e = edges_[e].next)
            r[t.at(edges_[e].i,edges_[e].j)] = weight_[e];
        for (int c : t.child) if (c >= 0) {
            const auto& s = tree_[c];
            int b = int(s.up.size());
            for (int i = 0; i < b; ++i) for (int j = 0; j < b; ++j) {
                const T& x = s.matrix[s.at(i,j)];
                if (x == zero_) continue;
                T& z = r[t.at(s.up[i],s.up[j])];
                z = op_.add(z,x);
            }
        }
        for (int k = int(t.up.size()); k < d; ++k) if (active_[t.bag[k]])
            for (int i = 0; i < d; ++i) if (!(r[t.at(i,k)] == zero_))
                for (int j = 0; j < d; ++j)
                    accum(r[t.at(i,j)],r[t.at(i,k)],r[t.at(k,j)]);
    }

    // Elimination bags form a tree. Duplicate bags to limit degree to
    // three, then split components with at most two outside contacts.
    void build(const std::vector<Edge>& edges,const V& order,int max_width) {
        V rank(n_,-1);
        for (int i = 0; i < n_; ++i) {
            int u = order[i];
            if (u < 0 || u >= n_ || rank[u] != -1)
                throw std::invalid_argument("invalid elimination order");
            rank[u] = i;
        }
        std::vector<V> bags(n_);
        bags.reserve(2*n_);
        auto link = [&](int a,int b,bool original) {
            if (rank[a] > rank[b]) std::swap(a,b);
            auto& f = bags[a];
            if (std::find(f.begin(),f.end(),b) == f.end()) {
                if (int(f.size()) >= max_width) throw std::length_error("width limit exceeded");
                f.push_back(b);
            } else if (original) throw std::invalid_argument("duplicate edge");
            return a;
        };
        V head(n_,-1);
        for (const auto& e : edges) {
            check(e.from);
            check(e.to);
            if (e.from >= e.to) throw std::invalid_argument("edge must be forward");
            int a = link(e.from,e.to,true);
            edges_.push_back({a,head[a],-1,-1});
            weight_.push_back(e.weight);
            head[a] = int(edges_.size())-1;
        }
        std::vector<Triple> adj(n_,Triple{-1,-1,-1});
        adj.reserve(2*n_);
        V tail(n_);
        for (int i = 0; i < n_; ++i) tail[i] = i;
        // Slots 0,1 hold children. Slot 2 points to the parent.
        for (int u : order) {
            auto& f = bags[u];
            const int d = int(f.size());
            width_ = std::max(width_,d);
            int p = order.back();
            for (int i = 0; i < d; ++i) {
                if (rank[f[i]] < rank[p]) p = f[i];
                for (int j = 0; j < i; ++j) link(f[i],f[j],false);
            }
            f.push_back(u);
            if (u == p) continue;
            int a = tail[p];
            if (adj[a][1] != -1) {
                int b = int(adj.size()), old = adj[a][1];
                adj[a][1] = b;
                adj[old][2] = b;
                adj.push_back({old,-1,a});
                bags.emplace_back(); // copy the final bag after all fill is known
                head.push_back(-1);
                tail[p] = a = b;
            }
            adj[a][adj[a][0] != -1] = u;
            adj[u][2] = a;
        }
        for (int i = n_; i < int(adj.size()); ++i) bags[i] = bags[adj[i][2]];

        int count = int(adj.size());
        tree_.resize(count);
        V parent(count), size(count), depth(count), work;
        std::vector<unsigned char> removed(count);
        auto lca = [&](int a,int b) {
            while (depth[a] > depth[b]) a = parent[a];
            while (depth[b] > depth[a]) b = parent[b];
            while (a != b) a = parent[a], b = parent[b];
            return a;
        };
        auto split = [&](auto&& self,int start,int outside)->int {
            V exposed;
            int x = -1, y = -1;
            work.clear();
            work.push_back(start);
            parent[start] = -1;
            depth[start] = 0;
            for (std::size_t i = 0; i < work.size(); ++i) {
                int u = work[i];
                size[u] = 1;
                for (int v : adj[u]) if (v >= 0 && v != parent[u]) {
                    if (removed[v]) {
                        if (x == -1) x = u;
                        else y = u;
                        // The vertices crossing a cut are exactly the
                        // intersection of the two bags incident to it.
                        for (int w : bags[u])
                            if (std::find(bags[v].begin(),bags[v].end(),w) != bags[v].end() &&
                                std::find(exposed.begin(),exposed.end(),w) == exposed.end())
                                exposed.push_back(w);
                    } else {
                        parent[v] = u;
                        depth[v] = depth[u]+1;
                        work.push_back(v);
                    }
                }
            }
            int a = start;
            for (int i = int(work.size()); i-- > 0;) {
                int u = work[i];
                if (size[u] > int(work.size()/2) && a == start) a = u;
                if (parent[u] != -1) size[parent[u]] += size[u];
            }
            if (y != -1) {
                // Project the centroid to the path between contacts.
                // A child larger than half has only one contact, so it
                // is halved unconditionally on the next level.
                int c = lca(x,y);
                for (int b : {lca(a,x),lca(a,y)}) if (depth[b] > depth[c]) c = b;
                a = c;
            }

            auto& t = tree_[a];
            t.parent = outside;
            t.bag.swap(exposed);
            if (outside != -1) {
                t.depth = tree_[outside].depth+1;
                for (int u : t.bag) t.up.push_back(tree_[outside].find(u));
            }
            for (int u : bags[a]) if (t.find(u) == t.size()) {
                home_[u] = a;
                t.bag.push_back(u);
            }
            t.head = head[a];
            for (int e = t.head; e >= 0; e = edges_[e].next) {
                edges_[e].i = t.find(edges[e].from);
                edges_[e].j = t.find(edges[e].to);
            }
            const auto d = std::size_t(t.size());
            if (d && d > t.matrix.max_size() / d)
                throw std::length_error("separator matrix too large");
            t.matrix.assign(d*d,zero_);
            removed[a] = 1;
            int pos = 0;
            for (int v : adj[a]) if (v != -1 && !removed[v])
                t.child[pos++] = self(self,v,a);
            pull(a);
            return a;
        };
        split(split,0,-1);
    }

    void refresh(int a) {
        for (; a != -1; a = tree_[a].parent) pull(a);
    }

public:
    WidthDAG(int n,const std::vector<Edge>& edges,const V& order,Semiring ops,int max_width = 8)
        : n_(n), op_(std::move(ops)), zero_(op_.zero()), one_(op_.one()) {
        if (n < 0 || max_width < 0 || order.size() != std::size_t(n))
            throw std::invalid_argument("invalid dimensions");
        if (n > std::numeric_limits<int>::max()/2 ||
            edges.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("network too large");
        home_.resize(n);
        active_.assign(n,1);
        edges_.reserve(edges.size());
        weight_.reserve(edges.size());
        if (n || !edges.empty()) build(edges,order,max_width);
    }

    int width() const { return width_; }

    void set_edge(int id,T value) {
        if (id < 0 || id >= int(edges_.size())) throw std::out_of_range("edge index");
        weight_[id] = std::move(value);
        refresh(edges_[id].owner);
    }

    void set_enabled(int v,bool active) {
        check(v);
        if (active_[v] == active) return;
        active_[v] = active;
        refresh(home_[v]);
    }

    T path(int u,int v) const {
        check(u);
        check(v);
        if (u > v || !active_[u] || !active_[v]) return zero_;
        if (u == v) return one_;
        int a = home_[u], b = home_[v];
        Row f(tree_[a].size(),zero_), g(tree_[b].size(),zero_), tmp;
        f[tree_[a].find(u)] = one_;
        g[tree_[b].find(v)] = one_;
        T answer = zero_;
        // f,g stop at the first/last interface hit. Internal vertices
        // forgotten here can now be traversed, but exports remain stops.
        while (a != -1) {
            const bool both = a == b;
            const bool left = tree_[a].depth >= tree_[b].depth;
            const auto& t = tree_[left ? a : b];
            int h = int(t.up.size()), d = t.size();
            int p = t.parent, next = p == -1 ? 0 : tree_[p].size();
            if (!left || both) {
                tmp.assign(next,zero_);
                for (int i = 0; i < (both ? d : h); ++i) {
                    T sum = g[i];
                    for (int j = h; j < d; ++j) if (active_[t.bag[j]])
                        accum(sum,t.matrix[t.at(i,j)],g[j]);
                    if (i < h) tmp[t.up[i]] = std::move(sum);
                    else if (active_[t.bag[i]]) accum(answer,f[i],sum);
                }
                g.swap(tmp);
                b = p;
            }
            if (left) {
                tmp.assign(next,zero_);
                for (int j = 0; j < h; ++j) {
                    T sum = f[j];
                    for (int i = h; i < d; ++i) if (active_[t.bag[i]])
                        accum(sum,f[i],t.matrix[t.at(i,j)]);
                    tmp[t.up[j]] = std::move(sum);
                }
                f.swap(tmp);
                a = p;
            }
        }
        return answer;
    }
};
} // namespace eez::fast
