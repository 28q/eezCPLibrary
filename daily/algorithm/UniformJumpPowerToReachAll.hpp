#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformJumpPowerToReachAll.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformJumpPowerToReachAll.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct JumpPlatform{std::int32_t x,y;std::uint32_t power;};
inline std::pair<std::uint64_t,int> uniform_jump_power_to_reach_all(const std::vector<JumpPlatform>& a){
    using namespace transport_detail;int n=size(a.size());check(n>0);std::vector<std::vector<U>> need(n,std::vector<U>(n));U high=0;
    auto diff=[](std::int32_t a0,std::int32_t b0)->U{std::int64_t x=std::int64_t(a0)-b0;return U(x<0?-x:x);};
    for(int i=0;i<n;++i){check(a[i].power>0);for(int j=0;j<n;++j){U d=diff(a[i].x,a[j].x)+diff(a[i].y,a[j].y);
        need[i][j]=d/a[i].power+U(d%a[i].power!=0);high=std::max(high,need[i][j]);}}
    auto start=[&](U cap){std::vector<char> seen(n);
        auto visit=[&](int r){std::vector<int> q{r};seen[r]=1;for(std::size_t j=0;j<q.size();++j)for(int v=0;v<n;++v)
                    if(!seen[v] && need[q[j]][v]<=cap){seen[v]=1;q.push_back(v);}
            return size(q.size());};
        int root=0;for(int r=0;r<n;++r)if(!seen[r]){visit(r);root=r;}
        std::fill(seen.begin(),seen.end(),0);return visit(root)==n?root:-1;
    };
    U lo=0;while(lo<high){U mid=lo+(high-lo)/2;if(start(mid)>=0)high=mid;else lo=mid+1;}
    return {lo,start(lo)};
}
} // namespace eez::daily
