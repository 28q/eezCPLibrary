#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegralAverageSubsetCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntegralAverageSubsetCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t integer_average_subset_count(std::span<const std::int64_t> values,std::uint64_t mod){
    using U=std::uint64_t;if(!mod)throw std::invalid_argument("positive modulus");
    if(mod==1 || values.empty())return 0;
    const auto n=values.size();
    if(n>=std::vector<U>().max_size() || n+1>std::vector<U>().max_size()/n)throw std::length_error("average DP size");
    auto plus=[&](U a,U b){return a>=mod-b?a-(mod-b):a+b;};U answer=0;
    for(std::size_t s=1;s<=n;++s){std::vector<U> dp((s+1)*s);dp[0]=1;std::size_t seen=0;
        for(auto value:values){auto rem=value%std::int64_t(s);if(rem<0)rem+=std::int64_t(s);
            for(auto used=std::min(s,++seen);used>0;--used)for(std::size_t r=0;r<s;++r){
                auto j=used*s+(r+std::size_t(rem))%s;dp[j]=plus(dp[j],dp[(used-1)*s+r]);}}
        answer=plus(answer,dp[s*s]);}
    return answer;
}
} // namespace eez::daily
