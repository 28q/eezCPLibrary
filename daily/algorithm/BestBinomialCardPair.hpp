#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestBinomialCardPair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestBinomialCardPair.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::size_t,std::size_t>> best_binomial_card_pair(std::span<const std::uint32_t> cards){
    if(cards.size()<2)return std::nullopt;
    auto hi=std::size_t(std::max_element(cards.begin(),cards.end())-cards.begin()),pick=hi?0u:std::size_t(1);std::uint64_t best=std::numeric_limits<std::uint64_t>::max();
    for(std::size_t i=0;i<cards.size();++i)if(i!=hi){auto v=std::uint64_t(2)*cards[i],n=std::uint64_t(cards[hi]);auto d=v<n?n-v:v-n;if(d<best){best=d;pick=i;}}
    return std::pair{hi,pick};
}
} // namespace eez::daily
