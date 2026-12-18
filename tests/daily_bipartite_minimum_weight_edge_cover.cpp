#include "../daily/graph/BipartiteMinimumWeightEdgeCover.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 rng(225114);
    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<4500;++it) {
        const int nl=draw(6),nr=draw(6),m=(nl && nr)?draw(14):0;
        std::vector<WeightedEdgeCoverEdge> edges;
        for(int i=0;i<m;++i) edges.push_back({draw(nl),draw(nr),draw(31)-(it%3==0?15:0)});
        auto cost=[&](unsigned selected)->std::optional<std::int64_t> {
            unsigned l=0,r=0;
            std::int64_t payment=0;
            for(int i=0;i<m;++i) if(selected>>i&1U) {
                const auto [a,b,w]=edges[i];l|=1U<<a;r|=1U<<b;payment+=w;
            }
            if(l!=(1U<<nl)-1 || r!=(1U<<nr)-1) return std::nullopt;
            return payment;
        };
        std::optional<std::int64_t> best;
        for(unsigned s=0;s<(1U<<m);++s) if(const auto c=cost(s);c && (!best || *c<*best)) best=c;
        const auto x=minimum_weight_bipartite_edge_cover(nl,nr,edges);
        assert(bool(x)==bool(best));
        if(x) {
            unsigned mask=0;
            for(auto i:x->edges) {assert(i<edges.size() && !(mask>>i&1U));mask|=1U<<i;}
            assert(cost(mask)==best && x->weight==*best);
        }
    }
    constexpr auto max=std::numeric_limits<std::int64_t>::max()/8;
    const std::vector<WeightedEdgeCoverEdge> high{{0,0,max}},low{{0,0,-max}};
    assert(minimum_weight_bipartite_edge_cover(1,1,high)->weight==max);
    assert(minimum_weight_bipartite_edge_cover(1,1,low)->weight==-max);
    // Cheapest incident edges at each vertex are not a minimum cover here.
    const std::vector<WeightedEdgeCoverEdge> e{ {0,0,1}, {0,1,2}, {1,0,2}, {1,1,10} };
    assert(minimum_weight_bipartite_edge_cover(2,2,e)->weight==4);
}
