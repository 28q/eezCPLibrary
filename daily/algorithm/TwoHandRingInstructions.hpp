#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHandRingInstructions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHandRingInstructions.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::uint64_t two_hand_ring_instructions(int n,int left,int right,const std::vector<std::pair<int,int>>& orders){
    using namespace transport_detail;check(n>=3&&left>=0&&left<n&&right>=0&&right<n&&left!=right);size(orders.size());
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>dp(n,hi),next(n,hi);dp[right]=0;int last_hand=0,last_pos=left;
    auto steps=[n](int a,int b,int dir){int x=dir==1?b-a:a-b;return x<0?x+n:x;};
    for(auto [hand,target]:orders){check((hand==0||hand==1)&&target>=0&&target<n);std::fill(next.begin(),next.end(),hi);
        for(int i=0;i<n;++i)if(dp[i]!=hi){int a=last_hand==hand?last_pos:i,b=last_hand==hand?i:last_pos;
            for(int dir:{1,-1}){int go=steps(a,target,dir),block=steps(a,b,dir),p=b;U extra=0;
                if(block<=go){p=dir==1?(target+1==n?0:target+1):(target?target-1:n-1);extra=U(go-block)+1;}
                next[p]=std::min(next[p],dp[i]+go+extra);}}
        dp.swap(next);last_hand=hand;last_pos=target;}
    return *std::min_element(dp.begin(),dp.end());
}
} // namespace eez::daily
