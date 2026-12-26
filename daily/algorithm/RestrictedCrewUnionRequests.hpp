#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedCrewUnionRequests.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedCrewUnionRequests.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <set>
#include <utility>

namespace eez::daily {
inline std::vector<bool> restricted_crew_union_requests(int n,const std::vector<std::pair<int,int>>& forbidden,const std::vector<std::pair<int,int>>& requests){
    using namespace transport_detail;check(n>=0);std::vector<int> p(n),sz(n,1);std::iota(p.begin(),p.end(),0);std::vector<std::set<int>> block(n);
    auto index=[&](int a,int b){check(a>=0 && a<n && b>=0 && b<n);};
    for(auto[a,b]:forbidden){index(a,b);check(a!=b);block[a].insert(b);block[b].insert(a);}
    auto find=[&](int u){while(u!=p[u]){p[u]=p[p[u]];u=p[u];}return u;};std::vector<bool> accepted;
    for(auto[a,b]:requests){index(a,b);a=find(a);b=find(b);bool can=a==b || !block[a].contains(b);accepted.push_back(can);if(!can || a==b)continue;
        if(sz[a]<sz[b])std::swap(a,b);
        for(int v:block[b]){block[v].erase(b);block[v].insert(a);block[a].insert(v);}block[b].clear();p[b]=a;sz[a]+=sz[b];
    }
    return accepted;
}
} // namespace eez::daily
