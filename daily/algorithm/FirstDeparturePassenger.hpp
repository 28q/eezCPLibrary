#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstDeparturePassenger.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstDeparturePassenger.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <utility>

namespace eez::daily {
struct PassengerTrip { int from,to; std::int64_t depart,arrive; };
struct PassengerObservation { int station=-1,trip=-1; };
class FirstDeparturePassenger {
    std::vector<PassengerTrip> rides;
    std::vector<std::vector<std::pair<std::int64_t,int>>> out;
    std::vector<std::vector<int>> jump;
    int first(int v,std::int64_t t) const {
        auto it=std::lower_bound(out[v].begin(),out[v].end(),std::pair{t,-1});
        return it==out[v].end()?-1:it->second;
    }
public:
    FirstDeparturePassenger(int n,std::span<const PassengerTrip> input):rides(input.begin(),input.end()) {
        using namespace transport_detail;
        check(n>=0); out.resize(n); const int m=size(rides.size());
        for(int i=0;i<m;++i) {
            auto [u,v,s,e]=rides[i]; check(0<=u && u<n && 0<=v && v<n && s<e);
            out[u].emplace_back(s,i);
        }
        for(auto& a:out) std::sort(a.begin(),a.end());
        for(int k=0;k<static_cast<int>(std::bit_width(static_cast<unsigned>(m)));++k) {
            std::vector<int> level(m,-1);
            for(int i=0;i<m;++i) {
                if(k==0) level[i]=first(rides[i].to,rides[i].arrive);
                else if(int j=jump.back()[i];j>=0) level[i]=jump.back()[j];
            }
            jump.push_back(std::move(level));
        }
    }
    PassengerObservation observe(int v,std::int64_t start,std::int64_t at) const {
        transport_detail::check(v>=0 && static_cast<std::size_t>(v)<out.size() && start<=at);
        int id=first(v,start);
        if(id<0 || rides[id].depart>=at) return {v,-1};
        for(auto it=jump.rbegin();it!=jump.rend();++it) {
            int j=(*it)[id]; if(j>=0 && rides[j].depart<at) id=j;
        }
        return rides[id].arrive>=at?PassengerObservation{-1,id}:PassengerObservation{rides[id].to,-1};
    }
};
} // namespace eez::daily
