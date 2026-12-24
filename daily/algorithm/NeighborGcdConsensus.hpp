#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborGcdConsensus.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborGcdConsensus.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct GcdNeighborWrite {std::size_t dest,other;};
// Replace one endpoint of an adjacent pair by the gcd of both (positive values).
inline std::optional<std::vector<GcdNeighborWrite>> neighbor_gcd_consensus(
        std::span<const int> p,int target){
    if(target<=0)return std::nullopt;
    if(p.empty())return std::vector<GcdNeighborWrite>{};
    std::size_t first=p.size(),left=0,right=0,shortest=p.size()+1;int all=0;
    for(std::size_t i=0;i<p.size();++i){
        if(p[i]<=0)return std::nullopt;
        all=std::gcd(all,p[i]);if(first==p.size() && p[i]==target)first=i;
    }
    if(all!=target)return std::nullopt;
    std::vector<int>a(p.begin(),p.end());std::vector<GcdNeighborWrite> out;
    if(first==a.size()){
        std::vector<std::pair<int,std::size_t>> prev,next;
        for(std::size_t j=0;j<a.size();++j){
            next.clear();next.emplace_back(a[j],j);
            for(auto [g,l]:prev){
                const auto h=std::gcd(g,a[j]);
                if(next.back().first!=h)next.emplace_back(h,l);
            }
            for(auto [g,l]:next)if(g==target && j-l+1<shortest){shortest=j-l+1;left=l;right=j;}
            next.swap(prev);
        }
        for(std::size_t i=left;i<right;++i){
            a[i+1]=std::gcd(a[i+1],a[i]);out.push_back({i+1,i});
        }
        first=right;
    }
    for(std::size_t i=first;i>0;--i)if(a[i-1]!=target){a[i-1]=target;out.push_back({i-1,i});}
    for(std::size_t i=first+1;i<a.size();++i)if(a[i]!=target){a[i]=target;out.push_back({i,i-1});}
    return out;
}
}  // namespace eez::daily
