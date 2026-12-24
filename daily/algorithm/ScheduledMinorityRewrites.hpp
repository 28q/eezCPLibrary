#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledMinorityRewrites.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledMinorityRewrites.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BinaryRewriteInterval {std::size_t left,right;}; // [left,right)
// In the prescribed order, each interval must be uniform beforehand. Flip any
// strictly smaller-than-half subset of its positions (possibly empty).
inline std::optional<std::vector<int>> scheduled_minority_rewrites(
        std::span<const int> p,std::span<const int> q,std::span<const BinaryRewriteInterval> windows){
    if(p.size()!=q.size())return std::nullopt;
    const auto n=p.size();
    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw std::length_error("sequence too long");
    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
    for(auto [l,r]:windows)if(l>=r || r>n)return std::nullopt;
    if(!n)return std::vector<int>{};
    std::vector<int> sum(4*n),tag(4*n,-1);
    auto build=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r)->void{
        if(r-l==1){sum[v]=q[l];return;}
        const auto m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);sum[v]=sum[2*v]+sum[2*v+1];
    };
    auto apply=[&](std::size_t v,std::size_t len,int bit){tag[v]=bit;sum[v]=bit?int(len):0;};
    // val==-1 reads the count, val>=0 also overwrites the requested interval.
    auto visit=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,std::size_t a,std::size_t b,int val)->int{
        if(r<=a || b<=l)return 0;
        if(a<=l && r<=b){auto old=sum[v];if(val>=0)apply(v,r-l,val);return old;}
        const auto m=(l+r)/2;
        if(tag[v]>=0){apply(2*v,m-l,tag[v]);apply(2*v+1,r-m,tag[v]);tag[v]=-1;}
        const int x=self(self,2*v,l,m,a,b,val)+self(self,2*v+1,m,r,a,b,val);
        sum[v]=sum[2*v]+sum[2*v+1];return x;
    };
    build(build,1,0,n);std::vector<int> bits(windows.size());
    for(std::size_t t=windows.size();t--;){
        const auto [l,r]=windows[t];const auto ones=std::size_t(visit(visit,1,0,n,l,r,-1));
        if(ones==r-l-ones)return std::nullopt;
        bits[t]=ones>r-l-ones;visit(visit,1,0,n,l,r,bits[t]);
    }
    auto matches=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,int inherited)->bool{
        const int bit=inherited!=-1?inherited:tag[v];
        if(r-l==1)return (bit==-1?sum[v]:bit)==p[l];
        const auto m=(l+r)/2;
        return self(self,2*v,l,m,bit)&&self(self,2*v+1,m,r,bit);
    };
    return matches(matches,1,0,n,-1)?std::optional{bits}:std::nullopt;
}
}  // namespace eez::daily
