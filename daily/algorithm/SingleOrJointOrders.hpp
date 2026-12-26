#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleOrJointOrders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleOrJointOrders.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct JointOrderPlan{std::uint64_t cost;std::uint32_t a,b,pairs;};
inline JointOrderPlan single_or_joint_orders(std::uint32_t a,std::uint32_t b,std::uint32_t price_a,std::uint32_t price_b,std::uint32_t price_pair){
    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();std::optional<JointOrderPlan> best;
    for(auto x:std::array<std::uint32_t,3>{0,std::min(a,b),std::max(a,b)}){
        auto na=a-std::min(x,a),nb=b-std::min(x,b);U cost=U(price_pair)*x,ca=U(na)*price_a,cb=U(nb)*price_b;
        if(ca>max-cost || cb>max-cost-ca)continue;
        cost+=ca+cb;if(!best||cost<best->cost)best=JointOrderPlan{cost,na,nb,x};
    }
    if(!best)throw std::overflow_error("joint order cost");
    return *best;
}
} // namespace eez::daily
