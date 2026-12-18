#include "../daily/tree/WeightedForestDomination.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 rng(347834);
    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<4300;++it) {
        const int n=draw(13);
        std::vector<ForestDominationVertex> vertices(n);
        std::vector<std::pair<int,int>> edges;
        std::vector<unsigned> close(n);
        for(int i=0;i<n;++i) {
            close[i]|=1U<<i;
            if(i && draw(4)) {
                int p=draw(i);
                edges.emplace_back(i,p);close[p]|=1U<<i;close[i]|=1U<<p;
            }
            auto& v=vertices[i];
            v.cost=draw(39)-18;
            v.must_be_covered=it%3!=0 || draw(2);
            v.site=it%3==1?DominationSite::Free:static_cast<DominationSite>(draw(3));
        }
        auto cost=[&](unsigned chosen)->std::optional<std::int64_t> {
            std::int64_t total=0;
            for(int i=0;i<n;++i) {
                const auto [w,need,site]=vertices[i];
                if(need && !(close[i]&chosen)) return std::nullopt;
                if(chosen>>i&1U) {
                    if(site==DominationSite::Forbidden) return std::nullopt;
                    total+=w;
                } else if(site==DominationSite::Required) return std::nullopt;
            }
            return total;
        };
        std::optional<std::int64_t> best;
        for(unsigned s=0;s<(1U<<n);++s) if(const auto opt=cost(s);opt && (!best || *opt<*best)) best=opt;
        const auto result=minimum_weight_forest_domination(vertices,edges);
        assert(bool(result)==bool(best));
        if(result) {
            unsigned mask=0;
            for(int i:result->selected) {assert(0<=i && i<n && !(mask>>i&1U));mask|=1U<<i;}
            assert(cost(mask)==best && result->cost==*best);
        }
    }
    constexpr auto max=std::numeric_limits<std::int64_t>::max();
    const std::vector<ForestDominationVertex> isolated{{max}},uncovered{ {1,true,DominationSite::Forbidden} };
    assert(minimum_weight_forest_domination(isolated,{})->cost==max);
    assert(!minimum_weight_forest_domination(uncovered,{}));
    constexpr int n=170000;
    std::vector<ForestDominationVertex> line(n,{1});
    std::vector<std::pair<int,int>> edges;
    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);
    const auto best=minimum_weight_forest_domination(line,edges);
    assert(best->cost==(n+2)/3 && best->selected.size()==static_cast<std::size_t>((n+2)/3));
}
