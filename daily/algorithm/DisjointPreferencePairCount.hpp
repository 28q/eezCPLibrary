#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPreferencePairCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPreferencePairCount.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::uint64_t disjoint_five_preference_pairs(std::span<const std::array<std::uint32_t,5>> lists){
    if(lists.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many participants");
    using A=std::array<std::uint32_t,5>;std::map<std::pair<unsigned,A>,std::uint32_t> counts;std::uint64_t answer=0;
    for(std::size_t i=0;i<lists.size();++i){auto v=lists[i];std::sort(v.begin(),v.end());
        if(std::adjacent_find(v.begin(),v.end())!=v.end())throw std::invalid_argument("five distinct labels required");
        std::int64_t compatible=0;
        for(unsigned mask=1;mask<32;++mask){A key{};unsigned k=0;for(unsigned j=0;j<5;++j)if(mask>>j&1U)key[k++]=v[j];
            auto& c=counts[{k,key}];compatible+=k%2?std::int64_t(c):-std::int64_t(c);++c;}
        answer+=i-static_cast<std::size_t>(compatible);
    }return answer;
}
} // namespace eez::daily
