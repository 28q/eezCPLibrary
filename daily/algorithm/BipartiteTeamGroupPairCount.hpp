#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteTeamGroupPairCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteTeamGroupPairCount.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>
#include <utility>

namespace eez::daily {
inline std::uint64_t bipartite_team_group_pair_count(int groups,const std::vector<int>& g,const std::vector<std::pair<int,int>>& edges){
    using namespace transport_detail;
    int n=size(g.size());check(groups>=0);for(int x:g)check(0<=x && x<groups);
    std::vector<std::vector<int>> inner(n);
    for(auto [u,v]:edges){check(0<=u && u<n && 0<=v && v<n);if(g[u]==g[v]){inner[u].push_back(v);inner[v].push_back(u);}}
    std::vector<int> comp(n,-1),col(n),bad(groups);
    for(int r=0;r<n;++r)if(comp[r]<0){
        std::vector<int> q{r};comp[r]=r;
        for(std::size_t i=0;i<q.size();++i){int v=q[i];for(int u:inner[v]){
            if(comp[u]<0){comp[u]=r;col[u]=col[v]^1;q.push_back(u);}else if(col[u]==col[v])bad[g[r]]=1;
        }}
    }
    U good=0;for(int b:bad)good+=!b;U ans=good?good*(good-1)/2:0;
    using E=std::tuple<int,int,int,int,int>;
    std::vector<E> sorted;
    for(auto [u,v]:edges)if(g[u]!=g[v] && !bad[g[u]] && !bad[g[v]]){
        if(g[u]>g[v])std::swap(u,v);
        sorted.emplace_back(g[u],g[v],comp[u],comp[v],1^col[u]^col[v]);
    }
    std::sort(sorted.begin(),sorted.end());
    std::vector<std::vector<std::pair<int,int>>> links(n);std::vector<int> stamp(n,-1);
    for(std::size_t i=0;i<sorted.size();){
        auto [a,b,c0,c1,k]=sorted[i];(void)c0;(void)c1;(void)k;
        std::vector<int> touched;
        do{auto [aa,bb,u,v,rel]=sorted[i++];(void)aa;(void)bb;
            if(links[u].empty())touched.push_back(u);
            if(links[v].empty())touched.push_back(v);
            links[u].emplace_back(v,rel);links[v].emplace_back(u,rel);
        }while(i<sorted.size() && std::get<0>(sorted[i])==a && std::get<1>(sorted[i])==b);
        bool ok=true;
        for(int r:touched)if(stamp[r]<0){
            std::vector<int> q{r};stamp[r]=0;
            for(std::size_t j=0;j<q.size();++j){int v=q[j];for(auto [u,w]:links[v]){
                int want=stamp[v]^w;if(stamp[u]<0){stamp[u]=want;q.push_back(u);}else if(stamp[u]!=want)ok=false;
            }}
        }
        if(!ok)--ans;
        for(int v:touched){links[v].clear();stamp[v]=-1;}
    }
    return ans;
}
} // namespace eez::daily
