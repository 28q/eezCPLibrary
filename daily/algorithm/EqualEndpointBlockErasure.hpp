#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointBlockErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointBlockErasure.hpp.html
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Delete a nonempty interval whose first and last values are equal (singletons allowed).
// The optimal witness consists of disjoint original half-open intervals, left to right.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> equal_endpoint_block_erasure(
        std::span<const int> p,std::span<const int> q,std::size_t budget=8'000'000){
    if(q.size()>p.size())return std::nullopt;
    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    const int n=int(p.size()),m=int(q.size()),inf=n+1;
    if((p.size()+1)>budget/(q.size()+1))throw std::length_error("endpoint DP budget");
    std::vector<int> previous(n+1,inf),current(n+1,inf);
    std::vector<int> back((p.size()+1)*(q.size()+1),-2);
    for(int j=0;j<=m;++j){
        std::map<int,std::pair<int,int>> best;current[0]=j?inf:0;
        for(int i=1;i<=n;++i){
            auto [it,_]=best.try_emplace(p[i-1],inf,-1);
            if(current[i-1]<it->second.first)it->second={current[i-1],i-1};
            const auto [val,pos]=it->second;
            auto& link=back[std::size_t(j)*(p.size()+1)+i];current[i]=inf;
            if(val!=inf){current[i]=val+1;link=pos;}
            if(j && p[i-1]==q[j-1] && previous[i-1]<current[i]){
                current[i]=previous[i-1];link=-1;
            }
        }
        current.swap(previous);
    }
    if(previous[n]==inf)return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> ans(static_cast<std::size_t>(previous[n]),{0,0});
    auto k=ans.size();
    for(int i=n,j=m;i;){
        const int a=back[std::size_t(j)*(p.size()+1)+i];
        if(a<0){--i;--j;}else{ans[--k]={std::size_t(a),std::size_t(i)};i=a;}
    }
    return ans;
}
}  // namespace eez::daily
