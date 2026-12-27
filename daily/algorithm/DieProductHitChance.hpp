#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DieProductHitChance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DieProductHitChance.hpp.html
#include <cstdint>
#include <map>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t die_product_hit_chance(std::uint64_t n){
    if(!n)throw std::invalid_argument("positive target");
    constexpr std::uint64_t mod=998244353,inv5=598946612;
    std::map<std::uint64_t,std::uint32_t> memo;auto solve=[&](auto&& self,std::uint64_t t)->std::uint32_t{
        if(t==1)return 1;
        auto it=memo.find(t);if(it!=memo.end())return it->second;std::uint64_t s=0;
        for(unsigned d=2;d<=6;++d)if(t%d==0)s+=self(self,t/d);
        return memo[t]=std::uint32_t((s%mod)*inv5%mod);};return solve(solve,n);
}
} // namespace eez::daily
