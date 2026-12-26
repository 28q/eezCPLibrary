#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrizeMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrizeMaximum.hpp.html
#include "detail/BagProbabilityRounding.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<long double> expected_best_prize(std::span<const std::pair<std::int32_t,std::uint32_t>> prizes,std::uint64_t draws){
    using U=std::uint64_t;if(!draws)throw std::invalid_argument("positive draws");std::map<std::int32_t,U> mass;U total=0;for(auto [v,w]:prizes)if(w){if(w>std::numeric_limits<U>::max()-total)throw std::overflow_error("total weight");total+=w;mass[v]+=w;}
    if(mass.empty())return std::nullopt;
    auto it=mass.begin();auto old=it->first;long double ans=old;U lower=it->second;for(++it;it!=mass.end();++it){auto [value,w]=*it;
        auto logp=lower<total-lower?std::log(static_cast<long double>(lower)/total):std::log1p(-static_cast<long double>(total-lower)/total);
        ans+=(std::int64_t(value)-old)*(-std::expm1(static_cast<long double>(draws)*logp));lower+=w;old=value;}return ans;
}
inline std::optional<std::int64_t> exact_best_prize_millionths(std::span<const std::pair<std::int32_t,std::uint32_t>> prizes,std::uint32_t draws){
    using namespace bag_probability_detail;using U=std::uint64_t;if(!draws||draws>256)throw std::invalid_argument("exact draws in 1..256");
    std::map<std::int32_t,U> mass;U total=0;for(auto [v,w]:prizes)if(w){if(w>std::numeric_limits<U>::max()-total)throw std::overflow_error("total weight");total+=w;mass[v]+=w;}
    if(mass.size()>4096)throw std::length_error("exact support");
    if(mass.empty())return std::nullopt;
    U prefix=0;Big prev,numerator;for(auto [value,w]:mass){prefix+=w;auto next=power(integer(prefix),draws);
        numerator=numerator+(next-prev)*Big(std::to_string(value));prev=std::move(next);}
    return millionths(numerator,prev,U(1)<<31);
}
} // namespace eez::daily
