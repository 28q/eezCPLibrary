#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelOrPersonalOrders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelOrPersonalOrders.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FulfillmentTime { std::uint32_t parallel,personal; };
inline std::uint64_t minimum_parallel_personal_time(std::span<const FulfillmentTime> orders){
    if(orders.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("too many orders");
    std::vector<FulfillmentTime> v(orders.begin(),orders.end());std::uint64_t work=0;
    for(auto x:v)work+=x.personal;
    std::sort(v.begin(),v.end(),[](auto x,auto y){return x.parallel<y.parallel;});
    auto best=work;
    for(auto [p,t]:v){work-=t;best=std::min(best,std::max<std::uint64_t>(p,work));}return best;
}
} // namespace eez::daily
