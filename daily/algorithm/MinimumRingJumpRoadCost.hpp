#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumRingJumpRoadCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumRingJumpRoadCost.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <optional>
#include <utility>

namespace eez::daily {
struct RingRoadPlan{std::uint64_t cost;std::vector<std::uint32_t> counts;};
inline std::optional<RingRoadPlan> minimum_ring_jump_road_cost(std::uint32_t n,const std::vector<std::pair<std::uint32_t,std::uint32_t>>& options){
    using namespace transport_detail;check(n>0);std::vector<std::size_t> order(options.size());std::iota(order.begin(),order.end(),std::size_t(0));
    std::sort(order.begin(),order.end(),[&](auto i,auto j){return options[i].second!=options[j].second?options[i].second<options[j].second:i<j;});
    RingRoadPlan plan{0,std::vector<std::uint32_t>(options.size())};std::uint32_t g=n;
    for(auto i:order){auto [a,c]=options[i];auto next=std::gcd(g,a);plan.counts[i]=g-next;plan.cost+=U(g-next)*c;g=next;}
    if(g!=1)return std::nullopt;
    return plan;
}
} // namespace eez::daily
