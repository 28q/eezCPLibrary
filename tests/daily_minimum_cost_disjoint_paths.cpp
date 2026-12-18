#include "../daily/graph/MinimumCostDisjointPaths.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 gen(492684);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<4000;++it) {
        const int n=2+r(7),m=r(15),k=r(4),s=r(n);
        int t=r(n-1);if(t>=s) ++t;
        std::vector<CostedDisjointArc> edges;
        for(int j=0;j<m;++j) edges.push_back({r(n),r(n),r(10)});
        struct Path {unsigned edges,internal;I cost;};
        std::vector<Path> paths;
        auto enumerate=[&](auto self,int u,unsigned mask,unsigned visited,I cost)->void {
            if(u==t) {paths.push_back({mask,visited&~((1U<<s)|(1U<<t)),cost});return;}
            for(int i=0;i<m;++i) {
                const auto [a,b,w]=edges[i];
                if(a==u && !(visited>>b&1U)) self(self,b,mask|(1U<<i),visited|(1U<<b),cost+w);
            }
        };
        enumerate(enumerate,s,0,1U<<s,0);
        for(auto mode:{PathDisjointness::edge,PathDisjointness::internal_vertex}) {
            const bool split=mode==PathDisjointness::internal_vertex;
            std::optional<I> best;
            auto brute=[&](auto self,std::size_t from,int left,unsigned used,unsigned mid,I cost)->void {
                if(!left) {if(!best || cost<*best) best=cost;return;}
                for(std::size_t j=from;j<paths.size();++j) {
                    const auto [e,v,w]=paths[j];
                    if(!(used&e) && (!split || !(mid&v))) self(self,j+1,left-1,used|e,mid|v,cost+w);
                }
            };
            brute(brute,0,k,0,0,0);
            const auto found=minimum_cost_disjoint_paths(n,edges,s,t,k,mode);
            assert(bool(found)==bool(best));
            if(!found) continue;
            assert(found->paths.size()==static_cast<std::size_t>(k));
            unsigned used=0,mid=0;
            I value=0;
            for(const auto& route:found->paths) {
                unsigned seen=1U<<s;
                assert(route.vertices.front()==s && route.vertices.back()==t &&
                       route.vertices.size()==route.edge_ids.size()+1);
                for(std::size_t i=0;i<route.edge_ids.size();++i) {
                    const auto e=route.edge_ids[i];
                    const auto [a,b,w]=edges.at(e);
                    assert(a==route.vertices[i] && b==route.vertices[i+1] && !(used>>e&1U) && !(seen>>b&1U));
                    used|=1U<<e;seen|=1U<<b;value+=w;
                }
                const unsigned internal=seen&~((1U<<s)|(1U<<t));
                assert(!split || !(mid&internal));mid|=internal;
            }
            assert(value==best && value==found->cost);
        }
    }
    const std::vector<CostedDisjointArc> reroute{
        {0,1,0},{0,2,0},{1,3,0},{1,4,1},{2,3,1},{2,4,100},{3,5,0},{4,5,0}
    };
    assert(minimum_cost_disjoint_paths(6,reroute,0,5,2)->cost==2);
    // CSES Distinct Routes II public sample, zero-based vertices.
    const std::vector<CostedDisjointArc> sample{
        {0,1,1},{0,2,1},{1,4,1},{1,3,1},{2,4,1},{2,5,1},{3,7,1},{4,7,1},{5,6,1},{6,7,1}
    };
    assert(minimum_cost_disjoint_paths(8,sample,0,7,2)->cost==6);
    const std::vector<CostedDisjointArc> direct{ {0,1,0},{0,1,4},{0,1,2} };
    assert(minimum_cost_disjoint_paths(2,direct,0,1,2,PathDisjointness::internal_vertex)->cost==2);
    constexpr I max=std::numeric_limits<I>::max()/8;
    const std::vector<CostedDisjointArc> wide{ {0,1,max} };
    assert(minimum_cost_disjoint_paths(2,wide,0,1,1)->cost==max);
    constexpr int n=150000;
    std::vector<CostedDisjointArc> line;
    for(int u=0;u+1<n;++u) line.push_back({u,u+1,1});
    assert(minimum_cost_disjoint_paths(n,line,0,n-1,1)->paths.front().edge_ids.size()==line.size());
}
