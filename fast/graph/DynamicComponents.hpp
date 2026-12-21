#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicComponents.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/DynamicComponents.hpp.html
#include "../tree/TourForest.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Online undirected multigraph, stable insertion IDs. The spanning forest
// uses Holm-de Lichtenberg-Thorup levels; vertex values live only in a
// separate TourForest shadowing level zero, not in every search level.
template<class Algebra>
class DynamicComponents {
public:
    using value_type = typename Algebra::value_type;
    using action_type = typename Algebra::action_type;
private:
    static constexpr int cap = std::numeric_limits<int>::max()/4;
    static constexpr int incident = 1, exact = 2;
    struct Edge {
        int end[2], level = 0, top = 0;
        int prev[2] = {}, next[2] = {};
        int side(int v) const { return end[1] == v; }
    };

    // Compact Euler tours. A vertex stores its first exact-level nontree
    // incidence; each directed token pair stores (-id or 0, lower-level pair).
    // info = 4 * vertex count + OR of the two search flags in the subtree.
    struct Level {
        struct Node {
            int child[2] = {}, up = 0, info = 4, key = 0;
        };
        static constexpr int shift = 10, block = 1<<shift;
        int n, used, spare = 0;
        std::vector<std::unique_ptr<Node[]>> pages;
        explicit Level(int size): n(size), used(n), pages((3*n>>shift)+1) {
            ensure(0);
            at(0).info = 0;
        }
        void ensure(int x) {
            auto& p = pages[x>>shift];
            if (!p) p = std::make_unique<Node[]>(block);
        }
        Node& at(int x) { return pages[x>>shift][x&(block-1)]; }
        int mark(int x) {
            int k = at(x).key;
            return x <= n ? (k ? incident : 0) : (k < 0 ? exact : 0);
        }
        void pull(int x) {
            Node& t = at(x);
            int a = at(t.child[0]).info, b = at(t.child[1]).info;
            t.info = ((a&~3)+(b&~3)+(x<=n ? 4 : 0)) | ((a|b)&3) | mark(x);
        }
        void attach(int x,int d,int y) {
            at(x).child[d] = y;
            if (y) at(y).up = x;
        }
        int detach(int x,int d) {
            int y = std::exchange(at(x).child[d],0);
            if (y) at(y).up = 0;
            pull(x);
            return y;
        }
        void rotate(int x) {
            int p = at(x).up, g = at(p).up, d = at(p).child[1] == x;
            if (g) attach(g,at(g).child[1] == p,x);
            else at(x).up = 0;
            attach(p,d,at(x).child[1-d]);
            attach(x,1-d,p);
            pull(p);
            pull(x);
        }
        void splay(int x) {
            ensure(x);
            while (int p = at(x).up) {
                if (int g = at(p).up) {
                    bool same = (at(g).child[1] == p) == (at(p).child[1] == x);
                    rotate(same ? p : x);
                }
                rotate(x);
            }
        }
        int start(int x) {
            splay(x);
            int y = detach(x,0);
            if (!y) return x;
            while (at(x).child[1]) x = at(x).child[1];
            splay(x);
            attach(x,1,y);
            pull(x);
            return x;
        }
        bool same(int x,int y) {
            splay(x); splay(y);
            return x == y || at(x).up;
        }
        int size(int x) {
            splay(x);
            return at(x).info>>2;
        }
        int set_first(int x,int id) {
            splay(x);
            int old = std::exchange(at(x).key,id);
            pull(x);
            return old;
        }
        // Return a marked edge. Searching by descent ends in a splay too.
        int find(int x,int flag) {
            splay(x);
            if (!(at(x).info&flag)) return 0;
            while (mark(x) != flag) {
                int a = at(x).child[0];
                x = (at(a).info&flag) ? a : at(x).child[1];
            }
            splay(x);
            if (flag == incident) return at(x).key;
            int id = -std::exchange(at(x).key,0);
            pull(x); // exact-level tree edge is about to be promoted
            return id;
        }
        int link(int x,int y,int id,int lower) {
            int t = spare;
            if (t) spare = at(t).key;
            else {
                t = used+1;
                ensure(t); ensure(t+1);
                used += 2;
            }
            at(t) = at(t+1) = Node{};
            at(t).key = -id;
            at(t+1).key = lower;
            attach(t,0,start(x));
            attach(t,1,start(y));
            pull(t);
            attach(t+1,0,t);
            pull(t+1);
            return t;
        }
        int cut(int t) {
            int lower = at(t+1).key;
            start(t);
            splay(t+1);
            detach(t+1,0);
            detach(t+1,1);
            splay(t);
            detach(t,1);
            at(t).key = spare;
            spare = t;
            return lower;
        }
    };

