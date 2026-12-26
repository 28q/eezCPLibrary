#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalAgreeingDice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalAgreeingDice.hpp.html
#include "../math/RationalCompare.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AgreeingDice{std::size_t i,j;std::uint64_t numerator,denominator;};
inline std::optional<AgreeingDice> best_agreeing_dice(const std::vector<std::vector<std::int32_t>>& dice){
    using U=std::uint64_t;std::vector<std::map<std::int32_t,std::uint32_t>> freq(dice.size());
    for(std::size_t i=0;i<dice.size();++i){if(dice[i].empty() || dice[i].size()>std::size_t(std::numeric_limits<std::int32_t>::max()))throw std::invalid_argument("die face count");for(auto x:dice[i])++freq[i][x];}
    std::optional<AgreeingDice> best;
    for(std::size_t i=0;i<dice.size();++i)for(std::size_t j=i+1;j<dice.size();++j){
        auto x=i,y=j;if(freq[x].size()>freq[y].size())std::swap(x,y);U ways=0;
        for(auto [label,n]:freq[x]){auto p=freq[y].find(label);if(p!=freq[y].end())ways+=U(n)*p->second;}
        U total=U(dice[i].size())*dice[j].size();
        if(!best || rational_compare(std::int64_t(ways),std::int64_t(total),std::int64_t(best->numerator),std::int64_t(best->denominator))>0){auto g=std::gcd(ways,total);best=AgreeingDice{i,j,ways/g,total/g};}
    }
    return best;
}
} // namespace eez::daily
