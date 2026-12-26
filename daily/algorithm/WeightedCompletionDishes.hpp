#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedCompletionDishes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedCompletionDishes.hpp.html
#include <algorithm>
#include <array>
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
struct CompletionDishes{std::uint64_t score=0;std::vector<std::size_t> order;};
inline CompletionDishes weighted_completion_dishes(std::span<const std::int32_t> values){
    using U=std::uint64_t;if(values.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("dish count");std::vector<std::size_t> p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));
    std::sort(p.begin(),p.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});
    CompletionDishes out;std::int64_t pref=0;for(auto i:p){pref+=values[i];if(pref<=0)break;if(U(pref)>std::numeric_limits<U>::max()-out.score)throw std::overflow_error("dish score");out.score+=U(pref);out.order.push_back(i);}
    std::reverse(out.order.begin(),out.order.end());return out;
}
} // namespace eez::daily
