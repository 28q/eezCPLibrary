#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedZigzagDecrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedZigzagDecrements.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WeightedZigzagPlan{std::uint64_t cost;std::vector<std::int64_t> result;};
// One unit decrease at site i costs price[i]. Require alternating strict inequalities.
inline std::optional<WeightedZigzagPlan> weighted_zigzag_decrements(
        std::span<const int> p,std::span<const std::uint32_t> price){
    if(p.size()!=price.size())return std::nullopt;
    std::optional<WeightedZigzagPlan> ans;
    for(int parity=0;parity<2;++parity){
        WeightedZigzagPlan trial{0,std::vector<std::int64_t>(p.begin(),p.end())};bool overflow=false;
        for(std::size_t i=std::size_t(parity);i<p.size();i+=2){
            auto&v=trial.result[i];
            if(i)v=std::min(v,std::int64_t(p[i-1])-1);
            if(i+1<p.size())v=std::min(v,std::int64_t(p[i+1])-1);
            const auto c=std::uint64_t(std::int64_t(p[i])-v)*price[i];
            if(trial.cost>std::numeric_limits<std::uint64_t>::max()-c){overflow=true;break;}
            trial.cost+=c;
        }
        if(!overflow && (!ans || trial.cost<ans->cost))ans=std::move(trial);
    }
    if(!ans)throw std::overflow_error("zigzag price");
    return ans;
}
}  // namespace eez::daily
