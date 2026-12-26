#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualDiscounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualDiscounts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t two_discount_minimum(std::span<const std::uint32_t> prices,std::uint32_t k,std::size_t a,std::size_t b){
    using U=std::uint64_t;constexpr U inf=std::numeric_limits<U>::max();U sum=0;
    for(U x:prices){if(x>=inf-sum)throw std::overflow_error("sum");sum+=x;}
    a=std::min(a,prices.size());b=std::min(b,prices.size());
    if(a==std::numeric_limits<std::size_t>::max()||b==std::numeric_limits<std::size_t>::max()||(a+1)>std::vector<U>().max_size()/(b+1))throw std::length_error("discount states");
    const auto stride=b+1;std::vector<U> dp((a+1)*stride,inf),next(dp);dp[0]=0;
    for(U x:prices){
        U half=(x+1)/2;
        std::fill(next.begin(),next.end(),inf);
        for(std::size_t i=0;i<=a;++i)for(std::size_t j=0;j<=b;++j){
            auto p=i*stride+j;const auto v=dp[p];if(v==inf)continue;
            auto relax=[&](auto q,U w){next[q]=std::min(next[q],v+w);};
            relax(p,x);if(i<a)relax(p+stride,half);if(j<b && x>=k)relax(p+1,x-k);
            if(i<a && j<b && x>=k){auto best=(x-k+1)/2;if(half>=k)best=std::min(best,half-k);relax(p+stride+1,best);}
        }
        dp.swap(next);
    }
    return *std::min_element(dp.begin(),dp.end());
}
} // namespace eez::daily
