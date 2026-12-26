#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCountdownRemovals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCountdownRemovals.hpp.html
#include <cstddef>
#include <cstdint>
#include <set>
#include <span>

namespace eez::daily {
inline std::size_t max_guaranteed_countdown(std::span<const std::uint32_t> values){
    auto fits=[&](std::size_t k){
        std::multiset<std::uint32_t,std::less<>> a(values.begin(),values.end());
        for(auto t=k;t;--t){auto it=a.upper_bound(t);if(it==a.begin())return false;a.erase(--it);if(!a.empty())a.erase(a.begin());}
        return true;
    };
    std::size_t lo=0,hi=values.size();while(lo<hi){auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else hi=m-1;}return lo;
}
} // namespace eez::daily
