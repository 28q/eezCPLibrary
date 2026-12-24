#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PlateauUnitGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PlateauUnitGrowth.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// Select a maximal equal-valued run and increment the entire run by one.
inline std::optional<std::uint64_t> plateau_unit_growth(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    std::uint64_t ans=0;
    for(std::size_t i=0;i<p.size();++i){
        if(p[i]>q[i])return std::nullopt;
        if(i && ((q[i-1]<q[i] && p[i-1]>=p[i]) ||
                 (q[i-1]>q[i] && p[i-1]<=p[i])))return std::nullopt;
        const auto d=(i==0 || q[i-1]!=q[i])?std::int64_t(q[i])-p[i]:
                         std::max<std::int64_t>(0,std::int64_t(p[i-1])-p[i]);
        if(ans>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(d))
            throw std::overflow_error("plateau move count");
        ans+=std::uint64_t(d);
    }
    return ans;
}
}  // namespace eez::daily
