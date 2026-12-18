#include "../daily/graph/BottleneckShortestRoutes.hpp"

#include <cassert>
#include <numeric>
#include <random>

using R = eez::daily::BottleneckShortestRoutes;
using V = R::Value;

int main() {
    std::mt19937 rng(341557);
    for (int t = 0; t < 4500; ++t) {
        const int n = 1 + static_cast<int>(rng() % 8), src = static_cast<int>(rng() % n);
        std::vector<R::Arc> arcs;
        for (std::size_t j = 0, m = rng() % 20; j < m; ++j)
            arcs.push_back({static_cast<int>(rng() % n), static_cast<int>(rng() % n), rng() % 6, rng() % 10});
        R index(n, arcs, src);
        std::vector<std::optional<std::pair<V,V>>> oracle(n);
        const auto dfs = [&](const auto& self, int v, int used, V risk, V len) -> void {
            const auto value = std::pair{risk,len};
            if (!oracle[v] || value < *oracle[v]) oracle[v] = value;
            for (const auto& e : arcs) if (e.from == v && (used >> e.to & 1) == 0)
                self(self, e.to, used | (1 << e.to), std::max(risk,e.risk), len + e.length);
        };
        dfs(dfs, src, 1 << src, 0, 0);
        std::vector<int> targets(n);
        std::iota(targets.begin(), targets.end(), 0);
        targets.push_back(src);
        std::shuffle(targets.begin(), targets.end(), rng);
        const auto batch = index.shortest_batch(targets);
        for (std::size_t i = 0; i < targets.size(); ++i) {
            const int v = targets[i];
            const auto risk = index.minimum_risk(v);
            const auto any = index.minimum_risk_path(v);
            const auto one = index.shortest_at_minimum_risk(v);
            assert(risk.has_value() == oracle[v].has_value());
            assert(any.has_value() == risk.has_value() && one.has_value() == risk.has_value() &&
                   batch[i].has_value() == risk.has_value());
            if (!risk) continue;
            assert(*risk == oracle[v]->first);
            const auto check = [&](const std::vector<std::size_t>& path, std::optional<V> length) {
                int u = src;
                V a = 0, b = 0;
                assert(path.size() < static_cast<std::size_t>(n));
                for (auto id : path) {
                    assert(id < arcs.size());
                    const auto& e = arcs[id];
                    assert(e.from == u);
                    u = e.to;
                    a = std::max(a, e.risk);
                    b += e.length;
                }
                assert(u == v && a == *risk && (!length || b == *length));
            };
            check(*any, std::nullopt);
            for (const auto* route : {&*one, &*batch[i]}) {
                assert(route->risk == *risk && route->length == oracle[v]->second);
                check(route->edges, route->length);
            }
        }
    }
    const auto top = std::numeric_limits<V>::max();
    const std::vector<R::Arc> wide{{0,1,top,top},{1,2,0,1},{0,3,0,top},{3,4,0,1},{0,4,2,0}};
    R boundary(6, wide, 0);
    assert(boundary.shortest_at_minimum_risk(1)->length == top);
    assert(boundary.shortest_at_minimum_risk(2)->risk == top && !boundary.shortest_at_minimum_risk(2)->length);
    assert(boundary.shortest_at_minimum_risk(4)->risk == 0 && !boundary.shortest_at_minimum_risk(4)->length);
    assert(!boundary.shortest_at_minimum_risk(5));
    const std::vector<R::Arc> trap{{0,1,1,100},{0,1,2,1},{1,2,4,1}};
    assert(R(3, trap, 0).shortest_at_minimum_risk(2)->length == 2);
    std::vector<R::Arc> chain;
    for (int i = 1; i < 120001; ++i) chain.push_back({i-1,i,static_cast<V>(i%5),1});
    const auto large = R(120001, chain, 0).shortest_at_minimum_risk(120000);
    assert(large->risk == 4 && large->length == 120000 && large->edges.size() == 120000);
}
