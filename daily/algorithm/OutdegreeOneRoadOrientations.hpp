#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OutdegreeOneRoadOrientations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OutdegreeOneRoadOrientations.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::uint32_t outdegree_one_road_orientations(int n,const std::vector<std::pair<int,int>>& edges,std::uint32_t mod){
    using namespace transport_detail;check(n>=0 && mod>0);std::vector<std::vector<int>> g(n);
    for(auto[a,b]:edges){check(a>=0 && a<n && b>=0 && b<n && a!=b);g[a].push_back(b);g[b].push_back(a);}
    std::vector<char> seen(n);U ways=1%mod;
    for(int r=0;r<n;++r)if(!seen[r]){std::vector<int> q{r};seen[r]=1;U degrees=0;
        for(std::size_t i=0;i<q.size();++i){int v=q[i];degrees+=g[v].size();for(int u:g[v])if(!seen[u]){seen[u]=1;q.push_back(u);}}
        if(degrees!=2*U(q.size()))return 0;
        ways=2*ways%mod;
    }
    return static_cast<std::uint32_t>(ways);
}
} // namespace eez::daily
