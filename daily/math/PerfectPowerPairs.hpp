#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PerfectPowerPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PerfectPowerPairs.hpp.html
#include "Factor64.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Counts i<j whose product is a kth power of a signed integer, including zero.
inline std::uint64_t perfect_power_pairs(std::span<const std::int64_t> a,unsigned k) {
    using U=std::uint64_t;
    using Key=std::vector<std::pair<U,unsigned>>;
    static_assert(std::numeric_limits<std::size_t>::digits<=64);
    if(!k) throw std::invalid_argument("perfect power exponent zero");
    std::map<U,std::pair<Key,Key>> cache;
    std::map<std::pair<bool,Key>,U> seen;
    U count=0,zeroes=0,prior=0;
    const auto add=[&](U x) {
        if(x>std::numeric_limits<U>::max()-count) throw std::overflow_error("perfect power pair count overflows");
        count+=x;
    };
    for(const auto x:a) {
        if(k==1 || !x) { add(prior);++zeroes; }
        else {
            add(zeroes);
            const bool sign=(x<0 && k%2==0);
            const U m=x<0?U{0}-static_cast<U>(x):static_cast<U>(x);
            if(k<=126 || m==1) {
                const auto [it,fresh]=cache.try_emplace(m);
                if(fresh && m>1) {
                    const auto p=factorize_64(m);
                    for(std::size_t i=0;i<p.size();) {
                        auto j=i+1;
                        while(j<p.size() && p[j]==p[i]) ++j;
                        const auto r=static_cast<unsigned>(j-i)%k;
                        if(r) { it->second.first.push_back({p[i],r});it->second.second.push_back({p[i],k-r}); }
                        i=j;
                    }
                }
                const auto other=seen.find({sign,it->second.second});
                if(other!=seen.end()) add(other->second);
                ++seen[{sign,it->second.first}];
            }
        }
        ++prior;
    }
    return count;
}
}  // namespace eez::daily