    int n_ = 0, components_ = 0;
    TourForest<Algebra> values_;
    std::vector<Level> levels_;
    std::vector<Edge> edges_;
    static const std::vector<value_type>& checked(const std::vector<value_type>& values) {
        if (values.size() > std::size_t(cap)) throw std::length_error("too many vertices");
        return values;
    }
    void vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex");
    }
    int token(int id) const {
        if (id < 0 || id >= int(edges_.size())-1) throw std::out_of_range("edge ID");
        return id+1;
    }
    void add_incidence(int id) {
        auto& e = edges_[id];
        for (int j = 0; j < 2; ++j) {
            int v = e.end[j];
            int a = levels_[e.level].set_first(v,id);
            e.prev[j] = 0;
            e.next[j] = a;
            if (a) edges_[a].prev[edges_[a].side(v)] = id;
        }
    }
    void remove_incidence(int id) {
        auto& e = edges_[id];
        for (int j = 0; j < 2; ++j) {
            int v = e.end[j], a = e.prev[j], b = e.next[j];
            if (a) edges_[a].next[edges_[a].side(v)] = b;
            else levels_[e.level].set_first(v,b);
            if (b) edges_[b].prev[edges_[b].side(v)] = a;
        }
    }
    void join(int id) {
        auto& e = edges_[id];
        auto [x,y] = e.end;
        for (int i = 0; i <= e.level; ++i)
            e.top = levels_[i].link(x,y,i == e.level ? id : 0,e.top);
        values_.link(x-1,y-1);
        --components_;
    }
    int reconnect(int a,int b,int top) {
        for (int i = top; i >= 0; --i) {
            auto& f = levels_[i];
            if (f.size(a) > f.size(b)) std::swap(a,b);
            bool lifted = false;
            while (int id = f.find(a,incident)) {
                auto& e = edges_[id];
                remove_incidence(id);
                if (!f.same(e.end[0],e.end[1])) {
                    join(id);
                    return id-1;
                }
                // Only the first internal chord actually needs the smaller
                // side lifted. With no chord (or an immediate replacement),
                // changing any levels here would be wasted work.
                if (!lifted) {
                    while (int tree = f.find(a,exact)) {
                        auto& t = edges_[tree];
                        ++t.level;
                        t.top = levels_[i+1].link(t.end[0],t.end[1],tree,t.top);
                    }
                    lifted = true;
                }
                ++e.level;
                add_incidence(id);
            }
        }
        return -1;
    }

public:
    DynamicComponents(const std::vector<value_type>& values,Algebra ops)
        : values_(checked(values),std::move(ops)) {
        n_ = components_ = int(values.size());
        edges_.push_back(Edge{});
        for (int k = n_; k; k /= 2) levels_.emplace_back(n_);
    }
    int components() const { return components_; }
    int insert(int u,int v) {
        vertex(u); vertex(v);
        if (edges_.size() >= std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many insertions");
        int id = int(edges_.size());
        edges_.push_back(Edge{{u+1,v+1}});
        if (u != v) {
            if (!levels_[0].same(u+1,v+1)) join(id);
            else add_incidence(id);
        }
        return id-1;
    }
    // Returns false for a stale ID. replacement, if provided, receives the
    // edge entering the forest or -1 if no such exchange was necessary.
    bool erase(int id,int* replacement = nullptr) {
        int k = token(id);
        if (replacement) *replacement = -1;
        auto& e = edges_[k];
        if (e.level < 0) return false;
        auto [x,y] = e.end;
        if (e.top) {
            values_.cut(x-1,y-1);
            ++components_;
            for (int i = e.level; i >= 0; --i) e.top = levels_[i].cut(e.top);
            int r = reconnect(x,y,e.level);
            if (replacement) *replacement = r;
        } else if (x != y) remove_incidence(k);
        e.level = -1;
        return true;
    }
    bool active(int id) const { return edges_[token(id)].level >= 0; }
    bool tree_edge(int id) const { return edges_[token(id)].top != 0; }
    bool connected(int u,int v) { return values_.connected(u,v); }
    int component_size(int v) { return values_.component_size(v); }
    value_type get(int v) { return values_.get(v); }
    void set(int v,const value_type& x) { values_.set(v,x); }
    value_type fold(int v) { return values_.fold(v); }
    void apply(int v,const action_type& f) { values_.apply(v,f); }
};
} // namespace eez::fast
