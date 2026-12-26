#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestParityVisitProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestParityVisitProfile.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> shortest_parity_visit_profile(int n,const std::vector<std::pair<int,int>>& roads){
    using namespace transport_detail;check(n>=0);if(n>18)throw std::length_error("parity itinerary state limit");
    std::vector<std::vector<int>> g(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}
    int masks=1<<n;std::vector<int> dist(n*masks,-1),best(masks,-1),q;best[0]=0;
    for(int v=0;v<n;++v){int st=(1<<v)*n+v;dist[st]=1;q.push_back(st);}
    for(std::size_t i=0;i<q.size();++i){int state=q[i],v=state%n,mask=state/n;if(best[mask]<0)best[mask]=dist[state];
        for(int u:g[v]){int next=(mask^(1<<u))*n+u;if(dist[next]<0){dist[next]=dist[state]+1;q.push_back(next);}}}
    return best;
}
} // namespace eez::daily
