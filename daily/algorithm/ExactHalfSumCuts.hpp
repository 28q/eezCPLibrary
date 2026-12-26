#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactHalfSumCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactHalfSumCuts.hpp.html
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
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct ExactHalfSumPlan{std::size_t moves=0;std::vector<std::uint8_t> per_item;};
inline ExactHalfSumPlan exact_half_sum_cuts(std::span<const std::uint32_t> input){
    using U=std::uint64_t;using V=std::pair<U,U>;constexpr U base=U(1)<<33;
    if(input.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("bag size");
    U sum=0;std::priority_queue<std::tuple<U,U,std::size_t>> heap;for(std::size_t i=0;i<input.size();++i){sum+=input[i];if(input[i])heap.emplace(input[i],0,i);}
    ExactHalfSumPlan plan{0,std::vector<std::uint8_t>(input.size())};V removed{},target{sum/2,(sum%2)*(base/2)};
    while(removed<target){auto [w,f,i]=heap.top();heap.pop();auto a=w/2,b=(w%2)*(base/2)+f/2;removed.first+=a;removed.second+=b;
        if(removed.second>=base){removed.second-=base;++removed.first;}heap.emplace(a,b,i);++plan.moves;++plan.per_item[i];}
    return plan;
}
} // namespace eez::daily
