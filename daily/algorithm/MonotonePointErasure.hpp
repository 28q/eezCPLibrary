#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotonePointErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotonePointErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Erase an interior point only when its value lies between its two CURRENT neighbors.
inline std::optional<std::vector<std::size_t>> monotone_point_erasure(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;
    if(p.empty())return std::vector<std::size_t>{};
    if(!m || p.front()!=q.front() || p.back()!=q.back() || (n>1 && m<2))return std::nullopt;
    if(n==1)return std::vector<std::size_t>{};
    std::vector<std::size_t> keep{0};std::size_t i=1;
    for(std::size_t j=1;j+1<m;++j){
        while(i<n-1 && p[i]!=q[j])++i;
        if(i==n-1)return std::nullopt;
        keep.push_back(i++);
    }
    keep.push_back(n-1);std::vector<std::size_t> erased;
    for(std::size_t k=1;k<keep.size();++k){
        const auto l=keep[k-1],r=keep[k];const bool up=p[l]<=p[r];
        for(auto a=l+1;a<=r;++a){
            if(up?p[a-1]>p[a]:p[a-1]<p[a])return std::nullopt;
            if(a<r)erased.push_back(a);
        }
    }
    return erased;
}
}  // namespace eez::daily
