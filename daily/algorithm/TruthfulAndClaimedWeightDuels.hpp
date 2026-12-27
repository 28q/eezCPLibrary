#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TruthfulAndClaimedWeightDuels.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WeightDuelScores{std::size_t truthful,claimed;};
inline WeightDuelScores weight_duel_scores(std::vector<std::int64_t> first,std::vector<std::int64_t> second){
    if(first.size()!=second.size())throw std::invalid_argument("equal sizes");
    std::sort(first.begin(),first.end());std::sort(second.begin(),second.end());
    if(std::adjacent_find(first.begin(),first.end())!=first.end()||std::adjacent_find(second.begin(),second.end())!=second.end())throw std::invalid_argument("distinct weights");
    for(std::size_t i=0,j=0;i<first.size()&&j<second.size();){if(first[i]==second[j])throw std::invalid_argument("distinct weights");if(first[i]<second[j])++i;else ++j;}
    auto wins=[](auto const&a,auto const&b){std::size_t j=0;for(auto x:a)if(j<b.size()&&x>b[j])++j;return j;};
    return {first.size()-wins(second,first),wins(first,second)};
}
} // namespace eez::daily
