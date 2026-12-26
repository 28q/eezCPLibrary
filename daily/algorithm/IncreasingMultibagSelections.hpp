#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingMultibagSelections.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingMultibagSelections.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t increasing_multibag_count(const std::vector<std::vector<std::int32_t>>& bags,std::uint64_t mod){
    if(!mod)throw std::invalid_argument("positive modulus");
    if(bags.empty())return 1%mod;
    auto plus=[&](std::uint64_t a,std::uint64_t b){return a>=mod-b?a-(mod-b):a+b;};
    std::vector<std::int32_t> prev;std::vector<std::uint64_t> dp;
    for(std::size_t stage=0;stage<bags.size();++stage){
        auto current=bags[stage];if(current.empty())return 0;std::sort(current.begin(),current.end());
        std::vector<std::uint64_t> next(current.size(),1%mod);
        if(stage){std::uint64_t sum=0;std::size_t p=0;
            for(std::size_t j=0;j<current.size();++j){while(p<prev.size() && prev[p]<current[j]){sum=plus(sum,dp[p]);++p;}next[j]=sum;}}
        prev.swap(current);dp.swap(next);
    }std::uint64_t total=0;for(auto x:dp)total=plus(total,x);return total;
}
} // namespace eez::daily
