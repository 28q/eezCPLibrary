#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullTankRefuelHops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FullTankRefuelHops.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>

namespace eez::daily {
struct TankRoad{int u,v;std::uint32_t liters;};
inline std::vector<std::vector<int>> full_tank_refuels(int n,std::span<const TankRoad>roads,std::uint32_t capacity){
    using namespace transport_detail;check(n>=0);U inf=U(capacity)+1;
    std::vector<std::vector<U>>d(n,std::vector<U>(n,inf));for(int u=0;u<n;++u)d[u][u]=0;
    for(auto [u,v,c]:roads){check(u>=0&&u<n&&v>=0&&v<n);d[u][v]=d[v][u]=std::min<U>(d[u][v],c);}
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]<inf)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
    std::vector<std::vector<int>>ans(n,std::vector<int>(n,-1));for(int s=0;s<n;++s){std::queue<int>q;q.push(s);auto& a=ans[s];a[s]=0;
        while(!q.empty()){int u=q.front();q.pop();for(int v=0;v<n;++v)if(a[v]==-1&&d[u][v]<inf){a[v]=a[u]+1;q.push(v);}}
        for(int& x:a)if(x>0)--x;}
    return ans;
}
} // namespace eez::daily
