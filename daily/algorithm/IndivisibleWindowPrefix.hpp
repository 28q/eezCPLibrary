#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndivisibleWindowPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleWindowPrefix.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IndivisibleWindowGrant{std::size_t left,right;int amount;};
// Each grant offers its WHOLE amount independently to any subset of positions
// in its interval. Return first prefix length that can realize every target.
inline std::optional<std::size_t> indivisible_window_prefix(
        std::span<const int> p,std::span<const int> q,std::span<const IndivisibleWindowGrant> grants,
        std::size_t word_budget=2'000'000){
    const auto n=p.size();if(q.size()!=n)return std::nullopt;
    for(auto [l,r,a]:grants)if(l>r || r>n || a<0)return std::nullopt;
    std::vector<std::vector<std::uint64_t>> dp(n);std::vector<std::size_t> need(n);std::size_t pending=0;
    for(std::size_t i=0;i<n;++i){
        auto d=std::int64_t(q[i])-p[i];if(d<0)return std::nullopt;
        need[i]=std::size_t(d);
        if(d){const auto b=need[i]/64+1;if(b>word_budget)throw std::length_error("subset rows exceed word budget");
            word_budget-=b;dp[i].assign(b,0);dp[i][0]=1;++pending;}
    }
    if(!pending)return 0;
    for(std::size_t t=0;t<grants.size();++t){
        auto [l,r,amount]=grants[t];const std::size_t a=std::size_t(amount);if(!a)continue;
        for(std::size_t i=l;i<r;++i){
            auto &v=dp[i];if(v.empty() || a>need[i])continue;
            const auto shift=a/64,bit=a%64;
            for(std::size_t j=v.size();j-->shift;){
                auto word=v[j-shift]<<bit;
                if(bit && j>shift)word|=v[j-shift-1]>>(64-bit);
                v[j]|=word;
            }
            if((v[need[i]/64]>>(need[i]%64))&1){v.clear();--pending;}
        }
        if(!pending)return t+1;
    }
    return std::nullopt;
}
}  // namespace eez::daily
