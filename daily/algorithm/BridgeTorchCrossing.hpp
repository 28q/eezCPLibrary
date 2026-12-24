#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BridgeTorchCrossing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BridgeTorchCrossing.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>
namespace eez::daily {
struct BridgeTorchPlan {std::uint64_t time=0;std::vector<std::pair<int,int>> crossings;};
// At most two cross with the torch; the crossing takes the slower person's time.
inline BridgeTorchPlan bridge_torch_crossing(std::span<const std::uint32_t> times){
    using U=std::uint64_t;int n=transport_detail::size(times.size());
    std::vector<std::pair<U,int>> a;for(int i=0;i<n;++i)a.emplace_back(times[i],i);std::sort(a.begin(),a.end());
    BridgeTorchPlan ans;auto cross=[&](int x,int y){ans.time+=std::max(a[x].first,a[y].first);ans.crossings.emplace_back(a[x].second,a[y].second);};
    while(n>=4){
        int c=n-2,d=n-1;
        if(2*a[1].first<=a[0].first+a[c].first){cross(0,1);cross(0,0);cross(c,d);cross(1,1);}
        else {cross(0,d);cross(0,0);cross(0,c);cross(0,0);}
        n-=2;
    }
    if(n==3){cross(0,2);cross(0,0);cross(0,1);}
    if(n==2)cross(0,1);
    if(n==1)cross(0,0);
    return ans;
}
}
