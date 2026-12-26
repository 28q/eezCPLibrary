#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WheelLastProfitableTurn.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WheelLastProfitableTurn.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<std::int64_t,std::uint64_t> best_wheel_turn(std::span<const std::uint32_t> a,std::uint32_t capacity,std::uint32_t fare,std::uint32_t cost){
    using namespace transport_detail;check(capacity>0);size(a.size());using I=std::int64_t;using P=std::pair<I,U>;
    // If a full turn never pays then no nonempty prefix can beat not starting.
    if(U(capacity)*fare<=cost)return {0,0};
    constexpr U hi=U(std::numeric_limits<I>::max());I profit=0;U waiting=0,turn=0;P best{0,0};
    auto run=[&](U boarded,U times){if(!times)return;U take=boarded*fare;
        if(take>=cost){U x=take-cost;U room=hi-U(profit);if(x&&times>room/x)throw std::overflow_error("wheel profit overflow");
            U gain=x*times;
            if(profit<0&&gain>hi){U lost=U(0)-U(profit);profit=I(gain-lost);}else profit+=I(gain);
        }else{I loss=I(cost-take);if(times>hi/U(loss)||profit<std::numeric_limits<I>::min()+I(times*loss))throw std::overflow_error("wheel profit underflow");profit-=I(times*loss);}
        turn+=times;if(profit>best.first)best={profit,turn};};
    for(auto x:a){waiting+=x;U riders=std::min<U>(capacity,waiting);waiting-=riders;run(riders,1);}
    run(capacity,waiting/capacity);if(waiting%capacity)run(waiting%capacity,1);return best;
}
} // namespace eez::daily
