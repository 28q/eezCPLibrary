#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedCheckoutLanes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedCheckoutLanes.hpp.html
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
struct CheckoutLane{std::uint32_t capacity,per_item,setup;};
inline std::optional<std::uint64_t> earliest_capped_checkout(std::span<const CheckoutLane> lanes,std::size_t r,std::uint64_t goal){
    using U=std::uint64_t;U hi=0;for(auto x:lanes){if(!x.per_item)throw std::invalid_argument("positive processing time");hi=std::max(hi,U(x.setup)+U(x.capacity)*x.per_item);}if(!goal)return 0;
    r=std::min(r,lanes.size());auto enough=[&](U time){std::vector<U> capacity;capacity.reserve(lanes.size());for(auto x:lanes)capacity.push_back(time<x.setup?0:std::min<U>(x.capacity,(time-x.setup)/x.per_item));
        std::sort(capacity.rbegin(),capacity.rend());U need=goal;for(std::size_t i=0;i<r;++i){if(capacity[i]>=need)return true;need-=capacity[i];}return false;};
    if(!enough(hi))return std::nullopt;
    U lo=0;while(lo<hi){U m=lo+(hi-lo)/2;if(enough(m))hi=m;else lo=m+1;}return lo;
}
} // namespace eez::daily
