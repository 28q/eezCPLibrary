#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/TourForest.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Cyclic Euler tours with one value token per vertex and two unweighted
// delimiters per edge. Only vertex tokens count towards lazy actions.
// Algebra: commutative monoid; compose(newer,older) applies older first.
template<class Algebra>
class TourForest {
public:
    using value_type = typename Algebra::value_type;
    using action_type = typename Algebra::action_type;
private:
    using T = value_type;
    using F = action_type;
    struct Node {
        int child[2], up, count;
        T value,sum;
        std::optional<F> lazy;
    };
    int n_ = 0;
    Algebra ops_;
    std::vector<Node> a_;
    std::vector<int> path_, spare_;
    std::map<std::pair<int,int>,int> edge_;

    void check(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex");
    }
    void pull(int x) {
        auto& v = a_[x];
        const auto& l = a_[v.child[0]];
        const auto& r = a_[v.child[1]];
        v.count = l.count+r.count+(x <= n_);
        v.sum = ops_.combine(ops_.combine(l.sum,v.value),r.sum);
    }
    void cover(int x,const F& f) {
        auto& v = a_[x];
        if (!v.count) return;
        v.sum = ops_.apply(f,v.sum,v.count);
        if (x <= n_) v.value = ops_.apply(f,v.value,1);
        if (v.lazy) v.lazy = ops_.compose(f,*v.lazy);
        else v.lazy = f;
    }
    void push(int x) {
        auto& v = a_[x];
        if (!v.lazy) return;
        cover(v.child[0],*v.lazy);
        cover(v.child[1],*v.lazy);
        v.lazy.reset();
    }
    void attach(int p,int dir,int x) {
        a_[p].child[dir] = x;
        if (x) a_[x].up = p;
    }
    void rotate(int x) {
        int p = a_[x].up, g = a_[p].up;
        int d = a_[p].child[1] == x;
        if (g) attach(g,a_[g].child[1] == p,x);
        else a_[x].up = 0;
        attach(p,d,a_[x].child[1-d]);
        attach(x,1-d,p);
        pull(p);
        pull(x);
    }
    void splay(int x) {
        path_.clear();
        for (int p = x; p; p = a_[p].up) path_.push_back(p);
        for (auto i = path_.rbegin(); i != path_.rend(); ++i) push(*i);
        while (int p = a_[x].up) {
            if (int g = a_[p].up) {
                bool zigzig = (a_[g].child[1] == p) == (a_[p].child[1] == x);
                rotate(zigzig ? p : x);
            }
            rotate(x);
        }
    }
    int detach(int x,int d) {
        int y = std::exchange(a_[x].child[d],0);
        if (y) a_[y].up = 0;
        pull(x);
        return y;
    }
    // Rotate a cyclic sequence to start at x. No reversal is needed.
    int start_at(int x) {
        splay(x);
        int prefix = detach(x,0);
        if (!prefix) return x;
        while (a_[x].child[1]) x = a_[x].child[1];
        splay(x);
        attach(x,1,prefix);
        pull(x);
        return x;
    }
    // Rotate to p->v; the entire v-side (and the inbound delimiter)
    // is now exactly the left subtree of v->p.
    int expose(int v,int p) {
        check(v); check(p);
        auto it = edge_.find(std::minmax(v,p));
        if (it == edge_.end()) return 0;
        int t = it->second;
        start_at(t+(p > v));
        int out = t+(v > p);
        splay(out);
        return out;
    }

public:
    TourForest(const std::vector<T>& values,Algebra ops): ops_(std::move(ops)) {
        if (values.size() > std::size_t(std::numeric_limits<int>::max()-1)/3)
            throw std::length_error("too many vertices");
        n_ = int(values.size());
        T e = ops_.identity();
        a_.assign(3*n_+1,Node{{0,0},0,0,e,e,std::nullopt});
        path_.reserve(3*n_);
        spare_.reserve(n_);
        for (int i = 1; i <= n_; ++i) {
            a_[i].count = 1;
            a_[i].value = a_[i].sum = values[i-1];
            spare_.push_back(n_+2*i-1);
        }
    }

    bool connected(int u,int v) {
        check(u); check(v);
        if (u == v) return true;
        splay(u+1);
        splay(v+1);
        return a_[u+1].up != 0;
    }
    bool link(int u,int v) {
        if (connected(u,v)) return false;
        int t = spare_.back();
        edge_.emplace(std::minmax(u,v),t);
        spare_.pop_back();
        int a = t+(u > v), b = t+(v > u);
        int x = start_at(u+1), y = start_at(v+1);
        // tour(u), u->v, tour(v), v->u
        attach(a,0,x);
        attach(a,1,y);
        pull(a);
        attach(b,0,a);
        pull(b);
        return true;
    }
    bool cut(int u,int v) {
        int out = expose(u,v);
        if (!out) return false;
        int t = out-(u > v);
        int in = t+(v > u);
        detach(out,0);
        detach(out,1);
        splay(in); // first token in the detached prefix
        detach(in,1);
        a_[in] = a_[out] = a_[0];
        edge_.erase(std::minmax(u,v));
        spare_.push_back(t);
        return true;
    }
    void set(int v,const T& x) {
        check(v); splay(v+1);
        a_[v+1].value = x;
        pull(v+1);
    }
    T get(int v) {
        check(v); splay(v+1);
        return a_[v+1].value;
    }
    int component_size(int v) {
        check(v); splay(v+1);
        return a_[v+1].count;
    }
    T fold(int v) {
        check(v); splay(v+1);
        return a_[v+1].sum;
    }
    void apply(int v,const F& f) {
        check(v); splay(v+1);
        cover(v+1,f);
    }
    int side_size(int v,int p) {
        int x = expose(v,p);
        return x ? a_[a_[x].child[0]].count : 0;
    }
    std::optional<T> fold_side(int v,int p) {
        int x = expose(v,p);
        if (!x) return std::nullopt;
        return a_[a_[x].child[0]].sum;
    }
    bool apply_side(int v,int p,const F& f) {
        int x = expose(v,p);
        if (!x) return false;
        cover(a_[x].child[0],f);
        pull(x);
        return true;
    }
};
} // namespace eez::fast
