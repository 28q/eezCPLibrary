#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum"
#include "../../daily/algorithm/OfflineLifetimes.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <utility>

struct Event { int u, v; long long delta; };
struct State {
    std::vector<int> parent;
    std::vector<long long> sum;
    const std::vector<Event>& events;
    const std::vector<int>& ask;
    struct Undo { int a,b,pa,pb; long long old_sum; };
    std::vector<Undo> undo;
    int root(int v) const {
        while (parent[v] >= 0) v = parent[v];
        return v;
    }
    std::size_t snapshot() const { return undo.size(); }
    void apply(int id) {
        auto [u,v,d] = events[id];
        int a = root(u);
        if (v == -1) {
            undo.push_back({a,-1,0,0,sum[a]});
            sum[a] += d;
            return;
        }
        int b = root(v);
        if (a == b) return;
        if (parent[a] > parent[b]) std::swap(a,b);
        undo.push_back({a,b,parent[a],parent[b],sum[a]});
        parent[a] += parent[b];
        parent[b] = a;
        sum[a] += sum[b];
    }
    void rollback(std::size_t k) {
        while (undo.size() > k) {
            auto [a,b,pa,pb,s] = undo.back();
            undo.pop_back();
            sum[a] = s;
            if (b != -1) { parent[a] = pa; parent[b] = pb; }
        }
    }
    void answer(int t) const {
        if (ask[t] != -1) std::cout << sum[root(ask[t])] << '\n';
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<long long> initial(n);
    for (auto& x : initial) std::cin >> x;
    std::vector<Event> events(q);
    std::vector<int> ask(q,-1);
    std::vector<eez::daily::Lifetime> lives;
    lives.reserve(q);
    std::map<std::pair<int,int>,int> open;
    for (int t=0; t<q; ++t) {
        int type,u;
        std::cin >> type >> u;
        if (type == 3) { ask[t] = u; continue; }
        if (type == 2) {
            long long x;
            std::cin >> x;
            events[t] = {u,-1,x};
            lives.push_back({t,q,t});
            continue;
        }
        int v;
        std::cin >> v;
        if (u > v) std::swap(u,v);
        if (type == 0) {
            open[{u,v}] = t;
            events[t] = {u,v,0};
        } else {
            auto it = open.find({u,v});
            lives.push_back({it->second,t,it->second});
            open.erase(it);
        }
    }
    for (const auto& [edge,t] : open) lives.push_back({t,q,t});
    State state{std::vector<int>(n,-1),std::move(initial),events,ask,{}};
    eez::daily::run_lifetimes(q,lives,state);
}
