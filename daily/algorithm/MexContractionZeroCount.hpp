#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexContractionZeroCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MexContractionZeroCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Contract any nonempty subarray to its MEX, singletons included.
// Return the minimum moves to exactly m zeroes, with canonical original blocks.
struct MexZeroBlock{std::size_t left,right;int operations;};
struct MexZeroAnswer{std::size_t moves;std::vector<MexZeroBlock> blocks;};
inline std::optional<MexZeroAnswer> mex_contraction_zero_count(
        std::span<const int> p,std::size_t m,std::size_t cell_budget=8'000'000){
    const auto n=p.size();for(int x:p)if(x<0)return std::nullopt;
    if(m>n || (!m && n))return std::nullopt;
    if(!n)return MexZeroAnswer{0,{}};
    if(n>std::size_t(std::numeric_limits<int>::max())/2 || (m+1)>cell_budget/(n+1))throw std::length_error("MEX partition DP budget");
    const int inf=std::numeric_limits<int>::max();std::vector<int> prev(n+1,inf),cur(n+1);
    std::vector<std::size_t> pred((m+1)*(n+1));prev[0]=0;
    for(std::size_t j=1;j<=m;++j){
        std::fill(cur.begin(),cur.end(),inf);
        std::pair<int,std::size_t> before{inf,0},after{inf,0};
        for(std::size_t i=1;i<=n;++i){
            after=std::min(after,std::pair{prev[i-1],i-1});
            if(!p[i-1]){before=std::min(before,after);after={inf,0};}
            auto set=[&](int old,std::size_t l,int cost){if(old!=inf && old+cost<cur[i]){cur[i]=old+cost;pred[j*(n+1)+i]=l;}};
            if(!p[i-1])set(prev[i-1],i-1,0);
            set(before.first,before.second,2);set(after.first,after.second,1);
        }
        prev.swap(cur);
    }
    MexZeroAnswer a{std::size_t(prev[n]),{}};auto r=n;
    for(auto j=m;j>0;--j){
        auto l=pred[j*(n+1)+r];int k=1;
        if(std::find(p.begin()+l,p.begin()+r,0)!=p.begin()+r)k=r==l+1?0:2;
        a.blocks.push_back({l,r,k});r=l;
    }
    std::reverse(a.blocks.begin(),a.blocks.end());return a;
}
}  // namespace eez::daily
