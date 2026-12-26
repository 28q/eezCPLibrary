#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SafeLandingDiceRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SafeLandingDiceRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
inline std::optional<std::vector<int>> safe_landing_dice_route(std::span<const int> safe,int max_step){
    using namespace transport_detail;int n=size(safe.size());check(n>0&&max_step>0);bits(safe);if(!safe.front()||!safe.back())return {};
    std::vector<int>jumps;int cur=n-1;
    while(cur){int p=std::max(0,cur-max_step);while(p<cur&&!safe[p])++p;
        if(p==cur)return {};
        jumps.push_back(cur-p);cur=p;}
    std::reverse(jumps.begin(),jumps.end());return jumps;
}
} // namespace eez::daily
