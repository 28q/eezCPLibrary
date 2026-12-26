#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedDiameterGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedDiameterGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> bounded_width_groups(std::span<const std::int32_t> values,std::uint32_t k){
    std::vector<std::size_t> order(values.size()),owner(values.size());std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto i,auto j){return values[i]<values[j];});if(order.empty())return owner;
    std::size_t group=0;auto low=values[order.front()];for(auto i:order){if(std::int64_t(values[i])-low>k){++group;low=values[i];}owner[i]=group;}
    return owner;
}
} // namespace eez::daily
