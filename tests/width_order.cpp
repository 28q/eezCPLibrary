#include "../fast/graph/WidthOrder.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::fast::width_order;
using Edges = std::vector<std::pair<int,int>>;

static int width(int n,const Edges& e,const std::vector<int>& p) {
    std::vector g(n,std::vector<bool>(n));
    for (auto [u,v] : e) g[u][v] = g[v][u] = true;
    int w = 0;
    for (int i = 0; i < n; ++i) {
        std::vector<int> next;
        for (int j = i+1; j < n; ++j) if (g[p[i]][p[j]]) next.push_back(p[j]);
        w = std::max(w,int(next.size()));
        for (int v : next) for (int u : next) if (u != v) g[v][u] = true;
    }
    return w;
}

static void witness(int n,const Edges& e,int k,const Result& a) {
    assert(a.status == Status::found);
    assert(int(a.order.size()) == n && int(a.bags.size()) == n && int(a.parent.size()) == n);
    std::vector<int> pos(n,-1), nodes(n), links(n);
    int roots = 0;
    for (int i = 0; i < n; ++i) {
        int v = a.order[i];
        assert(v >= 0 && v < n && pos[v] == -1);
        pos[v] = i;
    }
    for (int v = 0; v < n; ++v) {
        int p = a.parent[v];
        if (p == -1) ++roots;
        else assert(p >= 0 && p < n && pos[p] > pos[v]);
        assert(int(a.bags[v].size()) <= k+1);
        assert(!a.bags[v].empty() && a.bags[v][0] == v);
        for (int u : a.bags[v]) {
            assert(u >= 0 && u < n);
            ++nodes[u];
            if (p >= 0 && std::find(a.bags[p].begin(),a.bags[p].end(),u) != a.bags[p].end())
                ++links[u];
        }
    }
    assert(roots == (n != 0));
    for (int v = 0; v < n; ++v) assert(nodes[v] == links[v]+1);
    for (auto [u,v] : e) {
        if (pos[u] > pos[v]) std::swap(u,v);
        assert(std::find(a.bags[u].begin(),a.bags[u].end(),v) != a.bags[u].end());
    }
    if (n <= 20) assert(width(n,e,a.order) <= k);
}

static void compare(int n,const Edges& e) {
    int best = n;
    std::vector<int> p(n);
    std::iota(p.begin(),p.end(),0);
    do { best = std::min(best,width(n,e,p)); } while (std::next_permutation(p.begin(),p.end()));
    for (int k = 0; k <= n; ++k) {
        const auto a = find(n,e,k);
        if (best <= k) witness(n,e,k,a);
        else assert(a.status == Status::impossible && a.order.empty() && a.bags.empty() && a.parent.empty());
    }
}

template<class Error,class F> static void rejects(F f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

int main() {
    for (int n = 0; n <= 5; ++n) {
        Edges all;
        for (int u = 0; u < n; ++u) for (int v = u+1; v < n; ++v) all.emplace_back(u,v);
        for (unsigned s = 0; s < (1u << all.size()); ++s) {
            Edges e;
            for (unsigned i = 0; i < all.size(); ++i) if ((s >> i) & 1u) e.push_back(all[i]);
            compare(n,e);
        }
    }
    std::mt19937 rng(19);
    for (int t = 0; t < 60; ++t) {
        const unsigned density = rng()%101;
        Edges e;
        for (int u = 0; u < 7; ++u) for (int v = u+1; v < 7; ++v)
            if (rng()%100 < density) e.emplace_back(v,u);
        std::shuffle(e.begin(),e.end(),rng);
        compare(7,e);
    }
    Edges grid;
    for (int i = 0; i < 81; ++i) {
        if (i%9) grid.emplace_back(i,i-1);
        if (i >= 9) grid.emplace_back(i,i-9);
    }
    auto big = find(81,grid,9);
    assert(big.status == Status::unknown && big.states == 0);
    Edges two;
    for (int a : {0,6}) for (int i = 0; i < 3; ++i) for (int j = 3; j < 6; ++j)
        two.emplace_back(a+i,a+j);
    auto one = find(12,two,3,1);
    assert(one.status == Status::unknown && one.states == 1 && one.order.empty());
    witness(12,two,3,find(12,two,3));
    Edges long_cycle;
    for (int i = 0; i < 100000; ++i) long_cycle.emplace_back(i,(i+1)%100000);
    auto c = find(100000,long_cycle,2,0);
    assert(c.states == 0);
    witness(100000,long_cycle,2,c);
    rejects<std::invalid_argument>([]{find(2,{},-1);});
    rejects<std::invalid_argument>([]{find(2,{},64);});
    rejects<std::invalid_argument>([]{find(-1,{},0);});
    rejects<std::invalid_argument>([]{find(2,{{0,0}},2);});
    rejects<std::invalid_argument>([]{find(2,{{0,1},{1,0}},2);});
    rejects<std::out_of_range>([]{find(2,{{0,2}},2);});
}
