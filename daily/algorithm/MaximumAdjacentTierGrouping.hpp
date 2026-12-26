#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumAdjacentTierGrouping.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumAdjacentTierGrouping.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct AdjacentTierPlan{int groups;std::vector<int> tier;};
inline std::optional<AdjacentTierPlan> maximum_adjacent_tier_grouping(int n,const std::vector<std::pair<int,int>>& edges){
    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>> g(n);
    for(auto [a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}
    std::vector<int> col(n,-1),d(n,-1);AdjacentTierPlan result{0,std::vector<int>(n)};
    for(int s=0;s<n;++s)if(col[s]<0){std::vector<int> component{s};col[s]=0;
        for(std::size_t j=0;j<component.size();++j){int v=component[j];for(int u:g[v]){if(col[u]<0){col[u]=col[v]^1;component.push_back(u);}else if(col[u]==col[v])return std::nullopt;}}
        int diameter=-1;
        for(int r:component){std::vector<int> q{r};d[r]=0;
            for(std::size_t j=0;j<q.size();++j){int v=q[j];for(int u:g[v])if(d[u]<0){d[u]=d[v]+1;q.push_back(u);}}
            if(d[q.back()]>diameter){diameter=d[q.back()];for(int v:component)result.tier[v]=result.groups+d[v];}
            for(int v:component)d[v]=-1;
        }
        result.groups+=diameter+1;
    }
    return result;
}
} // namespace eez::daily
