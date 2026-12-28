#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartnerLossDepartureWaves.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerLossDepartureWaves.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct PartnerLossDepartureWaves {
    static std::vector<int> rounds(int n,const std::vector<std::pair<int,int>>& links,const std::vector<int>& seeds){
        using transport_detail::check;check(n>=0);std::vector<std::vector<int>> g(n);
        auto legal=[n](int u){return u>=0&&u<n;};for(auto[u,v]:links){check(legal(u)&&legal(v)&&u!=v);g[u].push_back(v);g[v].push_back(u);}
        for(auto& e:g){std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());}
        std::vector<int> time(n,-1),q;std::vector<std::size_t> gone(n);
        for(int s:seeds){check(legal(s));if(time[s]<0){time[s]=0;q.push_back(s);}}
        for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int v:g[u])if(time[v]<0&&++gone[v]>=(g[v].size()+1)/2){time[v]=time[u]+1;q.push_back(v);}}
        return time;
    }
};
} // namespace eez::daily
