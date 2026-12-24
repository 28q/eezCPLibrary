#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginalStockHeapRetreat.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginalStockHeapRetreat.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct OriginalHeapRetreat{std::int64_t floor;std::vector<int> sends;};
// In ORIGINAL index order, give 3 stones for sending 1 one step left and 2 two steps left.
// Received stones cannot be re-sent: x[i] <= floor(p[i]/3).
inline std::optional<OriginalHeapRetreat> original_stock_heap_retreat(std::span<const int> p){
    if(p.empty())return std::nullopt;
    for(int x:p)if(x<0)return std::nullopt;
    auto try_goal=[&](std::int64_t goal,std::vector<int>& send){
        send.assign(p.size(),0);std::int64_t near=0,far=0;
        for(auto j=p.size();j>0;){
            --j;const auto have=p[j]+near+2*far;if(have<goal)return false;
            const int c=j>=2?int(std::min<std::int64_t>(p[j]/3,(have-goal)/3)):0;
            send[j]=c;far=near;near=c;
        }return true;
    };
    std::int64_t lo=0,hi=*std::max_element(p.begin(),p.end());std::vector<int> send;
    while(lo<hi){const auto mid=lo+(hi-lo+1)/2;if(try_goal(mid,send))lo=mid;else hi=mid-1;}
    try_goal(lo,send);return OriginalHeapRetreat{lo,send};
}
}  // namespace eez::daily
