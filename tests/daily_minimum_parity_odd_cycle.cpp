#include "../daily/graph/MinimumParityOddCycle.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using W=std::uint64_t;
int main() {
    std::mt19937 rng(519445);
    for(int trial=0;trial<5700;++trial) {
        const int n=1+rng()%8;
        std::vector<ParityCycleEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int m=rng()%20;m;--m) {
            int u=rng()%n,v=rng()%n;
            edges.push_back({u,v,rng()%11,trial%3==0 || bool(rng()%2)});
            const int id=static_cast<int>(edges.size())-1;
            g[u].emplace_back(v,id);g[v].emplace_back(u,id);
        }
        using Metric=std::pair<W,int>;
        std::optional<Metric> best;
        for(int s=0;s<n;++s) {
            auto dfs=[&](auto&& self,int u,int prior,unsigned visited,W d,int h,bool bit)->void {
                for(auto [v,e]:g[u])if(e!=prior) {
                    const auto w=edges[e].weight+d;
                    const bool p=bit^edges[e].bit;
                    const Metric candidate{w,h+1};
                    if(best && candidate>=*best)continue;
                    if(v==s){if(p)best=candidate;}
                    else if(!(visited>>v&1))self(self,v,e,visited|(1u<<v),w,h+1,p);
                }
            };
            dfs(dfs,s,-1,1u<<s,0,0,false);
        }
        const auto got=minimum_parity_odd_cycle(n,edges);
        assert(bool(got)==bool(best));
        if(!got)continue;
        assert((Metric{got->weight,static_cast<int>(got->edge_ids.size())}==*best));
        assert(got->vertices.size()==got->edge_ids.size()+1 && got->vertices.front()==got->vertices.back());
        unsigned seen=0,used=0;bool parity=false;W w=0;
        for(std::size_t i=0;i<got->edge_ids.size();++i) {
            const auto e=got->edge_ids[i];
            const int u=got->vertices[i],v=got->vertices[i+1];
            const auto a=edges[e];
            assert(((a.u==u && a.v==v)||(a.u==v && a.v==u)) && !(seen>>u&1) && !(used>>e&1));
            seen|=1u<<u;used|=1u<<e;parity^=a.bit;w+=a.weight;
        }
        assert(w==got->weight && parity);
    }
    constexpr int n=170000;
    std::vector<ParityCycleEdge> chain;
    for(int i=1;i<n;++i)chain.push_back({i-1,i,static_cast<W>(i%3),true});
    assert(!minimum_parity_odd_cycle(n,chain));
    chain.push_back({n, n+1,7,false});chain.push_back({n,n+1,1,true});
    assert(minimum_parity_odd_cycle(n+2,chain)->weight==8);
    const auto max=std::numeric_limits<W>::max();
    const std::vector<ParityCycleEdge> wide{ {0,1,max,true},{0,1,1,false},{2,2,max,true} };
    assert(minimum_parity_odd_cycle(3,wide)->weight==max);
}
