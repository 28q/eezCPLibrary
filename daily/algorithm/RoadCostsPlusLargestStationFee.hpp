#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadCostsPlusLargestStationFee.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadCostsPlusLargestStationFee.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
struct RoadCostsPlusLargestStationFee {
    struct Road{int u,v;std::uint32_t cost;};
    static std::vector<std::vector<std::int64_t>> costs(const std::vector<std::uint32_t>& fee,const std::vector<Road>& e) {
        using namespace transport_detail;using I=std::int64_t;int n=size(fee.size());std::vector<std::vector<I>>d(n,std::vector<I>(n,-1)),ans=d;
        for(int i=0;i<n;++i){d[i][i]=0;ans[i][i]=fee[i];}for(auto[u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(d[u][v]<0||w<d[u][v])d[u][v]=d[v][u]=w;}
        std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int a,int b){return fee[a]<fee[b];});
        for(int h:order){for(int i=0;i<n;++i)if(d[i][h]>=0)for(int j=0;j<n;++j)if(d[h][j]>=0){
                    U z=U(d[i][h])+U(d[h][j]);if(z<=U(std::numeric_limits<I>::max())&&(d[i][j]<0||z<U(d[i][j])))d[i][j]=I(z);}
            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto w=std::max({fee[i],fee[j],fee[h]});U val=U(d[i][j])+w;
                    if(val<=U(std::numeric_limits<I>::max())&&(ans[i][j]<0||val<U(ans[i][j])))ans[i][j]=I(val);}}
        return ans;
    }
};
} // namespace eez::daily
