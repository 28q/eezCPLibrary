#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianTripleContraction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MedianTripleContraction.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Replace three consecutive values by their median. A forest of cuts identifies
// the three live adjacent subtrees by original index boundaries.
struct MedianTripleJoin{int left,middle1,middle2,right,value;};
inline std::optional<std::vector<MedianTripleJoin>> median_triple_contraction(
        std::span<const int> p,std::span<const int> q,int n_limit=56){
    if(q.size()>p.size() || (p.size()-q.size())%2 || (q.empty() && !p.empty()))return std::nullopt;
    if(n_limit<0 || p.size()>std::size_t(std::min(n_limit,64)))throw std::length_error("median triples N limit");
    const int n=int(p.size()),m=int(q.size());
    using U=std::uint64_t;std::vector<int> values(p.begin(),p.end());
    std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());
    auto rank=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};
    auto low=[](U x){return int(std::countr_zero(x));};
    auto high=[](U x){return 63-int(std::countl_zero(x));};
    auto mid=[&](U a,U b,U c){
        // The other two children must straddle the candidate in either order.
        auto interval=[](int x,int y){return x>y?U(0):(~U(0)<<x)&(~U(0)>>(63-y));};
        return a&(interval(low(b),high(c))|interval(low(c),high(b)));
    };
    std::vector<std::vector<U>> masks(n+1,std::vector<U>(n+1));
    for(int i=0;i<n;++i)masks[i][i+1]=U(1)<<rank(p[i]);
    for(int w=3;w<=n;w+=2)for(int l=0;l+w<=n;++l){
        const int r=l+w;
        for(int i=l+1;i<r-1;i+=2)for(int j=i+1;j<r;j+=2){
            const U a=masks[l][i],b=masks[i][j],c=masks[j][r];
            masks[l][r]|=mid(a,b,c)|mid(b,a,c)|mid(c,a,b);
        }
    }
    std::vector<std::vector<int>> cut(m+1,std::vector<int>(n+1,-1));cut[0][0]=0;
    for(int z=0;z<m;++z){
        const int v=rank(q[z]);
        if(v==int(values.size()) || values[v]!=q[z])return std::nullopt;
        for(int l=0;l<n;++l)if(cut[z][l]>=0){
            for(int r=l+1;r<=n;r+=2)if(masks[l][r]&(U(1)<<v))cut[z+1][r]=l;
        }
    }
    if(cut[m][n]<0)return std::nullopt;
    std::vector<MedianTripleJoin> out;
    auto emit=[&](auto&& self,int l,int r,int v)->void{
        if(l+1==r)return;
        for(int i=l+1;i<r-1;i+=2)for(int j=i+1;j<r;j+=2){
            const U s[3]{masks[l][i],masks[i][j],masks[j][r]};
            for(int t=0;t<3;++t)if(s[t]&(U(1)<<v))for(int order=1;order<=2;++order){
                const int a=(t+order)%3,b=3-t-a;int chosen[3];
                if(low(s[a])>v || high(s[b])<v)continue;
                chosen[t]=v;chosen[a]=low(s[a]);chosen[b]=high(s[b]);
                self(self,l,i,chosen[0]);self(self,i,j,chosen[1]);self(self,j,r,chosen[2]);
                out.push_back({l,i,j,r,values[v]});return;
            }
        }
        throw std::logic_error("median witness missing");
    };
    for(int z=m,r=n;z;--z){const int l=cut[z][r];emit(emit,l,r,rank(q[z-1]));r=l;}
    return out;
}
}  // namespace eez::daily
