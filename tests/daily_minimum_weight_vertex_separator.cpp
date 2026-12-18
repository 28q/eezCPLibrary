#include "../daily/graph/MinimumWeightVertexSeparator.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Weights = std::vector<std::optional<long long>>;
using Edges = std::vector<std::pair<int,int>>;

int main() {
    std::mt19937 rng(309247);
    for (int trial = 0; trial < 5100; ++trial) {
        int n = rng()%9, sources = 0, sinks = 0, removable = 0;
        Weights weights(n);
        Edges arcs;
        std::vector<int> start, stop;
        for (int i = 0; i < n; ++i) {
            if (rng()%4 == 0) { sources |= 1<<i; start.push_back(i); }
            if (rng()%4 == 0) { sinks |= 1<<i; stop.push_back(i); }
            if (rng()%4 != 0) weights[i] = rng()%12;
            if (weights[i] && !((sources|sinks)>>i&1)) removable |= 1<<i;
        }
        for (int j = n ? rng()%32 : 0; j; --j) arcs.emplace_back(rng()%n,rng()%n);
        auto reach = [&](int mask) {
            int reached = sources;
            for (int j = 0; j < n; ++j)
                for (auto [u,v] : arcs)
                    if ((reached>>u&1) && !(mask>>v&1)) reached |= 1<<v;
            return reached;
        };
        long long best = 999;
        for (int mask = removable; ; mask = (mask-1)&removable) {
            if (!(reach(mask)&sinks)) {
                long long price = 0;
                for (int i = 0; i < n; ++i) if (mask>>i&1) price += *weights[i];
                best = std::min(best,price);
            }
            if (mask == 0) break;
        }
        const auto got = minimum_weight_vertex_separator(weights, arcs, start, stop);
        assert(got.feasible() == (best < 999));
        if (got.feasible()) {
            assert(got.cost == best);
            int mask = 0;
            long long cost = 0;
            for (int v : got.removed) {
                assert((removable>>v&1) && !(mask>>v&1));
                mask |= 1<<v; cost += *weights[v];
            }
            assert(cost == best && !(reach(mask)&sinks));
            for (int v = 0; v < n; ++v) assert(got.reachable[v] == bool(reach(mask)>>v&1));
        } else {
            assert(got.reachable.empty() && got.removed.empty());
            const auto& p = got.protected_path;
            assert((sources>>p.front()&1) && (sinks>>p.back()&1));
            for (int v : p) assert(!(removable>>v&1));
            for (std::size_t i = 1; i < p.size(); ++i)
                assert(std::find(arcs.begin(),arcs.end(),std::pair{p[i-1],p[i]}) != arcs.end());
        }
    }
    constexpr int n = 140000;
    Edges chain;
    Weights costs(n, 4);
    for (int i = 1; i < n; ++i) chain.emplace_back(i-1,i);
    costs[n/2] = 1;
    const std::vector<int> s{0}, t{n-1};
    const auto a = minimum_weight_vertex_separator(costs,chain,s,t);
    assert(a.cost == 1 && a.removed == std::vector{n/2} && a.reachable[n/2-1] && !a.reachable[n/2]);
    const Edges p{ {0,1}, {1,2} };
    const std::vector<int> t2{2};
    const auto max = std::numeric_limits<long long>::max();
    assert(minimum_weight_vertex_separator(Weights{0,max-1,0},p,s,t2).cost == max-1);
    try {
        (void)minimum_weight_vertex_separator(Weights{0,max,0},p,s,t2);
        assert(false);
    } catch (const std::overflow_error&) {}
}
