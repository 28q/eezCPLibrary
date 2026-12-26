#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeRoadWeightAdjustments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeRoadWeightAdjustments.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <functional>
#include <optional>
#include <queue>
#include <tuple>
#include <utility>

namespace eez::daily {
struct ExtremeFareRoad{int a,b;std::uint32_t weight;};
inline std::vector<std::optional<std::uint64_t>> extreme_road_weight_adjustments(int n,const std::vector<ExtremeFareRoad>&road,int s){
    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:road){
        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,4>>d(n,{hi,hi,hi,hi});using S=std::tuple<U,int,int>;
    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);while(!q.empty()){
        auto[x,v,mask]=q.top();q.pop();if(x!=d[v][mask])continue;
        for(auto[w,fee]:g[v])for(int use=0;use<4;++use)if(!(mask&use)){U extra=U(fee)*(1-(use&1)+((use>>1)&1));auto&curr=d[w][mask|use];
            if(extra<=hi-x&&x+extra<curr){curr=x+extra;q.emplace(curr,w,mask|use);}}}
    std::vector<std::optional<U>>r(n);for(int i=0;i<n;++i)if(d[i][3]!=hi)r[i]=d[i][3];
    r[s]=0;return r;
}
} // namespace eez::daily
