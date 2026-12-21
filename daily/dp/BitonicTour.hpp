#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitonicTour.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/BitonicTour.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct BitonicTourResult {
    std::uint64_t cost;
    std::vector<std::size_t> cycle; // starts at 0; return to 0 is implicit
};

template<class Distance>
BitonicTourResult bitonic_tour(std::size_t n,Distance distance) {
    using U=std::uint64_t;
    if(!n)return {0,{}};
    if(n==1)return {0,{0}};
    const auto add=[](std::optional<U> x,U y)->std::optional<U>{
        if(!x || y>std::numeric_limits<U>::max()-*x)return std::nullopt;
        return *x+y;
    };
    const U first=distance(0,1);
    if(n==2){
        auto c=add(first,first);
        if(!c)throw std::overflow_error("bitonic tour cost");
        return {*c,{0,1}};
    }
    std::vector<std::optional<U>> dp(n);
    std::vector<std::size_t> pred(n);
    dp[0]=first;
    for(std::size_t r=2;r<n;++r){
        std::optional<U> best;
        const U consecutive=distance(r-1,r);
        for(std::size_t l=0;l+1<r;++l){
            const auto c=add(dp[l],distance(l,r));
            if(c && (!best || *c<*best)){best=c;pred[r]=l;}
            dp[l]=add(dp[l],consecutive);
        }
        dp[r-1]=best;
    }
    const auto cost=add(dp[n-2],distance(n-2,n-1));
    if(!cost)throw std::overflow_error("bitonic tour cost");

    std::vector<std::array<std::size_t,2>> adj(n);
    std::vector<unsigned> degree(n);
    const auto connect=[&](std::size_t i,std::size_t j){adj[i][degree[i]++]=j;adj[j][degree[j]++]=i;};
    connect(n-2,n-1);
    for(auto l=n-2,r=n-1;r>1;--r){
        if(l<r-1)connect(r-1,r);
        else{l=pred[r];connect(l,r);}
    }
    connect(0,1);
    BitonicTourResult ans{*cost,{}};
    for(std::size_t v=0,p=n;ans.cycle.size()<n;){
        ans.cycle.push_back(v);
        const auto after=adj[v][0]==p?adj[v][1]:adj[v][0];
        p=v;v=after;
    }
    return ans;
}

} // namespace eez::daily
