#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableGapBridges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StableGapBridges.hpp.html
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
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct StableGapBridges{std::size_t groups;std::vector<std::tuple<std::int64_t,std::int64_t,std::uint64_t>> bridged;};
inline StableGapBridges stable_gap_bridges(std::span<const std::int64_t> values,std::uint64_t d,std::uint64_t k){
    if(!d)throw std::invalid_argument("positive neighbor bound");
    std::vector<std::int64_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::pair<std::uint64_t,std::size_t>> cost;
    for(std::size_t i=1;i<a.size();++i){auto g=std::uint64_t(a[i])-std::uint64_t(a[i-1]);if(g>d)cost.emplace_back((g-1)/d,i);}
    StableGapBridges out{cost.size()+(!a.empty()),{}};std::sort(cost.begin(),cost.end());for(auto [c,i]:cost){if(c>k)break;k-=c;--out.groups;out.bridged.emplace_back(a[i-1],a[i],c);}return out;
}
} // namespace eez::daily
