#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetCreditRoulette.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetCreditRoulette.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TargetCreditWheel{std::uint32_t price;std::vector<std::uint32_t> outcomes;};
struct TargetCreditPlan{std::vector<long double> cost;std::vector<std::optional<std::size_t>> wheel;};
inline std::optional<TargetCreditPlan> target_credit_roulette(std::span<const TargetCreditWheel> wheels,std::uint32_t target){
    bool works=false;for(auto const&w:wheels){if(!w.price||w.outcomes.empty())throw std::invalid_argument("positive price and nonempty outcomes");for(auto g:w.outcomes)works|=g!=0;}
    if(target&&!works)return std::nullopt;
    if(std::uint64_t(target)+1>std::numeric_limits<std::size_t>::max())throw std::length_error("target");
    auto len=std::size_t(target)+1;TargetCreditPlan out{std::vector<long double>(len),std::vector<std::optional<std::size_t>>(len)};
    for(std::size_t r=1;r<len;++r){long double best=std::numeric_limits<long double>::infinity();
        for(std::size_t i=0;i<wheels.size();++i){auto const&w=wheels[i];auto sum=static_cast<long double>(w.price)*w.outcomes.size();std::size_t positive=0;
            for(auto g:w.outcomes)if(g){++positive;sum+=out.cost[r>g?r-g:0];}
            if(positive && sum/positive<best){best=sum/positive;out.wheel[r]=i;}}
        out.cost[r]=best;}
    return out;
}
} // namespace eez::daily
