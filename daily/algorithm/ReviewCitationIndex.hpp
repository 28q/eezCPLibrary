#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewCitationIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewCitationIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t maximum_review_h_index(std::span<const std::uint32_t> citations,std::uint32_t k,std::uint32_t l){
    if(citations.size()>=UINT32_MAX)throw std::length_error("too many papers");
    std::vector<std::uint32_t> c(citations.begin(),citations.end());std::sort(c.begin(),c.end(),std::greater<>{});
    std::uint32_t lo=0,hi=static_cast<std::uint32_t>(c.size());
    const auto quota=std::uint64_t(k)*l;
    while(lo<hi){
        auto h=lo+(hi-lo+1)/2;std::uint64_t total=0;bool ok=true;
        for(std::uint32_t i=0;i<h;++i)if(c[i]<h){auto d=h-c[i];total+=d;if(d>k||total>quota){ok=false;break;}}
        if(ok)lo=h;else hi=h-1;
    }return lo;
}
} // namespace eez::daily
