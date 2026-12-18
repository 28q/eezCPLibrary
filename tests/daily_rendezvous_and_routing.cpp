#include "../daily/graph/FunctionalRendezvous.hpp"
#include "../daily/graph/FuelPriceRouting.hpp"
#include "../daily/tree/MinimumTreePathStabbing.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;
int main() {
    std::mt19937_64 rng(49273);
    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<2800;++it) {
        const int n=1+r(20);
        std::vector<int> next(n);
        for(int& x:next) x=r(n);
        FunctionalRendezvous g(next);
        auto build=[&](U steps) {
            std::vector<int> out(n);
            for(int s=0;s<n;++s) {
                std::vector<int> seen(n,-1),orbit;
                int x=s;
                for(;seen[x]==-1;x=next[x]) { seen[x]=static_cast<int>(orbit.size());orbit.push_back(x); }
                const U head=seen[x],len=orbit.size();
                out[s]=orbit[steps<len?steps:head+(steps-head)%(len-head)];
            }
            return out;
        };
        const U a=it%4?1+r(37):rng()|1U, b=it%5?1+r(37):rng()|1U;
        for(auto [sa,sb]:{std::pair{a,b},std::pair{a,a},std::pair{U{1},U{1}},
                          std::pair{std::numeric_limits<U>::max(),U{1}}}) {
            const auto f=build(sa),h=build(sb);
            for(int q=0;q<12;++q) {
                const int s=r(n),t=r(n);
                std::vector<bool> seen(n*n);
                int u=s,v=t;U j=0;
                while(u!=v && !seen[u*n+v]) {seen[u*n+v]=true;u=f[u];v=h[v];++j;}
                const auto ans=g.first_meeting(s,t,sa,sb);
                assert(bool(ans)==(u==v));
                if(ans) assert(ans->round==j && ans->vertex==u);
            }
        }
    }
    for(int it=0;it<2400;++it) {
        const int n=1+r(8),cap=r(8),m=r(24);
        const int s=r(n),t=r(n),init=r(cap+1),required=r(cap+1);
        std::vector<U> price(n);
        for(U& x:price) x=r(13);
        std::vector<FuelRoad> roads;
        for(int j=0;j<m;++j) roads.push_back({r(n),r(n),static_cast<std::size_t>(r(cap+3))});
        const int width=cap+1,states=n*width;
        std::vector<U> dist(states,1000000);
        dist[s*width+init]=0;
        for(int j=0;j<states;++j) {
            for(int u=0;u<n;++u) for(int f=0;f<cap;++f)
                dist[u*width+f+1]=std::min(dist[u*width+f+1],dist[u*width+f]+price[u]);
            for(auto [u,v,w]:roads) for(int f=static_cast<int>(w);f<=cap;++f)
                dist[v*width+f-w]=std::min(dist[v*width+f-w],dist[u*width+f]);
        }
        U best=*std::min_element(dist.begin()+t*width+required,dist.begin()+(t+1)*width);
        const auto got=minimum_fuel_route(price,roads,cap,s,t,init,required);
        assert(bool(got)==(best<1000000));
        if(got) {
            int now=s;std::size_t f=init;U value=0;
            for(auto [kind,v,e,a]:got->actions) {
                assert(now==v);
                if(kind==FuelAction::Buy) { f+=a;value+=a*price[v];assert(f<=static_cast<U>(cap)); }
                else {
                    auto edge=roads.at(e);
                    assert(edge.source==now && edge.consumption==a && a<=f);
                    now=edge.target;f-=a;
                }
            }
            assert(now==t && f>=static_cast<U>(required) && f==got->final_fuel &&
                   best==got->cost && value==best);
        }
    }
    for(int it=0;it<2600;++it) {
        const int n=1+r(10);
        std::vector<std::pair<int,int>> edges,paths;
        std::vector<std::vector<int>> adj(n);
        for(int i=1;i<n;++i) if(r(4)) {
            const int p=r(i);
            edges.emplace_back(i,p);adj[i].push_back(p);adj[p].push_back(i);
        }
        std::vector<unsigned> masks;
        for(int j=r(13);j>0;--j) {
            const int s=r(n),t=r(n);
            auto dfs=[&](auto self,int u,int p,unsigned mask)->unsigned {
                mask|=1U<<u;
                if(u==t) return mask;
                for(int v:adj[u]) if(v!=p) if(unsigned found=self(self,v,u,mask))return found;
                return 0;
            };
            const unsigned mask=dfs(dfs,s,-1,0);
            if(mask) { masks.push_back(mask);paths.emplace_back(s,t); }
        }
        auto covers=[&](unsigned mask){return std::all_of(masks.begin(),masks.end(),[&](unsigned a){return a&mask;});};
        int best=n;
        for(unsigned mask=0;mask<1U<<n;++mask) if(covers(mask)) best=std::min(best,std::popcount(mask));
        const auto got=minimum_tree_path_stabbing(n,edges,paths);
        assert(got.vertices.size()==static_cast<std::size_t>(best) && got.disjoint_paths.size()==got.vertices.size());
        unsigned chosen=0,covered=0;
        for(int u:got.vertices) {assert(!(chosen>>u&1U));chosen|=1U<<u;}
        for(auto i:got.disjoint_paths) {
            const auto mask=masks.at(i);assert(!(covered&mask));covered|=mask;
        }
        assert(covers(chosen));
    }
    constexpr U high=std::numeric_limits<U>::max();
    const std::vector<U> price{high,0};
    const std::vector<FuelRoad> roads{ {0,1,1}, {0,1,2} };
    assert(minimum_fuel_route(price,roads,2,0,1)->cost==high);
    assert(minimum_fuel_route(price,roads,2,0,1,0,2)->cost==high);
    assert(!minimum_fuel_route(price,std::span<const FuelRoad>(roads).subspan(1),2,0,1));
    constexpr int N=120000;
    std::vector<int> chain(N);
    std::iota(chain.begin(),chain.end(),1); chain.back()=N-1;
    FunctionalRendezvous g(chain);
    assert(g.first_meeting(0,1,1,1)->round==N-1);
    assert(g.first_meeting(0,1,2,1)->round==1);
    std::vector<std::pair<int,int>> edges(N-1),paths(N/3);
    for(int i=0;i<N-1;++i) edges[i]={i,i+1};
    for(int i=0;i<N/3;++i) paths[i]={3*i,3*i+2};
    assert(minimum_tree_path_stabbing(N,edges,paths).vertices.size()==paths.size());
}
