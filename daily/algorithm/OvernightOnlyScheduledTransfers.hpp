#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvernightOnlyScheduledTransfers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OvernightOnlyScheduledTransfers.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <tuple>
#include <functional>
#include <optional>

namespace eez::daily {
struct OvernightOnlyScheduledTransfers {
    struct Trip{int u,v,departure,duration;};
    static std::optional<int> minimum(int n,const std::vector<Trip>& trips,int s,int t) {
        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);struct Ride{int to,dep,arr;};std::vector<std::vector<Ride>>g(n);
        for(auto [u,v,depart,duration]:trips){check(u>=0&&u<n&&v>=0&&v<n&&depart>=0&&depart<=24&&duration>0);int phase=(depart+6)%24;
            if(phase<=12&&duration<=12-phase)g[u].push_back({v,phase,phase+duration});}
        using Label=std::pair<int,int>;using State=std::tuple<int,int,int>;std::vector<std::optional<Label>>best(n);
        std::priority_queue<State,std::vector<State>,std::greater<State>>q;q.emplace(0,0,s);best[s]=Label{0,0};
        while(!q.empty()){auto [nights,clock,u]=q.top();q.pop();if(*best[u]!=Label{nights,clock})continue;if(u==t)return nights;
            for(auto [v,dep,arr]:g[u]){Label x{nights+(dep<clock),arr};if(!best[v]||x<*best[v]){best[v]=x;q.emplace(x.first,x.second,v);}}}
        return std::nullopt;
    }
};
} // namespace eez::daily
