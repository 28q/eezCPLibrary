#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SquarefreeCount.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SquarefreeCount.hpp.html
#include "IntegerKthRoot.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Count positive squarefree integers up to n, with O(n^(2/5)) dense storage.
inline std::uint64_t squarefree_count(std::uint64_t n) {
    using U=std::uint64_t;
    using I=std::int64_t;
    if(n>1'000'000'000'000'000'000ULL)throw std::out_of_range("squarefree count limit");
    if(!n)return 0;
    const U groups=integer_kth_root(n,5),limit=integer_kth_root(n/groups,2);
    std::vector<std::int8_t> mu(limit+1,-2);
    std::vector<std::uint32_t> primes;
    mu[1]=1;
    for(U i=2;i<=limit;++i){
        if(mu[i]==-2){mu[i]=-1;primes.push_back(static_cast<std::uint32_t>(i));}
        for(U p:primes){
            if(p>limit/i)break;
            if(i%p==0){mu[i*p]=0;break;}
            mu[i*p]=-mu[i];
        }
    }
    std::vector<std::int32_t> prefix(limit+1);
    I ans=0;
    for(U i=1;i<=limit;++i){
        prefix[i]=prefix[i-1]+mu[i];
        if(mu[i])ans+=I(mu[i])*I(n/(i*i));
    }
    std::vector<I> tail(groups);
    for(U i=groups;i-- >1;){
        const U x=integer_kth_root(n/i,2);
        I m=1;
        for(U j=2;j<=x;){
            const U q=x/j,r=x/q;
            // floor(x_i/j) = x_(i*j*j); this index is below groups
            // exactly when we need a value beyond the precomputed prefix.
            m-=I(r-j+1)*(q<=limit?prefix[q]:tail[i*j*j]);
            j=r+1;
        }
        tail[i]=m;
        ans+=m-prefix[limit];
    }
    return U(ans);
}

} // namespace eez::daily
