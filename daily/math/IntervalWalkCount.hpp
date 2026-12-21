#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntervalWalkCount.hpp
// https://28q.github.io/eezCPLibrary/daily/math/IntervalWalkCount.hpp.html
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
// Number of +/-1 walks from a to b in [0,h]. choose receives only in-range arguments.
template<class T,class Choose>
T interval_walk_count(std::int64_t n,std::int64_t h,std::int64_t a,std::int64_t b,Choose choose) {
    constexpr auto limit=std::numeric_limits<std::int64_t>::max()/4;
    if(n<0 || n>limit || h<0 || h>limit || a<0 || a>h || b<0 || b>h)
        throw std::invalid_argument("invalid interval walk dimensions");
    if(h==0) return n==0?T{1}:T{0};
    if(b-a>n || a-b>n || (n+b-a)%2!=0) return T{0};
    const auto period=h+2;
    const auto sum=[&](std::int64_t u) {
        T ans{0};
        u%=period;
        if(u<0) u+=period;
        for(;u<=n;u+=period) ans=ans+choose(n,u);
        return ans;
    };
    return sum((n+b-a)/2)-sum((n+b+a+2)/2);
}
}  // namespace eez::daily
