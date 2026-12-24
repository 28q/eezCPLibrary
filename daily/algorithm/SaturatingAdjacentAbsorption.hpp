#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SaturatingAdjacentAbsorption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SaturatingAdjacentAbsorption.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SaturatingAbsorbStep{std::size_t left,split,right;bool left_eats;int result;};
// Choose adjacent items x,y; either may eat the other and becomes max(0,x-y).
// Witness indices are ORIGINAL adjacent spans [left,split), [split,right).
inline std::optional<std::vector<SaturatingAbsorbStep>> saturating_adjacent_absorption(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size(),m=q.size();
    if(n>64)throw std::length_error("saturating absorption supports at most 64 positions");
    for(int v:p){if(v<0)return std::nullopt;if(v>63)throw std::length_error("initial level exceeds 63");}
    for(int v:q)if(v<0 || v>63)return std::nullopt;
    if(m>n || (!m && n))return std::nullopt;
    using Mask=std::uint64_t;const auto w=n+1;
    std::vector<Mask> dp(w*w);
    auto cell=[&](std::size_t l,std::size_t r)->Mask&{return dp[l*w+r];};
    for(std::size_t i=0;i<n;++i)cell(i,i+1)=Mask(1)<<p[i];
    for(std::size_t len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){
        const auto r=l+len;Mask mask=1; // one orientation always clips to 0
        for(auto k=l+1;k<r;++k){
            const auto a=cell(l,k),b=cell(k,r);
            for(Mask t=a;t;t&=t-1)mask|=b>>std::countr_zero(t);
            for(Mask t=b;t;t&=t-1)mask|=a>>std::countr_zero(t);
        }
        cell(l,r)=mask;
    }
    std::vector<std::size_t> from((m+1)*w,w);from[0]=0;
    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<n;++l)if(from[j*w+l]!=w){
        for(auto r=l+1;r<=n;++r)if((cell(l,r)>>q[j])&1)from[(j+1)*w+r]=l;
    }
    if(from[m*w+n]==w)return std::nullopt;
    std::vector<SaturatingAbsorbStep> out;
    auto build=[&](auto&& self,std::size_t l,std::size_t r,int val)->void{
        if(r-l==1)return;
        for(auto k=l+1;k<r;++k){
            const auto a=cell(l,k),b=cell(k,r);
            for(Mask x=a;x;x&=x-1)for(Mask y=b;y;y&=y-1){
                const int s=std::countr_zero(x),t=std::countr_zero(y);
                const bool left=std::max(0,s-t)==val;
                if(!left && std::max(0,t-s)!=val)continue;
                self(self,l,k,s);self(self,k,r,t);out.push_back({l,k,r,left,val});return;
            }
        }
    };
    std::size_t r=n;for(std::size_t j=m;j--;){const auto l=from[(j+1)*w+r];build(build,l,r,q[j]);r=l;}
    return out;
}
}  // namespace eez::daily
