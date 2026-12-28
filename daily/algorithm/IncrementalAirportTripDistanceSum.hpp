#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementalAirportTripDistanceSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementalAirportTripDistanceSum.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
class IncrementalAirportTripDistanceSum {
    using U=std::uint64_t;static constexpr U inf=std::numeric_limits<U>::max();int n;U fare;std::vector<std::vector<U>> d;
    void arc(int a,int b,U w){if(d[a][b]<=w)return;
        for(int i=0;i<=n;++i)if(d[i][a]<=inf-w)for(int j=0;j<=n;++j)
            if(d[b][j]<=inf-w-d[i][a])d[i][j]=std::min(d[i][j],d[i][a]+w+d[b][j]);}
    void vertex(int v)const{transport_detail::check(v>=0&&v<n);}
public:
    struct Road{int u,v;std::uint32_t cost;};
    IncrementalAirportTripDistanceSum(int cities,const std::vector<Road>& roads,const std::vector<int>& airports,std::uint32_t flight)
        :n(cities),fare(flight){transport_detail::check(n>=0&&n<std::numeric_limits<int>::max());d.assign(n+1,std::vector<U>(n+1,inf));
        for(int i=0;i<=n;++i)d[i][i]=0;
        for(auto[u,v,w]:roads){vertex(u);vertex(v);d[u][v]=d[v][u]=std::min(d[u][v],U(w));}
        for(int v:airports){vertex(v);d[v][n]=fare;d[n][v]=0;}
        for(int k=0;k<=n;++k)for(int i=0;i<=n;++i)if(d[i][k]!=inf)for(int j=0;j<=n;++j)if(d[k][j]<=inf-d[i][k])d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);}
    void road(int u,int v,std::uint32_t w){vertex(u);vertex(v);arc(u,v,w);arc(v,u,w);}
    void airport(int v){vertex(v);arc(v,n,fare);arc(n,v,0);}
    U sum()const{U total=0;for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]!=inf)total=transport_detail::add(total,d[i][j]);return total;}
};
} // namespace eez::daily
