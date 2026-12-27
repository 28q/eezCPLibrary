#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BackwardTimeFlightArrivals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BackwardTimeFlightArrivals.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct BackwardTimeFlightArrivals {
    using Time=std::uint32_t;struct Flight{int from;Time depart;int to;Time arrive;};
    static std::vector<std::optional<Time>> earliest(std::span<const Time> lag,std::span<const Flight> flights,int s,Time start){
        using namespace transport_detail;int n=size(lag.size());check(0<=s&&s<n);std::vector<std::vector<Flight>>g(n);
        for(auto f:flights){check(0<=f.from&&f.from<n&&0<=f.to&&f.to<n);g[f.from].push_back(f);}for(auto&r:g)std::sort(r.begin(),r.end(),[](auto x,auto y){return x.depart<y.depart;});
        std::vector<std::optional<Time>> a(n);std::vector<U> ready(n,std::numeric_limits<U>::max());std::vector<int>q{s};ready[s]=start;a[s]=start;
        for(std::size_t i=0;i<q.size();++i){int u=q[i];auto&r=g[u];while(!r.empty()&&r.back().depart>=ready[u]){
                auto f=r.back();r.pop_back();int v=f.to;if(!a[v]||f.arrive<*a[v])a[v]=f.arrive;
                U threshold=U(f.arrive)+lag[v];if(threshold<ready[v]){ready[v]=threshold;q.push_back(v);}}}
        return a;
    }
};
} // namespace eez::daily
