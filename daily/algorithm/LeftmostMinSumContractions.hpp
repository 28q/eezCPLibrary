#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostMinSumContractions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostMinSumContractions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct MinSumContraction {std::size_t left,split,right;std::int64_t value;};
// Repeatedly merge the adjacent pair with least sum, ties going to the leftmost.
// Stop at the requested length; test exact equality, not merely sortedness.
inline std::optional<std::vector<MinSumContraction>> leftmost_min_sum_contractions(
        std::span<const int> p,std::span<const std::int64_t> q){
    const auto n=p.size();if(q.size()>n || (!q.size() && n))return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::vector<std::int64_t> val(p.begin(),p.end());std::vector<std::size_t> prev(n),next(n),generation(n);
    using Item=std::tuple<std::int64_t,std::size_t,std::size_t,std::size_t,std::size_t>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap;
    auto offer=[&](std::size_t l){if(l<n && next[l]<n){auto r=next[l];heap.emplace(val[l]+val[r],l,r,generation[l],generation[r]);}};
    for(std::size_t i=0;i<n;++i){prev[i]=i?i-1:n;next[i]=i+1;}
    for(std::size_t i=0;i<n;++i)offer(i);
    std::vector<MinSumContraction> ans;
    while(ans.size()<n-q.size()){
        auto [sum,l,r,a,b]=heap.top();heap.pop();
        if(generation[l]!=a || generation[r]!=b || next[l]!=r)continue;
        ans.push_back({l,r,next[r],sum});++generation[l];++generation[r];
        val[l]=sum;next[l]=next[r];if(next[l]!=n)prev[next[l]]=l;
        offer(prev[l]);offer(l);
    }
    auto i=std::size_t(0);for(auto x:q){if(i==n || val[i]!=x)return std::nullopt;i=next[i];}
    return ans;
}
}  // namespace eez::daily
