#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BinomialValuationHistogram.hpp
// https://28q.github.io/eezCPLibrary/daily/math/BinomialValuationHistogram.hpp.html
#include "Factor64.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct BinomialValuationCount {
    std::uint64_t value=0;
    bool two_to_64=false;
};

// Entry e counts k in [0,n] for which v_p(C(n,k))=e.
inline std::vector<BinomialValuationCount> binomial_valuation_histogram(std::uint64_t n,
                                                                       std::uint64_t p) {
    using U=std::uint64_t;
    using C=BinomialValuationCount;
    constexpr auto max=std::numeric_limits<U>::max();
    if(!is_prime_64(p)) throw std::invalid_argument("Kummer base must be prime");
    const auto plus=[](C a,C b) {
        if(a.two_to_64 || b.two_to_64 || a.value>max-b.value) return C{0,true};
        return C{a.value+b.value,false};
    };
    const auto times=[](C a,U b) {
        if(!b) return C{};
        if(a.two_to_64 || a.value>max/b) return C{0,true};
        return C{a.value*b,false};
    };
    std::vector<std::array<C,2>> dp(1);
    dp[0][0]={1,false};
    do {
        const auto digit=n%p;
        std::vector<std::array<C,2>> next(dp.size()+1);
        for(std::size_t e=0;e<dp.size();++e) for(U borrow=0;borrow<2;++borrow) {
            const auto no=digit+1-borrow;
            next[e][0]=plus(next[e][0],times(dp[e][borrow],no));
            next[e+1][1]=plus(next[e+1][1],times(dp[e][borrow],p-no));
        }
        dp.swap(next);
        n/=p;
    } while(n);
    std::vector<C> out;
    out.reserve(dp.size());
    for(const auto& a:dp) out.push_back(a[0]);
    while(out.size()>1 && !out.back().two_to_64 && !out.back().value) out.pop_back();
    return out;
}
}  // namespace eez::daily
