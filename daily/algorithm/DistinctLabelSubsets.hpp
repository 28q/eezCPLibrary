#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctLabelSubsets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctLabelSubsets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint32_t distinct_label_subsets(std::span<const std::int32_t> labels,std::size_t k,std::uint32_t mod){
    if(!mod)throw std::invalid_argument("positive modulus");
    if(k==0)return 1%mod;
    if(k>labels.size())return 0;
    std::map<std::int32_t,std::uint32_t> freq;for(auto x:labels){auto& f=freq[x];f=std::uint32_t((std::uint64_t(f)+1)%mod);}
    if(k>freq.size())return 0;
    std::vector<std::uint32_t> dp(k+1);dp[0]=1%mod;std::size_t seen=0;for(auto [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j)
        dp[j]=std::uint32_t((dp[j]+std::uint64_t(f)*dp[j-1])%mod);}
    return dp[k];
}
// An overflow in a lower degree does not by itself imply overflow in degree k.
inline std::optional<std::uint64_t> distinct_label_subsets_exact(std::span<const std::int32_t> labels,std::size_t k){
    using U=std::uint64_t;if(k==0)return 1;if(k>labels.size())return 0;
    std::map<std::int32_t,U> freq;for(auto x:labels)++freq[x];
    if(k>freq.size())return 0;
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U> dp(k+1);std::vector<bool> over(k+1);dp[0]=1;std::size_t seen=0;
    for(auto [x,f]:freq){(void)x;++seen;for(auto j=std::min(k,seen);j>0;--j){
        if(over[j]||over[j-1]||dp[j-1]>(hi-dp[j])/f)over[j]=true;else dp[j]+=dp[j-1]*f;}}
    if(over[k])return std::nullopt;
    return dp[k];
}
} // namespace eez::daily
