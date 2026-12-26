#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularEntrancePlacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularEntrancePlacement.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
inline std::uint64_t circular_entrance_distance(std::span<const std::uint32_t>a,int k){
    using namespace transport_detail;int n=size(a.size());if(!n){check(k==0);return 0;}check(k>=1&&k<=n);if(k==n)return 0;
    constexpr U hi=std::numeric_limits<U>::max();std::optional<U>best;
    for(int first=0;first<n;++first){std::vector<std::optional<U>> dp(std::size_t(n)+1),next(dp.size());dp[0]=0;
        for(int h=0;h<k;++h){std::fill(next.begin(),next.end(),std::nullopt);
            for(int begin=h;begin<n;++begin)if(dp[begin]){U cost=0;for(int j=begin;j<n;++j){
                U addend=U(j-begin)*a[(std::size_t(first)+j)%n];if(cost>hi-addend)break;cost+=addend;
                if(*dp[begin]>hi-cost)break;
                U x=*dp[begin]+cost;auto& v=next[j+1];if(!v||x<*v)v=x;}}
            dp.swap(next);}
        if(dp.back()&&(!best||*dp.back()<*best))best=dp.back();}
    if(!best)throw std::overflow_error("circular entrance total distance");
    return *best;
}
} // namespace eez::daily
