#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImageGroupMedianPrize.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ImageGroupMedianPrize.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> image_group_median_prize(std::vector<std::int32_t>a,std::size_t m){
    if(a.size()>1000000)throw std::length_error("image count");
    if(!m)return a.empty()?std::optional<std::int64_t>(0):std::nullopt;
    if(m>a.size())return std::nullopt;
    std::sort(a.begin(),a.end());auto n=a.size()-m+1;std::int64_t s=std::int64_t(a[(n-1)/2])+a[n/2];
    for(auto i=n;i<a.size();++i)s+=2*std::int64_t(a[i]);
    return s;
}
} // namespace eez::daily
