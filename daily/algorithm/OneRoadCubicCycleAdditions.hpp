#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRoadCubicCycleAdditions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRoadCubicCycleAdditions.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t one_road_cubic_cycle_additions(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);
    std::vector<char> seen(t.n);U ans=0;
    for(int r=0;r<t.n;++r)if(adj[r].size()==3 && !seen[r]){std::vector<int> q{r};seen[r]=1;U boundary=0;
        for(std::size_t i=0;i<q.size();++i)for(int v:adj[q[i]]){if(adj[v].size()==2)++boundary;else if(adj[v].size()==3 && !seen[v]){seen[v]=1;q.push_back(v);}}
        if(boundary)ans+=boundary*(boundary-1)/2;
    }
    return ans;
}
} // namespace eez::daily
