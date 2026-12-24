#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdWindowActivation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdWindowActivation.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// A full k-window containing at least threshold ones may be filled with ones.
// Windows crossing final zeroes are unusable. Schedule is not claimed shortest.
inline std::optional<std::vector<std::size_t>> threshold_window_activation(
        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t threshold){
    const auto n=p.size();if(n!=q.size() || !k || threshold>k)return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max())/4)throw std::length_error("sequence too long");
    std::vector<int> ones(n+1),bad(n+1);std::set<std::size_t> missing;
    for(std::size_t i=0;i<n;++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i])return std::nullopt;
        ones[i+1]=ones[i]+p[i];bad[i+1]=bad[i]+!q[i];if(p[i]!=q[i])missing.insert(i);
    }
    std::vector<std::size_t> used;if(missing.empty())return used;if(k>n)return std::nullopt;
    const auto w=n-k+1;std::size_t base=1;while(base<w)base*=2;
    const int dead=-int(2*n+1);
    std::vector<int> mx(2*base,dead),lazy(2*base);
    for(std::size_t l=0;l<w;++l)if(bad[l]==bad[l+k])mx[base+l]=ones[l+k]-ones[l];
    for(auto v=base;--v;)mx[v]=std::max(mx[2*v],mx[2*v+1]);
    auto add=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,std::size_t a,std::size_t b,int val)->void{
        if(r<=a || b<=l)return;
        if(a<=l && r<=b){mx[v]+=val;lazy[v]+=val;return;}
        const auto mid=(l+r)/2;
        self(self,2*v,l,mid,a,b,val);self(self,2*v+1,mid,r,a,b,val);
        mx[v]=lazy[v]+std::max(mx[2*v],mx[2*v+1]);
    };
    while(!missing.empty() && mx[1]>=int(threshold)){
        std::size_t v=1;while(v<base)v=mx[2*v]>=mx[2*v+1]?2*v:2*v+1;
        const auto l=v-base;
        add(add,1,0,base,l,l+1,dead); // at most k+n subsequent gains, stays ineligible
        auto it=missing.lower_bound(l);if(it==missing.end() || *it>=l+k)continue;
        used.push_back(l);
        while(it!=missing.end() && *it<l+k){
            const auto i=*it;it=missing.erase(it);
            add(add,1,0,base,i+1>=k?i+1-k:0,std::min(w,i+1),1);
        }
    }
    return missing.empty()?std::optional{used}:std::nullopt;
}
}  // namespace eez::daily
