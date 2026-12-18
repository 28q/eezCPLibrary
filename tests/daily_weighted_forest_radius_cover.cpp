#include "../daily/tree/WeightedForestRadiusCover.hpp"

#include <cassert>
#include <random>

using S = eez::daily::ForestRadiusSite;
using P = S::Placement;
using eez::daily::minimum_weight_forest_radius_cover;

int main() {
    std::mt19937 rnd(812663);
    for (int t = 0; t < 6500; ++t) {
        const int n = static_cast<int>(rnd()%12), r = static_cast<int>(rnd()%7);
        std::vector<S> sites(n);
        for (auto& s : sites)
            s = {static_cast<int>(rnd()%23)-11, rnd()%4 != 0, static_cast<P>(rnd()%3)};
        std::vector<std::pair<int,int>> edges;
        constexpr int inf = 1200;
        std::vector<std::vector<int>> dist(n,std::vector<int>(n,inf));
        for (int i = 1; i < n; ++i) if (rnd()%6 != 0) {
            const auto p = static_cast<int>(rnd()%i);
            edges.emplace_back(i,p);
            dist[i][p] = dist[p][i] = 1;
        }
        std::shuffle(edges.begin(),edges.end(),rnd);
        for (int i = 0; i < n; ++i) dist[i][i] = 0;
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)
            dist[i][j] = std::min(dist[i][j],dist[i][k]+dist[k][j]);
        const auto score = [&](int mask) -> std::optional<std::int64_t> {
            std::int64_t sum = 0;
            for (int v = 0; v < n; ++v) {
                const bool chosen = mask >> v & 1;
                if ((chosen && sites[v].placement == P::Forbidden) ||
                    (!chosen && sites[v].placement == P::Forced)) return std::nullopt;
                if (chosen) sum += sites[v].cost;
                if (sites[v].required) {
                    bool covered = false;
                    for (int u = 0; u < n; ++u)
                        if ((mask >> u & 1) != 0 && dist[u][v] <= r) covered = true;
                    if (!covered) return std::nullopt;
                }
            }
            return sum;
        };
        std::optional<std::int64_t> best;
        for (int mask = 0; mask < (1<<n); ++mask) {
            const auto got = score(mask);
            if (got && (!best || *got < *best)) best = got;
        }
        const auto ans = minimum_weight_forest_radius_cover(sites,edges,r);
        assert(ans.has_value() == best.has_value());
        if (ans) {
            assert(ans->cost == *best);
            int chosen = 0;
            for (int v : ans->centers) {
                assert(v >= 0 && v < n && (chosen >> v & 1) == 0);
                chosen |= 1<<v;
            }
            assert(score(chosen) == best);
        }
    }
    const auto lo = std::numeric_limits<std::int64_t>::min();
    const auto hi = std::numeric_limits<std::int64_t>::max();
    std::vector<S> wide{{lo,true,P::Optional},{hi,true,P::Forced}};
    assert(minimum_weight_forest_radius_cover(wide,{},0)->cost == -1);
    wide.push_back({1,false,P::Optional});
    bool threw = false;
    try { (void)minimum_weight_forest_radius_cover(wide,{},0); }
    catch (const std::overflow_error&) { threw = true; }
    assert(threw);
    wide.back().placement = P::Forbidden;
    const std::vector<std::pair<int,int>> cycle{{0,1},{1,0}};
    threw = false;
    try { (void)minimum_weight_forest_radius_cover(wide,cycle,0); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    std::vector<S> sites(50001, {1,true,P::Optional});
    std::vector<std::pair<int,int>> chain;
    for (int v = 1; v < static_cast<int>(sites.size()); ++v) chain.emplace_back(v-1,v);
    assert(minimum_weight_forest_radius_cover(sites,chain,2)->cost == 10001);
}
