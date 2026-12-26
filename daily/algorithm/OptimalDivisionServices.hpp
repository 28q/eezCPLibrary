#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalDivisionServices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalDivisionServices.hpp.html
#include <algorithm>
#include <cstdint>
#include <map>
#include <stdexcept>

namespace eez::daily {
inline long double optimal_division_service(std::uint64_t n,unsigned a,std::uint32_t x,std::uint32_t y){
    if(a<2||a>6)throw std::invalid_argument("divisor 2..6");
    std::map<std::uint64_t,long double> m;
    auto solve=[&](auto&& self,std::uint64_t k)->long double{if(!k)return 0;auto it=m.find(k);if(it!=m.end())return it->second;
        long double s=6.L*y;for(unsigned d=2;d<=6;++d)s+=self(self,k/d);return m[k]=std::min(s/5,x+self(self,k/a));};
    return solve(solve,n);
}
} // namespace eez::daily
