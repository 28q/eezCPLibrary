#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CombinationIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CombinationIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

inline std::optional<std::uint64_t> bounded_binomial_count(
    std::uint64_t n,std::uint64_t k,std::uint64_t cap=std::numeric_limits<std::uint64_t>::max()) {
    using U=std::uint64_t;
    if(k>n)return U{0};
    if(!cap)return std::nullopt;
    k=std::min(k,n-k);
    U v=1;
    for(U i=1;i<=k;++i){
        const U top=n-k+i,g=std::gcd(top,i);
        // After common factors are removed, validity of the binomial recurrence
        // implies that i/g divides the previous coefficient exactly.
        v/=i/g;
        if(v>cap/(top/g))return std::nullopt;
        v*=top/g;
    }
    return v;
}

inline std::optional<std::uint64_t> colex_combination_rank(
    std::uint64_t n,std::span<const std::uint64_t> a) {
    using U=std::uint64_t;
    U rank=0;
    bool overflow=false;
    for(std::size_t i=0;i<a.size();++i){
        if(a[i]>=n||(i&&a[i-1]>=a[i]))throw std::invalid_argument("combination must be sorted and distinct");
        if(overflow)continue;
        const auto term=bounded_binomial_count(a[i],i+1,std::numeric_limits<U>::max()-rank);
        if(!term)overflow=true;
        else rank+=*term;
    }
    return overflow?std::nullopt:std::optional<U>(rank);
}
inline std::optional<std::vector<std::uint64_t>> colex_combination_unrank(
    std::uint64_t n,std::uint64_t k,std::uint64_t rank) {
    using U=std::uint64_t;
    if(bounded_binomial_count(n,k,rank))return std::nullopt;
    if(k>std::vector<U>().max_size())throw std::length_error("combination output too large");
    std::vector<U> ans(static_cast<std::size_t>(k));
    for(U i=k;i>0;--i){
        U l=i-1,r=n-1;
        while(l<r){
            const U mid=l+(r-l+1)/2;
            if(bounded_binomial_count(mid,i,rank))l=mid;
            else r=mid-1;
        }
        rank-=*bounded_binomial_count(l,i,rank);
        ans[i-1]=l;
        n=l;
    }
    return ans;
}

} // namespace eez::daily
