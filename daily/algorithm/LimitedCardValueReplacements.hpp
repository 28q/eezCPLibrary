#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LimitedCardValueReplacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LimitedCardValueReplacements.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CardReplacementResult{std::uint64_t sum=0;std::vector<std::uint32_t> final_values;};
inline CardReplacementResult limited_card_value_replacements(std::span<const std::uint32_t> cards,std::vector<std::pair<std::uint32_t,std::uint32_t>> offers){
    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("card count");
    std::vector<std::size_t> ids(cards.size());std::iota(ids.begin(),ids.end(),std::size_t(0));
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return cards[i]<cards[j];});std::sort(offers.begin(),offers.end(),[](auto x,auto y){return x.second>y.second;});
    CardReplacementResult out{0,{cards.begin(),cards.end()}};std::size_t k=0;
    for(auto [count,value]:offers){if(k==ids.size()||cards[ids[k]]>=value)break;while(count&&k<ids.size()&&cards[ids[k]]<value){out.final_values[ids[k++]]=value;--count;}}
    out.sum=std::accumulate(out.final_values.begin(),out.final_values.end(),std::uint64_t(0));return out;
}
} // namespace eez::daily
