#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrredundantPositiveRoadMetric.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IrredundantPositiveRoadMetric.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <tuple>

namespace eez::daily {
struct IrredundantPositiveRoadMetric {
    using U=std::uint64_t;struct Plan{std::vector<std::tuple<int,int,U>> edges;U total=0;};
    static std::optional<Plan> realize(const std::vector<std::vector<U>>&d){
        using namespace transport_detail;int n=size(d.size());for(auto&r:d)check(r.size()==d.size());
        for(int i=0;i<n;++i){if(d[i][i])return {};for(int j=0;j<i;++j)if(!d[i][j]||d[i][j]!=d[j][i])return {};}
        Plan a;for(int i=0;i<n;++i)for(int j=0;j<i;++j){auto w=d[i][j];bool split=false;for(int k=0;k<n;++k)if(k!=i&&k!=j&&d[i][k]<=w){
                U need=w-d[i][k];if(d[k][j]<need)return {};if(d[k][j]==need)split=true;}
            if(!split)a.edges.emplace_back(j,i,w);}
        for(auto [u,v,w]:a.edges){(void)u;(void)v;a.total=add(a.total,w);}
        return a;
    }
};
} // namespace eez::daily
