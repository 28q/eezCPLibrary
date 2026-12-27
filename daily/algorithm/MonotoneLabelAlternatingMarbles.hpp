#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct MonotoneLabelAlternatingMarbles {
    struct Road{int from,to,label;};
    static std::vector<std::vector<int>> solve(int n,std::span<const Road> roads){
        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<std::pair<int,int>>> g(n);
        std::vector<int> indeg(n),q;for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&w>=0);g[u].emplace_back(v,w);++indeg[v];}
        for(int u=0;u<n;++u)if(!indeg[u])q.push_back(u);
        for(std::size_t i=0;i<q.size();++i)for(auto [v,w]:g[q[i]]){(void)w;if(!--indeg[v])q.push_back(v);}
        check(size(q.size())==n);std::vector<std::vector<int>> ans(n,std::vector<int>(n,-1));
        for(long long s=2LL*n-2;s>=0;--s)for(long long i=std::max(0LL,s-n+1);i<n&&i<=s;++i){
            int u=q[i],v=q[s-i];for(auto [x,w]:g[u])if(w>ans[v][x])ans[u][v]=std::max(ans[u][v],w);
        }
        return ans;
    }
};
} // namespace eez::daily
