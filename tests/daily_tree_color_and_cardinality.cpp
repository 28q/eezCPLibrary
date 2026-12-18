#include "../daily/tree/NearestTreeColor.hpp"
#include "../daily/tree/TreeCardinalityCut.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(526313);
    auto draw=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<1800;++it) {
        const int n=draw(13);
        std::vector<std::pair<int,int>> edges;
        std::vector<TreeCutEdge> weighted;
        std::vector<std::vector<int>> g(n);
        std::vector<int> colors(n);
        for(int i=0;i<n;++i) {
            colors[i]=draw(8)-3;
            if(i && draw(5)) {
                const int p=draw(i);
                edges.emplace_back(i,p);
                weighted.push_back({i,p,draw(29)-14});
                g[i].push_back(p);g[p].push_back(i);
            }
        }
        NearestTreeColor<> nearest(colors,edges);
        for(int u=0;u<n;++u) {
            std::vector<int> dist(n,-1),q{u};
            dist[u]=0;
            for(std::size_t i=0;i<q.size();++i) for(int v:g[q[i]]) if(dist[v]<0) {
                dist[v]=dist[q[i]]+1;q.push_back(v);
            }
            for(int c=-4;c<6;++c) for(int excluded=-1;excluded<n;++excluded) {
                std::optional<std::pair<int,int>> best;
                for(int v=0;v<n;++v) if(v!=excluded && dist[v]>=0 && colors[v]==c) {
                    const auto opt=std::pair{dist[v],v};
                    if(!best || opt<*best) best=opt;
                }
                auto got=nearest.nearest(u,c,excluded>=0?std::optional<int>{excluded}:std::nullopt);
                assert(bool(got)==bool(best));
                if(got) assert(got->vertex==best->second && got->distance==best->first);
            }
        }
        const int count=draw(n+1);
        const auto cost=[&](unsigned mask) {
            std::int64_t total=0;
            for(auto [u,v,w]:weighted) if((mask>>u&1U)!=(mask>>v&1U)) total+=w;
            return total;
        };
        std::int64_t lo=1000,hi=-1000;
        for(unsigned mask=0;mask<(1U<<n);++mask) if(std::popcount(mask)==count) {
            lo=std::min(lo,cost(mask));hi=std::max(hi,cost(mask));
        }
        for(auto obj:{TreeCutObjective::Minimize,TreeCutObjective::Maximize}) {
            const auto x=tree_cardinality_cut(n,weighted,count,obj);
            unsigned mask=0;
            for(int v:x.selected) { assert(!(mask>>v&1U));mask|=1U<<v; }
            assert(std::popcount(mask)==count && cost(mask)==x.weight && x.weight==(obj==TreeCutObjective::Minimize?lo:hi));
            std::vector<std::size_t> crossing;
            for(std::size_t i=0;i<weighted.size();++i) {
                auto [u,v,w]=weighted[i];(void)w;
                if((mask>>u&1U)!=(mask>>v&1U)) crossing.push_back(i);
            }
            assert(crossing==x.crossing_edges);
        }
    }
    const std::vector<std::string> color_names{"blue","red","red","blue"};
    const std::vector<std::pair<int,int>> path{ {0,1}, {1,2}, {2,3} };
    const NearestTreeColor<std::string> named(color_names,path);
    assert(named.nearest(0,"red",1)->vertex==2);
    constexpr auto large=std::numeric_limits<std::int64_t>::max();
    const std::vector<TreeCutEdge> extreme{ {0,1,-large} };
    assert(tree_cardinality_cut(2,extreme,1).weight==-large);
    assert(tree_cardinality_cut(2,extreme,0).crossing_edges.empty());
    std::vector<std::pair<int,int>> deep;
    std::vector<int> all(120000);
    for(int v=1;v<static_cast<int>(all.size());++v) deep.emplace_back(v-1,v);
    all.back()=1;
    const NearestTreeColor<> chain(all,deep);
    assert(chain.nearest(0,1)->distance==119999);
    assert(!chain.nearest(0,1,119999));
}
