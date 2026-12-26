#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CopyOrDecrementSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CopyOrDecrementSum.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t minimum_copy_decrement_sum(std::span<const std::uint32_t> values,std::uint64_t ceiling){
    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many values");
    std::vector<std::uint32_t> a(values.begin(),values.end());std::uint64_t sum=0;
    for(auto x:a)sum+=x;
    if(sum<=ceiling)return 0;
    std::sort(a.begin(),a.end());
    std::uint64_t best=sum-ceiling,base=sum;
    for(std::size_t j=1;j<a.size();++j){
        base-=a[a.size()-j]-a.front();
        const auto gap=base>ceiling?base-ceiling:0, count=std::uint64_t(j)+1;
        best=std::min(best,j+gap/count+(gap%count!=0));
    }
    return best;
}
} // namespace eez::daily
