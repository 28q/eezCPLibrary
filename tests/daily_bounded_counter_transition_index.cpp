#include "../daily/data-structure/BoundedCounterTransitionIndex.hpp"

#include <cassert>
#include <algorithm>
#include <array>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using Tree = eez::daily::BoundedCounterTransitionIndex;
using V = Tree::Value;
using S = Tree::Step;
using B = Tree::Bounds;

static bool check_step(S s,V a,V b) {
    return s.before.contains(a) && s.after.contains(b) && s.delta.contains(b-a);
}
static std::optional<std::vector<V>> naive_path(const std::vector<S>& a,
                                                int l,int r,int c,V x,V y) {
    std::vector<std::optional<std::vector<V>>> cur(c+1), next(c+1);
    cur[x] = std::vector<V>{x};
    for (int i = l; i < r; ++i) {
        for (int j = 0; j <= c; ++j) {
            next[j].reset();
            for (int k = 0; k <= c; ++k) if (cur[k] && check_step(a[i],k,j)) {
                auto v = *cur[k];
                v.push_back(j);
                if (!next[j] || v < *next[j]) next[j] = std::move(v);
            }
        }
        next.swap(cur);
    }
    return cur[y];
}
static void check(const Tree& d,const std::vector<S>& a,int l,int r,int c,bool all_traces) {
    const auto q = d.relation(l,r);
    std::vector<std::optional<B>> inverse(c+1);
    std::optional<B> from, to, delta;
    const auto extend = [](std::optional<B>& v,V x) {
        if (!v) v = B{x,x};
        else { v->lo = std::min(v->lo,x); v->hi = std::max(v->hi,x); }
    };
    for (int x = 0; x <= c; ++x) {
        std::vector<bool> cur(c+1,false);
        cur[x] = true;
        for (int i = l; i < r; ++i) {
            std::vector<bool> next(c+1,false);
            for (int y = 0; y <= c; ++y)
                for (int z = 0; z <= c; ++z)
                    if (cur[z] && check_step(a[i],z,y)) next[y] = true;
            cur.swap(next);
        }
        std::optional<B> forward;
        for (int y = 0; y <= c; ++y) {
            assert(q.reachable(x,y) == cur[y]);
            if (all_traces || (x+y)%5 == 0) {
                const auto w = d.restore(l,r,x,y);
                assert(w.has_value() == cur[y]);
                if (w) assert(w == naive_path(a,l,r,c,x,y));
            }
            if (!cur[y]) continue;
            extend(forward,y);
            extend(inverse[y],x);
            extend(from,x);
            extend(to,y);
            extend(delta,y-x);
        }
        assert(q.forward(x) == forward);
    }
    for (int y = 0; y <= c; ++y) assert(q.inverse(y) == inverse[y]);
    assert(q.empty() == !from && q.inputs() == from && q.outputs() == to && q.deltas() == delta);
}
int main() {
    const S symbols[] = {{{-1,-1}},{{0,0}},{{1,1}},{{-1,1}},{{0,1},{1,3}},
                         {{-1,0},{0,2},{1,3}},{{0,1},{0,0},{1,1}}};
    for (int t = 0; t < 2401; ++t) {
        std::vector<S> a;
        int x = t;
        for (int i = 0; i < 4; ++i) { a.push_back(symbols[x%7]); x /= 7; }
        Tree d(3,a);
        for (int l = 0; l <= 4; ++l) for (int r = l; r <= 4; ++r) check(d,a,l,r,3,true);
    }
    std::mt19937 rng(21685);
    const auto gen = [&]() {
        const auto b = [&]() { auto x = int(rng()%14)-4,y = int(rng()%14)-4; return B{std::min(x,y),std::max(x,y)}; };
        return S{b(),b(),b()};
    };
    for (int t = 0; t < 470; ++t) {
        const int c = rng()%8, n = 1+rng()%25;
        std::vector<S> a(n);
        for (auto& x : a) x = gen();
        Tree d(c,a);
        for (int j = 0; j < 120; ++j) {
            const auto pos = rng()%n;
            d.set(pos,a[pos] = j%3 ? symbols[rng()%7] : gen());
            int l = rng()%(n+1), r = rng()%(n+1);
            if (r < l) std::swap(l,r);
            check(d,a,l,r,c,false);
        }
    }
    constexpr auto max = std::numeric_limits<V>::max(), min = std::numeric_limits<V>::min();
    constexpr V cap = max/2;
    std::vector<S> extreme{{{min,max},{min,max},{min,max}},{{cap,cap}}};
    Tree d(cap,extreme);
    const auto q = d.relation(0,2);
    assert((q.inputs() == B{0,cap} && q.outputs() == B{cap,cap} && q.deltas() == B{0,cap}));
    assert((d.restore(0,2,cap,cap) == std::vector<V>{cap,0,cap}));
    assert(!q.forward(min) && !q.inverse(max));
    d.set(0,{{cap,cap}});
    assert(d.relation(0,2).empty());
    bool bad = false;
    try { d.set(0,{{1,0}}); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad && d.relation(0,2).empty());
    const auto temperature = [](V start, const std::vector<std::array<V,3>>& clients) {
        V previous = 0;
        constexpr V shift = 1000000000;
        std::vector<S> steps;
        for (auto [t,l,r] : clients) {
            steps.push_back({{previous-t,t-previous},{0,2*shift},{l+shift,r+shift}});
            previous = t;
        }
        return Tree(2*shift,steps).relation(0,steps.size()).forward(start+shift).has_value();
    };
    assert(temperature(0,{{5,1,2},{7,3,5},{10,-1,0}}));
    assert(!temperature(12,{{5,7,10},{10,16,20}}));
    assert(temperature(-100,{{100,0,0},{100,-50,50},{200,100,100}}));
    assert(!temperature(100,{{99,-100,0}}));

    const std::vector<S> large(200000,{{1,2}});
    Tree e(500000,large);
    assert((e.relation(0,200000).forward(0) == B{200000,400000}));
    const auto w = e.restore(0,200000,0,300000);
    assert(w && (*w)[100000] == 100000 && (*w)[199999] == 299998);
}
