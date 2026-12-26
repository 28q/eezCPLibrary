#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRuleCardDuel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRuleCardDuel.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SignedDuelPlan{std::size_t wins;std::vector<std::size_t> cards;};
inline SignedDuelPlan high_low_card_duels(std::span<const std::int32_t> high,std::span<const std::int32_t> low,std::span<const std::int32_t> hand){
    const auto n=hand.size();if(high.size()>n || low.size()!=n-high.size())throw std::invalid_argument("round count");
    std::vector<std::size_t> ids(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return hand[i]<hand[j];});SignedDuelPlan p{0,std::vector<std::size_t>(n,n)};
    auto phase=[&](auto foes,std::vector<std::size_t> deck,std::size_t off,bool higher){
        std::vector<std::size_t> ord(foes.size());std::iota(ord.begin(),ord.end(),std::size_t{0});
        std::sort(ord.begin(),ord.end(),[&](auto i,auto j){return higher?foes[i]<foes[j]:foes[i]>foes[j];});if(!higher)std::reverse(deck.begin(),deck.end());
        std::size_t next=0;std::vector<std::size_t> spare;
        for(auto i:ord){while(next<deck.size() && !(higher?hand[deck[next]]>foes[i]:hand[deck[next]]<foes[i]))spare.push_back(deck[next++]);
            if(next<deck.size()){p.cards[off+i]=deck[next++];++p.wins;}}
        for(auto i:ord)if(p.cards[off+i]==n){p.cards[off+i]=spare.back();spare.pop_back();}
    };
    phase(high,std::vector<std::size_t>(ids.begin()+low.size(),ids.end()),0,true);
    phase(low,std::vector<std::size_t>(ids.begin(),ids.begin()+low.size()),high.size(),false);
    return p;
}
} // namespace eez::daily
