#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/SeriesParallelOrder.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/SeriesParallelOrder.hpp.html
#include <algorithm>
#include <climits>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::series_order {

// ID n+i for the i-th join. Series requires every left job before every right job.
struct Join {
    int left, right;
    bool series;
};

template<class B>
struct Plan {
    std::vector<int> order, cuts;
    std::optional<B> total;
};

// Minimize sum_{i before j} d[i] * c[j]. Initial costs 0, d >= 0.
// Require sum abs(c), sum d <= LLONG_MAX; signed c and zero durations are OK.
struct Inversion {
    long long c, d;
    __int128_t cost = 0;
};
struct InversionRule {
    bool before(const Inversion& a, const Inversion& b) const {
        // Treat a neutral (0,0) as ratio zero to keep equivalence transitive.
        if (!a.d && !b.d) {
            auto sign = [](long long x) { return (x > 0) - (x < 0); };
            return sign(a.c) > sign(b.c);
        }
        auto den = [](const Inversion& t) { return !t.c && !t.d ? 1LL : t.d; };
        return __int128_t(a.c)*den(b) > __int128_t(b.c)*den(a);
    }
    Inversion concat(const Inversion& a, const Inversion& b) const {
        return {a.c+b.c, a.d+b.d, a.cost+b.cost+__int128_t(a.d)*b.c};
    }
};

namespace detail {

inline int count(std::size_t n) {
    if (n > INT_MAX/2) throw std::length_error("series_order size");
    return int(n);
}

// Each live job ID is the first job of an indivisible block. An AVL tree stores
// its blocks in their execution order, weakly sorted by Rule::before.
template<class B, class Rule>
class Scheduler {
    struct Node {
        int child[2] = {-1,-1};
        int height = 1, next = -1, tail = -1;
    };
    std::vector<B> jobs_;
    std::vector<Node> tree_;
    Rule rule_;

    int height(int x) const { return x < 0 ? 0 : tree_[x].height; }
    void pull(int x) {
        auto& t = tree_[x];
        t.height = 1 + std::max(height(t.child[0]), height(t.child[1]));
    }
    int rotate(int x, int d) {
        int y = tree_[x].child[d];
        tree_[x].child[d] = tree_[y].child[1-d];
        tree_[y].child[1-d] = x;
        pull(x);
        pull(y);
        return y;
    }
    int balance(int x) {
        for (int d : {0,1}) {
            int& y = tree_[x].child[d];
            if (height(y) <= height(tree_[x].child[1-d])+1) continue;
            if (height(tree_[y].child[1-d]) > height(tree_[y].child[d]))
                y = rotate(y,1-d);
            return rotate(x,d);
        }
        pull(x);
        return x;
    }
    int join(int a, int x, int b) {
        if (height(a) > height(b)+1) {
            tree_[a].child[1] = join(tree_[a].child[1],x,b);
            return balance(a);
        }
        if (height(b) > height(a)+1) {
            tree_[b].child[0] = join(a,x,tree_[b].child[0]);
            return balance(b);
        }
        tree_[x].child[0] = a;
        tree_[x].child[1] = b;
        pull(x);
        return x;
    }
    bool before(int x, int y) const { return rule_.before(jobs_[x],jobs_[y]); }
    std::pair<int,int> split(int x, int pivot) {
        if (x < 0) return {-1,-1};
        int a = tree_[x].child[0], b = tree_[x].child[1];
        if (before(x,pivot)) {
            auto [u,v] = split(b,pivot);
            return {join(a,x,u),v};
        }
        auto [u,v] = split(a,pivot);
        return {u,join(v,x,b)};
    }
    // Stable union: ties from a precede all ties from b.
    int parallel(int a, int b) {
        if (a < 0 || b < 0) return a < 0 ? b : a;
        auto [u,v] = split(b,a);
        int l = parallel(tree_[a].child[0],u);
        int r = parallel(tree_[a].child[1],v);
        return join(l,a,r);
    }
    int extreme(int x, int d) const {
        while (tree_[x].child[d] >= 0) x = tree_[x].child[d];
        return x;
    }
    int pop(int x, int d) {
        int& y = tree_[x].child[d];
        if (y < 0) return tree_[x].child[1-d];
        y = pop(y,d);
        return balance(x);
    }
    int fuse(int x, int y) {
        jobs_[x] = rule_.concat(jobs_[x],jobs_[y]);
        tree_[tree_[x].tail].next = y;
        tree_[x].tail = tree_[y].tail;
        return x;
    }
    int series(int a, int b) {
        int x = extreme(a,1);
        a = pop(a,1);
        // Only a boundary inversion may remain. Resolve by making it atomic.
        for (;;) {
            if (a >= 0) {
                int y = extreme(a,1);
                if (before(x,y)) {
                    a = pop(a,1);
                    x = fuse(y,x);
                    continue;
                }
            }
            if (b >= 0) {
                int y = extreme(b,0);
                if (before(y,x)) {
                    b = pop(b,0);
                    x = fuse(x,y);
                    continue;
                }
            }
            return join(a,x,b);
        }
    }
    void emit(int x, Plan<B>& p) {
        if (x < 0) return;
        emit(tree_[x].child[0],p);
        for (int y=x; y>=0; y=tree_[y].next) p.order.push_back(y);
        p.cuts.push_back(int(p.order.size()));
        if (p.total) p.total = rule_.concat(*p.total,jobs_[x]);
        else p.total.emplace(std::move(jobs_[x]));
        emit(tree_[x].child[1],p);
    }

public:
    Scheduler(std::vector<B> jobs, Rule op)
        : jobs_(std::move(jobs)), tree_(jobs_.size()), rule_(std::move(op)) {}
    Plan<B> run(const std::vector<Join>& joins) {
        int n = int(jobs_.size());
        Plan<B> result;
        result.cuts.push_back(0);
        if (!n) return result;
        std::vector<int> root(2*n-1,-1);
        for (int i=0; i<n; ++i) tree_[i].tail = root[i] = i;
        for (int i=n; i<2*n-1; ++i) {
            auto [u,v,s] = joins[i-n];
            if (u < 0 || v < 0 || u >= i || v >= i || u == v || root[u] < 0 || root[v] < 0)
                throw std::invalid_argument("series_order join");
            root[i] = s ? series(root[u],root[v]) : parallel(root[u],root[v]);
            root[u] = root[v] = -1;
        }
        result.order.reserve(n);
        emit(root.back(),result);
        return result;
    }
};

} // namespace detail

