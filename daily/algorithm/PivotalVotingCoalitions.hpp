#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotalVotingCoalitions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotalVotingCoalitions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> pivotal_voting_coalitions(std::span<const std::uint32_t> weights,std::uint32_t quota){
    using U=std::uint64_t;if(weights.size()>60)throw std::length_error("at most 60 blocs");std::vector<U> out(weights.size());U sum=0;for(auto x:weights)sum+=x;
    if(!quota||sum<quota)return out;
    std::vector<U> all(quota);all[0]=1;for(auto x:weights){for(std::size_t s=all.size();s-->x;)all[s]+=all[s-x];}
    std::vector<U> without(quota);for(std::size_t i=0;i<weights.size();++i){auto w=weights[i];if(!w)continue;for(std::size_t s=0;s<quota;++s){without[s]=all[s]-(s>=w?without[s-w]:0);if(U(s)+w>=quota)out[i]+=without[s];}}
    return out;
}
} // namespace eez::daily
