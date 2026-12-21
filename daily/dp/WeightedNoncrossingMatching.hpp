#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/WeightedNoncrossingMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class T>
struct WeightedNoncrossingMatching {
    T cost;
    std::vector<std::pair<std::size_t,std::size_t>> pairs;
};

// Weight returns std::optional<T> for each pair i<j; nullopt forbids that pair.
template<class T,class Weight,class Better=std::less<T>>
std::optional<WeightedNoncrossingMatching<T>> weighted_noncrossing_matching(
    std::size_t n,Weight weight,bool perfect,const T& zero=T{0},Better better={}) {
    using I=std::size_t;
    if(n==std::numeric_limits<I>::max()) throw std::length_error("matching interval too long");
    if(perfect && n%2) return std::nullopt;
    std::vector<std::vector<std::optional<T>>> cost(n,std::vector<std::optional<T>>(n));
    for(I i=0;i<n;++i) for(I j=i+1;j<n;++j) cost[i][j]=weight(i,j);
    std::vector<std::vector<std::optional<T>>> dp(n+1,std::vector<std::optional<T>>(n+1));
    std::vector<std::vector<I>> pick(n+1,std::vector<I>(n+1,n));
    for(I i=0;i<=n;++i) dp[i][i]=zero;
    for(I len=1;len<=n;++len) {
        if(perfect && len%2) continue;
        for(I l=0;l<=n-len;++l) {
            const auto r=l+len;
            if(!perfect) dp[l][r]=dp[l+1][r];
            for(auto j=l+1;j<r;j+=perfect?2:1) {
                if(!cost[l][j] || !dp[l+1][j] || !dp[j+1][r]) continue;
                const auto value=*cost[l][j]+*dp[l+1][j]+*dp[j+1][r];
                if(!dp[l][r] || better(value,*dp[l][r])) {
                    dp[l][r]=value;pick[l][r]=j;
                }
            }
        }
    }
    if(!dp[0][n]) return std::nullopt;
    WeightedNoncrossingMatching<T> out{*dp[0][n],{}};
    std::vector<std::pair<I,I>> pending{{0,n}};
    while(!pending.empty()) {
        const auto [l,r]=pending.back();
        pending.pop_back();
        if(l==r) continue;
        const auto j=pick[l][r];
        if(j==n) pending.push_back({l+1,r});
        else {
            out.pairs.push_back({l,j});
            pending.push_back({j+1,r});
            pending.push_back({l+1,j});
        }
    }
    return out;
}
}  // namespace eez::daily
