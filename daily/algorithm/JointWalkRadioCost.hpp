#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointWalkRadioCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/JointWalkRadioCost.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::uint64_t joint_walk_radio_cost(std::span<const std::pair<std::int32_t,std::int32_t>> a,std::span<const std::pair<std::int32_t,std::int32_t>> b){
    using namespace transport_detail;check(!a.empty()&&!b.empty());if(a.size()<b.size())std::swap(a,b);constexpr U hi=std::numeric_limits<U>::max();
    std::vector<std::optional<U>> d(b.size());for(std::size_t i=0;i<a.size();++i){std::optional<U> diag;
        for(std::size_t j=0;j<b.size();++j){auto above=d[j];if(i==0&&j==0)d[j]=0;else {
            auto prev=above;auto take=[&](std::optional<U> x){if(x&&(!prev||*x<*prev))prev=x;};take(diag);if(j)take(d[j-1]);d[j].reset();
            auto sq=[](std::int32_t x,std::int32_t y){auto e=std::int64_t(x)-y;U abs=U(e<0?-e:e);return abs*abs;};
            U x=sq(a[i].first,b[j].first),y=sq(a[i].second,b[j].second);
            if(prev&&x<=hi-y&&*prev<=hi-x-y)d[j]=*prev+x+y;}
            diag=above;}}
    if(!d.back())throw std::overflow_error("joint walk cost");
    return *d.back();
}
} // namespace eez::daily
