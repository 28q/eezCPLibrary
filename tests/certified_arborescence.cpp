#include "../fast/graph/CertifiedArborescence.hpp"
#include <cassert>
#include <climits>
#include <optional>
#include <random>

namespace A = eez::fast::arborescence;
using Edges = std::vector<A::Edge>;
using W = A::Wide;

static std::optional<W> enumerate(int n,int root,const Edges& e) {
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < int(e.size()); ++i) if (e[i].from != e[i].to) adj[e[i].to].push_back(i);
    std::vector<int> pred(n,-1);
    std::optional<W> best;
    auto dfs = [&](auto&& self,int i,W total)->void {
        if (i == n) {
            for (int v = 0; v < n; ++v) {
                int x = v, step = 0;
                while (x != root && step < n) { x = pred[x]; ++step; }
                if (x != root) return;
            }
            if (!best || total < *best) best = total;
        } else if (i == root) self(self,i+1,total);
        else for (int id : adj[i]) {
            pred[i] = e[id].from;
            self(self,i+1,total+e[id].cost);
        }
    };
    dfs(dfs,0,0);
    return best;
}

static void check(int n,int root,const Edges& e) {
    auto d = A::solve(n,root,e);
    auto best = enumerate(n,root,e);
    assert(d.feasible == best.has_value());
    if (!best) {
        assert(!d.blocked.empty() && d.incoming.empty() && d.price.empty() && d.parent.empty());
        std::vector<bool> z(n);
        for (int v : d.blocked) { assert(v >= 0 && v < n && v != root && !z[v]); z[v] = true; }
        for (auto a : e) if (z[a.to]) assert(z[a.from]);
        return;
    }
    assert(d.blocked.empty() && d.cost == *best && d.incoming[root] == -1);
    assert(int(d.incoming.size()) == n && d.price.size() == d.parent.size());
    assert(d.price[root] == 0 && d.parent[root] == -1);
    const int count = int(d.parent.size());
    W sum = 0, dual = 0;
    for (int x = 0; x < count; ++x) {
        int p = d.parent[x];
        assert(p == -1 || (n <= p && x < p && p < count));
        if (x >= n) assert(d.price[x] >= 0);
        dual += d.price[x];
    }
    for (int v = 0; v < n; ++v) if (v != root) {
        int x = v, step = 0;
        while (x != root && step < n) {
            int id = d.incoming[x];assert(id >= 0 && id < int(e.size()) && e[id].to == x);
            x = e[id].from;
            ++step;
        }
        assert(x == root);
        sum += e[d.incoming[v]].cost;
    }
    assert(sum == dual && sum == d.cost);
    for (int i = 0; i < int(e.size()); ++i) {
        auto [u,v,w] = e[i];
        if (u == v || v == root) continue;
        std::vector<bool> seen(count);
        for (int j = u; j != -1; j = d.parent[j]) seen[j] = true;
        W z = 0;
        for (int j = v; j != -1 && !seen[j]; j = d.parent[j]) z += d.price[j];
        assert(z <= w);
        if (d.incoming[v] == i) assert(z == w);
    }
}
template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(745819);
    for (int t = 0; t < 3800; ++t) {
        int n = 1+int(rng()%7), m = int(rng()%20), root = int(rng()%n);
        Edges e;
        for (int j = 0; j < m; ++j)
            e.push_back({int(rng()%n),int(rng()%n),int(rng()%51)-25});
        check(n,root,e);
    }
    check(4,0,{{0,1,LLONG_MAX},{1,2,LLONG_MIN},{2,1,LLONG_MIN},{1,3,LLONG_MAX}});
    check(3,0,{{1,2,-1},{2,1,-1},{1,0,LLONG_MIN},{2,2,LLONG_MIN}});
    check(1,0,{{0,0,LLONG_MIN}});
    const int n = 100000;
    Edges e;
    for (int i = 2; i < n; ++i) { e.push_back({i-1,i,0}); e.push_back({i,1,i-2}); }
    e.push_back({0,1,n});
    auto d = A::solve(n,0,e);
    assert(d.feasible && d.cost == n && int(d.parent.size()) == 2*n-2);
    for (int i = 2; i < n; ++i) assert(e[d.incoming[i]].from == i-1);
    rejects<std::invalid_argument>([]{A::solve(0,0,{});});
    rejects<std::out_of_range>([]{A::solve(2,-1,{});});
    rejects<std::out_of_range>([]{A::solve(2,1,{{0,2,0}});});
    rejects<std::length_error>([]{A::solve(INT_MAX,0,{});});
}
