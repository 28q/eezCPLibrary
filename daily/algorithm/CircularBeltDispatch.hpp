#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBeltDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBeltDispatch.hpp.html
#include "detail/YardRanks.hpp"
namespace eez::daily {
struct CircularBeltPlan {std::uint64_t rotations=0;std::vector<int> turns;};
// A rotation advances the live front by one car in either direction; pop only at the front.
inline std::optional<CircularBeltPlan> circular_belt_dispatch(std::span<const int> p,std::span<const int> q){
    auto r=transport_detail::ranks(p,q);if(!r)return std::nullopt;
    const auto n=r->size();std::vector<int> bit(n+1),pos(n);
    for(std::size_t i=1;i<=n;++i){bit[i]=int(i&-i);pos[(*r)[i-1]]=static_cast<int>(i-1);}
    auto sum=[&](std::size_t i){int s=0;for(;i;i-=i&-i)s+=bit[i];return s;};
    int f=0;CircularBeltPlan ans;
    for(std::size_t j=0;j<n;++j){int k=sum(pos[j]);const int live=static_cast<int>(n-j);
        int cw=k-f;if(cw<0)cw+=live;int turn=cw<=live-cw?cw:cw-live;
        ans.rotations+=static_cast<std::uint64_t>(turn>=0?turn:-turn);ans.turns.push_back(turn);
        for(auto i=std::size_t(pos[j])+1;i<=n;i+=i&-i)--bit[i];
        f=k==live-1?0:k;
    }
    return ans;
}
}
