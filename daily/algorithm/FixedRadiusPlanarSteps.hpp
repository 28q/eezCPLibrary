#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRadiusPlanarSteps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRadiusPlanarSteps.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t fixed_radius_steps(std::uint32_t radius,std::int32_t x,std::int32_t y){
    using namespace transport_detail;check(radius>0);auto sq=[](std::int32_t a){U v=U(a<0?-std::int64_t(a):a);return v*v;};
    U d=sq(x)+sq(y),r=U(radius)*radius;if(!d)return 0;if(d==r)return 1;if(d<r)return 2;
    U lo=0,hi=U(1)<<32;while(hi-lo>1){U m=(lo+hi)/2;if(m*m>=d)hi=m;else lo=m;}
    return (hi+radius-1)/radius;
}
} // namespace eez::daily
