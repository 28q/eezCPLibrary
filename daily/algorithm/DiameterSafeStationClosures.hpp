#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiameterSafeStationClosures.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiameterSafeStationClosures.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct ClosureRoad {int u,v;std::uint32_t length;};
inline std::uint32_t diameter_safe_station_closures(int n,const std::vector<ClosureRoad>& roads,std::uint64_t cap){
    using namespace transport_detail;check(n>=0);if(n>15)throw std::length_error("station closure subset limit");
    const U inf=std::numeric_limits<U>::max()/4;std::vector<std::vector<U>> base(n,std::vector<U>(n,inf));
    for(int i=0;i<n;++i)base[i][i]=0;
    for(auto[u,v,w]:roads){check(u>=0 && u<n && v>=0 && v<n);base[u][v]=base[v][u]=std::min(base[u][v],U(w));}
    std::uint32_t count=0;
    for(int mask=0;mask<(1<<n);++mask){std::vector<int> open;for(int i=0;i<n;++i)if(mask>>i&1)open.push_back(i);
        auto d=base;for(int k:open)for(int i:open)for(int j:open)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        bool valid=true;for(int i:open)for(int j:open)if(d[i][j]==inf || d[i][j]>cap)valid=false;
        count+=valid;
    }
    return count;
}
} // namespace eez::daily
