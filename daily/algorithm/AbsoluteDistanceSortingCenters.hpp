#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteDistanceSortingCenters.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteDistanceSortingCenters.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

namespace eez::daily {
// Choose one integer x in [lo,hi]; replace every p[i] by its distance from x.
inline std::optional<std::pair<std::int64_t,std::int64_t>> absolute_distance_sorting_centers(
        std::span<const int> p,std::int64_t lo,std::int64_t hi){
    for(std::size_t i=1;i<p.size();++i){
        const auto s=std::int64_t(p[i-1])+p[i];
        if(p[i-1]<p[i])hi=std::min(hi,s/2-std::int64_t(s%2<0));
        if(p[i-1]>p[i])lo=std::max(lo,s/2+std::int64_t(s%2>0));
    }
    if(lo>hi)return std::nullopt;
    return std::pair{lo,hi};
}
}  // namespace eez::daily
