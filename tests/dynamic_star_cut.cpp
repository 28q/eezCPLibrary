#include "../fast/graph/DynamicStarCut.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <random>

using Cut = eez::fast::DynamicStarCut;
using W = Cut::Wide;
using Edge = Cut::Edge;

static W cost(const std::vector<long long>& w,const std::vector<Edge>& e,unsigned mask) {
    W z = 0;
    for (unsigned i = 0; i < w.size(); ++i) if (mask>>i&1u) z += w[i];
    for (auto [u,v,c] : e) if ((mask>>u&1u) != (mask>>v&1u)) z += c;
    return z;
}

static void check(const Cut& g,const std::vector<long long>& w,const std::vector<Edge>& e) {
    std::pair<W,int> b{W(1)<<120,0};
    for (unsigned x = 1; x < (1u<<w.size()); ++x)
        b = std::min(b,std::pair{cost(w,e,x),std::popcount(x)});
    assert(b.first == g.minimum() && b.second == g.shore_size());
    const auto s = g.shore();
    assert(int(s.size()) == b.second);
    unsigned mask = 0;
    for (int i : s) {
        assert(i >= 0 && i < int(w.size()) && !(mask>>i&1u));
        mask |= 1u<<i;
    }
    assert(cost(w,e,mask) == b.first);
}
template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(629191);
    for (int i = 0; i < 600; ++i) {
        int n = int(rng()%10)+1, m = int(rng()%25);
        std::vector<Edge> e;
        for (int j = 0; j < m; ++j) e.push_back({int(rng()%n),int(rng()%n),int(rng()%8)});
        std::vector<long long> w(n);
        for (auto& x : w) x = int(rng()%8);
        Cut g(w,e);
        check(g,w,e);
        for (int j = 0; j < 27; ++j) {
            int v = int(rng()%n);
            w[v] = int(rng()%8);
            g.set(v,w[v]);
            check(g,w,e);
        }
    }
    {
        std::vector<long long> w{LLONG_MAX,LLONG_MAX,LLONG_MAX};
        std::vector<Edge> e{{0,1,LLONG_MAX},{1,2,LLONG_MAX},{0,2,LLONG_MAX},{0,2,LLONG_MAX}};
        Cut g(w,e);
        assert(g.minimum() == 3*W(LLONG_MAX));
        assert(g.shore_size() == 1);
        for (int i = 0; i < 100000; ++i) g.set(1,(i%2)?LLONG_MAX:0);
        check(g,w,e);
        g.set(1,w[1] = 0);
        check(g,w,e);
    }
    {
        const int n = 600;
        std::vector<long long> w(n,0);
        std::vector<Edge> e;
        for (int i = 1; i < n; ++i) e.push_back({i-1,i,17});
        Cut g(w,e);
        auto full = g.shore();
        std::sort(full.begin(),full.end());
        assert(g.minimum() == 0 && g.shore_size() == n);
        for (int i = 0; i < n; ++i) assert(full[i] == i);
        for (int i = n-1; i > 0; --i) g.set(i,100);
        assert(g.minimum() == 17 && g.shore() == std::vector<int>{0});
    }
    rejects<std::invalid_argument>([]{Cut({},{});});
    rejects<std::invalid_argument>([]{Cut({-1},{});});
    rejects<std::invalid_argument>([]{Cut({0},{{0,0,-1}});});
    rejects<std::out_of_range>([]{Cut({0},{{0,1,0}});});
    Cut s({0},{});
    rejects<std::invalid_argument>([&]{s.set(0,-1);});
    rejects<std::out_of_range>([&]{s.set(-1,0);});
    assert(s.minimum() == 0 && s.shore() == std::vector<int>{0});
}
