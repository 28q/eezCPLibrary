#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRetreatCapitalLayers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRetreatCapitalLayers.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<int> single_retreat_capital_layers(int n,const std::vector<std::pair<int,int>>& arcs,int capital){
    using namespace transport_detail;
    check(capital>=0 && capital<n);std::vector<std::vector<int>> g(n);
    for(auto [u,v]:arcs){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);}
    std::vector<int> q{capital},d(n,-1);d[capital]=0;
    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}
    check(size(q.size())==n);auto best=d;
    for(auto it=q.rbegin();it!=q.rend();++it){int u=*it;for(int v:g[u])best[u]=std::min(best[u],d[u]<d[v]?best[v]:d[v]);}
    return best;
}
} // namespace eez::daily
