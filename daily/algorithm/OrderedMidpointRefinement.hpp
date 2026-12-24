#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMidpointRefinement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMidpointRefinement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct MidpointInsert{int left,right,value;};
// Insert the EXACT integer midpoint between adjacent coordinates, preserving old points.
inline std::optional<std::vector<MidpointInsert>> ordered_midpoint_refinement(
        std::span<const int> p,std::span<const int> q){
    auto strict=[](auto a){for(std::size_t i=1;i<a.size();++i)if(a[i-1]>=a[i])return false;return true;};
    if(!strict(p) || !strict(q) || q.size()<p.size())return std::nullopt;
    if(!p.size())return q.empty()?std::optional{std::vector<MidpointInsert>{}}:std::nullopt;
    if(p.front()!=q.front() || p.back()!=q.back())return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> tasks;std::size_t j=0;
    for(std::size_t i=1;i<p.size();++i){
        const auto old=j;while(j<q.size() && q[j]<p[i])++j;
        if(j==q.size() || q[j]!=p[i])return std::nullopt;
        tasks.emplace_back(old,j);
    }
    std::vector<MidpointInsert> steps;
    while(!tasks.empty()){
        auto [l,r]=tasks.back();tasks.pop_back();if(r-l==1)continue;
        const auto sum=std::int64_t(q[l])+q[r];if(sum%2)return std::nullopt;
        const int x=int(sum/2);auto it=std::lower_bound(q.begin()+l+1,q.begin()+r,x);
        if(it==q.begin()+r || *it!=x)return std::nullopt;
        const auto mid=std::size_t(it-q.begin());steps.push_back({q[l],q[r],x});
        tasks.emplace_back(l,mid);tasks.emplace_back(mid,r);
    }
    return steps;
}
}  // namespace eez::daily
