#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumForbiddenPairSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumForbiddenPairSum.hpp.html
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace eez::daily {
struct ForbiddenPairSumSelection{std::uint64_t sum=0;std::vector<std::pair<std::uint64_t,std::uint64_t>> ranges;};
inline ForbiddenPairSumSelection minimum_forbidden_pair_sum(std::uint32_t n,std::uint32_t t){
    using U=std::uint64_t;ForbiddenPairSumSelection a;auto push=[&](U lo,U count){if(!count)return;U hi=lo+count-1,x=count,y=lo+hi;if(x%2==0)x/=2;else y/=2;a.sum+=x*y;a.ranges.emplace_back(lo,hi);};
    auto small=t<=1?n:std::min(n,t/2);push(1,small);push(t,n-small);return a;
}
} // namespace eez::daily
