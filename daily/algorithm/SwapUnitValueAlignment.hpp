#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwapUnitValueAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapUnitValueAlignment.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SwapValueAlignmentAnswer{std::int64_t cost;std::vector<std::size_t> source_for_target;};
// Adjacent swaps cost y; changing one integer by +/-1 costs x. Both are nonnegative.
// Return the original identities in target order; bubble them stably, then edit values.
inline std::optional<SwapValueAlignmentAnswer> swap_unit_value_alignment(
        std::span<const int> p,std::span<const int> q,int unit_price,int swap_price){
    if(p.size()!=q.size() || unit_price<0 || swap_price<0)return std::nullopt;
    const auto n=p.size();if(n>20)throw std::length_error("subset alignment supports at most 20 positions");
    const std::size_t states=std::size_t(1)<<n;
    constexpr auto inf=std::numeric_limits<std::uint64_t>::max();
    std::vector<std::uint64_t> d(states,inf);std::vector<unsigned char> which(states);d[0]=0;
    for(std::size_t mask=0;mask<states-1;++mask){
        const auto j=std::popcount(mask);
        for(std::size_t i=0;i<n;++i){
            const auto bit=std::size_t(1)<<i;if(mask&bit)continue;
            const auto delta=std::int64_t(q[j])-p[i];const auto a=std::uint64_t(delta<0?-delta:delta)*std::uint64_t(unit_price);
            const auto b=(i-std::size_t(std::popcount(mask&(bit-1))))*std::uint64_t(swap_price);
            if(d[mask]==inf || d[mask]>=inf-a-b)continue;
            const std::size_t next=mask|bit; const std::uint64_t c=d[mask]+a+b;
            if(c<d[next]){d[next]=c;which[next]=static_cast<unsigned char>(i);}
        }
    }
    if(d.back()>std::uint64_t(std::numeric_limits<std::int64_t>::max()))throw std::overflow_error("minimum alignment cost");
    SwapValueAlignmentAnswer a{std::int64_t(d.back()),{}};for(std::size_t mask=states-1;mask;){
        const auto i=which[mask];a.source_for_target.push_back(i);mask^=std::size_t(1)<<i;
    }
    std::reverse(a.source_for_target.begin(),a.source_for_target.end());return a;
}
}  // namespace eez::daily
