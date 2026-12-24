#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLevelNeighborMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLevelNeighborMerges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EqualLevelMerge {std::size_t left,split,right;int result;};
// Replace adjacent equal x,x by x+1. Return postorder merges in original spans.
// Explicit cell budget guards the exact algorithm; exceeding it is not impossibility.
inline std::optional<std::vector<EqualLevelMerge>> equal_level_neighbor_merges(
        std::span<const int> p,std::span<const int> q,std::size_t max_states=16'000'000){
    const auto n=p.size();if(q.size()>n || (q.empty() && n))return std::nullopt;
    if(!n)return std::vector<EqualLevelMerge>{};
    const int mx=*std::max_element(q.begin(),q.end());
    if(*std::max_element(p.begin(),p.end())>mx)return std::nullopt;
    std::vector<std::vector<std::size_t>> end(n);std::size_t used=0;
    auto get=[&](std::size_t i,int h) {
        if(i>=n || h<p[i])return std::size_t(0);
        const auto k=std::uint64_t(std::int64_t(h)-p[i]);
        return k>=end[i].size()?std::size_t(0):end[i][std::size_t(k)];
    };
    for(std::size_t i=n;i--;){
        std::size_t r=i+1;int h=p[i];
        for(;;){
            if(used==max_states)throw std::length_error("equal-level merge reach table budget");
            ++used;end[i].push_back(r);if(h==mx)break;
            const auto s=get(r,h);if(!s)break;
            ++h;r=s;
        }
    }
    struct Frame{std::size_t i;int h;bool finish;};
    std::vector<Frame> roots,stack;std::size_t i=0;
    for(int h:q){
        const auto r=get(i,h);if(!r)return std::nullopt;
        roots.push_back({i,h,false});i=r;
    }
    if(i!=n)return std::nullopt;
    std::vector<EqualLevelMerge> ans;
    for(auto start:roots){
        stack.push_back(start);
        while(!stack.empty()){
            auto [l,h,finish]=stack.back();stack.pop_back();if(h==p[l])continue;
            const auto mid=get(l,h-1);
            if(finish){ans.push_back({l,mid,get(l,h),h});continue;}
            stack.push_back({l,h,true});stack.push_back({mid,h-1,false});stack.push_back({l,h-1,false});
        }
    }
    return ans;
}
}  // namespace eez::daily