// concat summarizes concatenation. before is a strict weak order on blocks.
// If !before(y,x), replacing y x by x y never worsens the objective in ANY context.
template<class B, class Rule>
Plan<B> schedule(std::vector<B> jobs, const std::vector<Join>& joins, Rule op) {
    int n = detail::count(jobs.size());
    if (joins.size() != std::size_t(n ? n-1 : 0))
        throw std::invalid_argument("series_order join count");
    return detail::Scheduler<B,Rule>(std::move(jobs),std::move(op)).run(joins);
}

// Each parent (-1 for roots) must precede its children, with arbitrary labeling.
template<class B, class Rule>
Plan<B> schedule_forest(std::vector<B> jobs, const std::vector<int>& parent, Rule op) {
    int n = detail::count(jobs.size());
    if (parent.size() != jobs.size()) throw std::invalid_argument("series_order size");
    std::vector<int> degree(n), pending(n+1,-1), ready;
    for (int p : parent) {
        if (p < -1 || p >= n) throw std::invalid_argument("series_order parent");
        if (p >= 0) ++degree[p];
    }
    for (int i=0; i<n; ++i) if (!degree[i]) ready.push_back(i);
    std::vector<Join> joins;
    joins.reserve(n);
    auto combine = [&](int x,int y,bool s) {
        if (x < 0 || y < 0) return x < 0 ? y : x;
        joins.push_back({x,y,s});
        return n+int(joins.size())-1;
    };
    for (int i=0; i<int(ready.size()); ++i) {
        int x = ready[i], p = parent[x], to = p < 0 ? n : p;
        int subtree = combine(x,pending[x],true);
        pending[to] = combine(pending[to],subtree,false);
        if (p >= 0 && !--degree[p]) ready.push_back(p);
    }
    if (int(ready.size()) != n) throw std::invalid_argument("series_order cycle");
    return schedule(std::move(jobs),joins,std::move(op));
}

} // namespace eez::fast::series_order
