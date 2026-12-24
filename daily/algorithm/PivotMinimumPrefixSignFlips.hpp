#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotMinimumPrefixSignFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotMinimumPrefixSignFlips.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Flip signs at selected points so prefix length k has minimum sum among prefix lengths 0..n.
inline std::optional<std::vector<std::size_t>> pivot_minimum_prefix_sign_flips(std::span<const int> p,std::size_t k){
    if(k>p.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("prefix length");
    using Pair=std::pair<std::int64_t,std::size_t>;
    std::priority_queue<Pair> heap;std::int64_t s=0;std::vector<std::size_t> out;
    for(auto j=k;j>0;){--j;s+=p[j];if(p[j]>0)heap.emplace(p[j],j);
        if(s>0){const auto [v,i]=heap.top();heap.pop();s-=2*v;out.push_back(i);}}
    heap={};s=0;
    for(auto j=k;j<p.size();++j){s+=p[j];if(p[j]<0)heap.emplace(-std::int64_t(p[j]),j);
        if(s<0){const auto [v,i]=heap.top();heap.pop();s+=2*v;out.push_back(i);}}
    return out;
}
}  // namespace eez::daily
