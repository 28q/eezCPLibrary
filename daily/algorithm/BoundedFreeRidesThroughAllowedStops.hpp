#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct BoundedFreeRidesThroughAllowedStops {
    struct Road{int u,v;std::uint32_t length;};
    static std::optional<std::uint64_t> minimum(const std::vector<int>& through,const std::vector<Road>& roads,int s,int t,std::uint64_t range,int tickets) {
        using namespace transport_detail;int n=size(through.size());bits(through);check(s>=0&&s<n&&t>=0&&t<n&&tickets>=0);
        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::vector<U>>paid(n,std::vector<U>(n,inf));for(int i=0;i<n;++i)paid[i][i]=0;
        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);paid[u][v]=paid[v][u]=std::min(paid[u][v],U(w));}auto single=paid;
        auto step=[&](auto& d,int k){for(int i=0;i<n;++i)if(d[i][k]!=inf)for(int j=0;j<n;++j)if(d[k][j]!=inf)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);};
        for(int v=0;v<n;++v){step(paid,v);if(through[v])step(single,v);}auto d=paid[s];
        for(int k=0;k<std::min(n-1,tickets);++k){auto jumped=d;for(int i=0;i<n;++i)for(int j=0;j<n;++j)
                if(single[i][j]!=inf&&single[i][j]<=range)jumped[j]=std::min(jumped[j],d[i]);
            auto next=jumped;for(int i=0;i<n;++i)if(jumped[i]!=inf)for(int j=0;j<n;++j)if(paid[i][j]!=inf)next[j]=std::min(next[j],jumped[i]+paid[i][j]);
            if(next==d)break;
            d.swap(next);}
        if(d[t]==inf)return std::nullopt;
        return d[t];
    }
};
} // namespace eez::daily
