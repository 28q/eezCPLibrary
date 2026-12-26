#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingTicketChance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingTicketChance.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DoublingTicketChance{long double probability=0;std::vector<std::uint64_t> starts;};
inline DoublingTicketChance doubling_ticket_chance(std::uint64_t n,std::uint64_t target){
    if(!n)throw std::invalid_argument("positive initial range");
    DoublingTicketChance a;std::uint64_t prev=0,k=std::max<std::uint64_t>(1,target);long double prob=1;
    for(;;){auto covered=k>n?0:n-k+1;auto more=covered-prev;a.starts.push_back(more);a.probability+=prob*(static_cast<long double>(more)/n);if(k==1)break;prev=covered;k=k/2+k%2;prob/=2;}return a;
}
} // namespace eez::daily
