#include "../daily/graph/BidirectionalDijkstra.hpp"

#include <cassert>
#include <random>

using R = eez::daily::BidirectionalDijkstra;
using V = R::Length;
using Exact = std::pair<unsigned,V>; // two limbs; random graphs need fewer than n high units

int main() {
    constexpr V top = std::numeric_limits<V>::max();
    const auto add = [](Exact a, Exact b) {
        return Exact{a.first+b.first+(a.second>top-b.second),a.second+b.second};
    };
    std::mt19937 rng(923474);
    for (int t = 0; t < 5700; ++t) {
        const int n = 1 + static_cast<int>(rng()%13);
        std::vector<R::Arc> arcs;
        std::vector<std::vector<std::optional<Exact>>> dist(n,std::vector<std::optional<Exact>>(n));
        for (int v = 0; v < n; ++v) dist[v][v] = Exact{};
        for (unsigned m = rng()%50; m > 0; --m) {
            const int u = static_cast<int>(rng()%n), v = static_cast<int>(rng()%n);
            V w = rng()%12;
            if (t%3 == 0 && rng()%3 == 0) w = top-w;
            arcs.push_back({u,v,w});
            if (!dist[u][v] || Exact{0,w}<*dist[u][v]) dist[u][v] = Exact{0,w};
        }
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
            if (dist[i][k] && dist[k][j]) {
                const auto d = add(*dist[i][k],*dist[k][j]);
                if (!dist[i][j] || d < *dist[i][j]) dist[i][j] = d;
            }
        R index(n,arcs);
        for (int q = 0; q < 30; ++q) {
            const int s = static_cast<int>(rng()%n), d = static_cast<int>(rng()%n);
            const auto out = index.shortest(s,d);
            assert(out.has_value() == dist[s][d].has_value());
            if (!out) continue;
            assert(out->length.has_value() == (dist[s][d]->first == 0));
            int at = s;
            Exact total{};
            assert(out->edges.size() <= (2*static_cast<std::size_t>(n)-2));
            for (auto id : out->edges) {
                assert(id < arcs.size() && arcs[id].from == at);
                total = add(total,{0,arcs[id].length});
                at = arcs[id].to;
            }
            assert(at == d);
            if (out->length) assert(total == *dist[s][d] && *out->length == total.second);
            else assert(total.first > 0);
        }
    }
    const std::vector<R::Arc> wide{{0,1,top},{1,2,1},{0,3,1},{3,1,top-1},{2,2,0}};
    R limits(4,wide);
    assert(limits.shortest(0,1)->length == top);
    assert(limits.shortest(0,2) && !limits.shortest(0,2)->length);
    assert(!limits.shortest(1,0));
    std::vector<R::Arc> chain;
    for (int i = 1; i < 150001; ++i) chain.push_back({i-1,i,1});
    R index(150001,chain);
    assert(index.shortest(0,150000)->length == 150000);
    assert(!index.shortest(150000,0));
    for (int i = 0; i < 50000; ++i) assert(index.shortest(i,i+1)->length == 1);
}
