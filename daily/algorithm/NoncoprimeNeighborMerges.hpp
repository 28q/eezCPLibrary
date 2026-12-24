#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncoprimeNeighborMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncoprimeNeighborMerges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct NeighborLcmJoin{std::size_t left,middle,right;std::uint64_t result;};
// Adjacent positive numbers with gcd>1 may be replaced by their least common multiple.
inline std::optional<std::vector<NeighborLcmJoin>> noncoprime_neighbor_merges(
        std::span<const std::uint64_t> p,std::span<const std::uint64_t> q,std::size_t limit=240){
    for(auto x:p)if(!x)return std::nullopt;
    for(auto x:q)if(!x)return std::nullopt;
    if(q.size()>p.size())return std::nullopt;
    if(p.size()>std::min<std::size_t>(limit,1000))throw std::length_error("neighbor lcm DP limit");
    const auto n=p.size(),m=q.size(),none=n+1;
    std::vector<std::vector<std::size_t>> cuts(m+1,std::vector<std::size_t>(n+1,none));cuts[0][0]=0;
    struct Block{std::uint64_t value;std::size_t left;};
    auto append=[](std::vector<Block>& st,std::uint64_t v,std::size_t i,std::vector<NeighborLcmJoin>* emit){
        auto l=i;
        while(!st.empty()){
            const auto b=st.back();const auto g=std::gcd(b.value,v);if(g==1)break;
            v=(b.value/g)*v;if(emit)emit->push_back({b.left,l,i+1,v});
            l=b.left;st.pop_back();
        }st.push_back({v,l});
    };
    for(std::size_t t=0;t<m;++t)for(std::size_t l=0;l<n;++l)if(cuts[t][l]!=none){
        std::vector<Block> st;
        for(auto i=l;i<n && q[t]%p[i]==0;++i){
            append(st,p[i],i,nullptr);
            if(st.size()==1 && st[0].value==q[t])cuts[t+1][i+1]=l;
        }
    }
    if(cuts[m][n]==none)return std::nullopt;
    std::vector<NeighborLcmJoin> ans;
    for(auto t=m,r=n;t;--t){
        const auto l=cuts[t][r];std::vector<Block> st;
        for(auto i=l;i<r;++i)append(st,p[i],i,&ans);
        r=l;
    }return ans;
}
}  // namespace eez::daily
