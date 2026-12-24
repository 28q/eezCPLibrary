#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerNeighborErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LowerNeighborErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PredecessorErase{std::size_t index,donor;};
// Erase one position x only while it is adjacent to a survivor with value x-1.
inline std::optional<std::vector<PredecessorErase>> lower_neighbor_erasure(
        std::span<const int> p,std::span<const int> q,std::size_t limit=350){
    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;
    if(n>limit || n>2000)throw std::length_error("neighbor deletion DP budget");
    const auto w=n+2,nil=w;std::vector<std::size_t> cut(w*w,nil);
    auto can=[&](std::size_t l,std::size_t r){return r==l+1 || cut[l*w+r]!=nil;};
    auto donor=[&](std::size_t a,std::size_t k){return a>0 && a<=n && std::int64_t(p[a-1])+1==p[k-1];};
    for(std::size_t len=2;len<w;++len)for(std::size_t l=0;l+len<w;++l){
        const auto r=l+len;for(auto k=l+1;k<r;++k)if((donor(l,k)||donor(r,k)) && can(l,k) && can(k,r)){
            cut[l*w+r]=k;break;
        }
    }
    std::vector<std::size_t> prev((m+1)*w,nil);prev[0]=0;
    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(prev[j*w+l]!=nil){
        for(auto r=l+1;r<=n;++r)if(q[j]==p[r-1] && can(l,r))prev[(j+1)*w+r]=l;
    }
    std::size_t last=nil;for(std::size_t l=0;l<=n;++l)if(prev[m*w+l]!=nil && can(l,n+1)){last=l;break;}
    if(last==nil)return std::nullopt;
    std::vector<std::size_t> kept{n+1,last};
    for(std::size_t j=m;j>0;--j){last=prev[j*w+last];kept.push_back(last);}
    std::reverse(kept.begin(),kept.end());std::vector<PredecessorErase> ans;
    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{
        if(r-l<=1)return;
        const auto k=cut[l*w+r];self(self,l,k);self(self,k,r);
        ans.push_back({k-1,(donor(l,k)?l:r)-1});
    };
    for(std::size_t i=1;i<kept.size();++i)build(build,kept[i-1],kept[i]);
    return ans;
}
}  // namespace eez::daily
