#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExponentialSkippedCheckpoints.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExponentialSkippedCheckpoints.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <cmath>
#include <utility>

namespace eez::daily {
inline long double exponential_skipped_checkpoints(const std::vector<std::pair<std::int32_t,std::int32_t>>&p){
    using namespace transport_detail;int n=size(p.size());if(n<2)return 0;U bound=0;
    for(int i=1;i<n;++i){auto dx=std::int64_t(p[i].first)-p[i-1].first,dy=std::int64_t(p[i].second)-p[i-1].second;bound+=U(dx<0?-dx:dx)+U(dy<0?-dy:dy);}
    int k=std::min(n-2,int(std::bit_width(bound)));auto width=std::size_t(k+1);
    if(std::size_t(n)>std::vector<long double>().max_size()/width)throw std::length_error("checkpoint states");
    constexpr auto hi=std::numeric_limits<long double>::infinity();std::vector<long double>dp(std::size_t(n)*width,hi);dp[0]=0;
    auto cell=[&](int i,int miss)->long double&{return dp[std::size_t(i)*width+miss];};
    for(int i=1;i<n;++i)for(int jump=0;jump<=k&&jump<i;++jump){int j=i-jump-1;
        long double dist=std::hypot(static_cast<long double>(p[i].first)-p[j].first,static_cast<long double>(p[i].second)-p[j].second);
        for(int miss=jump;miss<=k;++miss)cell(i,miss)=std::min(cell(i,miss),cell(j,miss-jump)+dist);}
    auto ans=cell(n-1,0);for(int miss=1;miss<=k;++miss)ans=std::min(ans,cell(n-1,miss)+std::ldexp(1.0L,miss-1));return ans;
}
} // namespace eez::daily
