#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuestHeightPairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t,std::size_t>> best_guest_height_pair(std::span<const std::int32_t> heights,std::span<const std::int32_t> guests){
    const auto n=heights.size();if(n%2!=1)throw std::invalid_argument("odd original group required");
    std::vector<std::int32_t> a(heights.begin(),heights.end());std::sort(a.begin(),a.end());
    std::vector<std::uint64_t> l(n/2+1),r(n/2+1);
    for(std::size_t i=0;i<n/2;++i)l[i+1]=l[i]+(std::int64_t(a[2*i+1])-a[2*i]);
    for(std::size_t i=n/2;i>0;--i)r[i-1]=r[i]+(std::int64_t(a[2*i])-a[2*i-1]);
    std::optional<std::pair<std::uint64_t,std::size_t>> best;
    for(std::size_t j=0;j<guests.size();++j){const auto p=std::size_t(std::lower_bound(a.begin(),a.end(),guests[j])-a.begin())/2;
        auto d=std::int64_t(a[2*p])-guests[j];std::uint64_t cost=l[p]+r[p]+(d<0?-d:d);
        if(!best || cost<best->first)best=std::pair{cost,j};}
    return best;
}
} // namespace eez::daily
