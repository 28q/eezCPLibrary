#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/KDisjointSubarrayPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DisjointSubarrayPlan {
    std::int64_t score;
    std::vector<std::pair<std::size_t,std::size_t>> intervals;
};

inline std::optional<DisjointSubarrayPlan> k_disjoint_subarray_plan(
    std::span<const std::int64_t> a,std::size_t count,std::size_t min_length=1,
    std::size_t max_length=std::numeric_limits<std::size_t>::max(),std::size_t gap=0) {
    using I=std::int64_t;
    const auto n=a.size();
    if(!min_length || min_length>max_length)throw std::invalid_argument("invalid subarray lengths");
    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("disjoint subarray size");
    if(!count)return DisjointSubarrayPlan{0,{}};
    if(count>n/min_length || (count>1 && gap>(n-count*min_length)/(count-1)))
        return std::nullopt;
    std::vector<I> sum(n+1);
    for(std::size_t i=0;i<n;++i){
        if(a[i]<-1'000'000'000 || a[i]>1'000'000'000)throw std::out_of_range("disjoint subarray value");
        sum[i+1]=sum[i]+a[i];
    }
    const auto before=[&](std::size_t left){return left>gap?left-gap:0;};
    std::vector<std::optional<I>> old(n+1,I{0}),next(n+1);
    std::vector<std::vector<std::size_t>> take(count,std::vector<std::size_t>(n+1,n));
    for(std::size_t t=0;t<count;++t){
        std::deque<std::pair<std::size_t,I>> q;
        next[0]=std::nullopt;
        for(std::size_t r=1;r<=n;++r){
            next[r]=next[r-1];
            if(r<min_length)continue;
            const auto l=r-min_length,lo=r>max_length?r-max_length:0;
            if(const auto base=old[before(l)]){
                const auto x=*base-sum[l];
                while(!q.empty()&&q.back().second<x)q.pop_back();
                q.emplace_back(l,x);
            }
            while(!q.empty()&&q.front().first<lo)q.pop_front();
            if(!q.empty()){
                const auto [j,x]=q.front();
                const auto value=x+sum[r];
                if(!next[r]||value>*next[r]){
                    next[r]=value;take[t][r]=j;
                }
            }
        }
        old.swap(next);
    }
    if(!old[n])return std::nullopt;
    DisjointSubarrayPlan out{*old[n],{}};
    for(auto t=count,r=n;t--;){
        while(take[t][r]==n)--r;
        const auto l=take[t][r];
        out.intervals.emplace_back(l,r);r=before(l);
    }
    std::reverse(out.intervals.begin(),out.intervals.end());
    return out;
}

} // namespace eez::daily
