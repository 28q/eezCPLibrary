#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DictionarySetOneCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DictionarySetOneCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct SetOneOffer {std::size_t left,right;int price;}; // [left,right)
struct SetOneAnswer {std::int64_t cost;std::vector<std::size_t> ids;};
// Each offer sets all bits in its interval to one; prices are nonnegative.
inline std::optional<SetOneAnswer> dictionary_set_one_cover(
        std::span<const int> p,std::span<const int> q,std::span<const SetOneOffer> offers) {
    const auto n=p.size();
    if(n!=q.size()) return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max())/2) throw std::length_error("sequence too long");
    std::vector<std::size_t> need(n+1),bad(n+1);
    for(std::size_t i=0;i<n;++i) {
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i]) return std::nullopt;
        need[i+1]=need[i]+(p[i]!=q[i]);bad[i+1]=bad[i]+(q[i]==0);
    }
    using E=std::tuple<std::size_t,std::size_t,std::size_t>;
    std::vector<E> valid;
    for(std::size_t i=0;i<offers.size();++i) {
        const auto [l,r,c]=offers[i];
        if(l>r || r>n || c<0) return std::nullopt;
        if(bad[l]==bad[r] && need[l]<need[r]) valid.emplace_back(need[r],need[l],i);
    }
    std::sort(valid.begin(),valid.end());
    const auto k=need[n];std::size_t base=1;while(base<k+1) base*=2;
    constexpr auto INF=std::numeric_limits<std::int64_t>::max();
    using D=std::pair<std::int64_t,std::size_t>;
    std::vector<D> tree(2*base,{INF,0});
    std::vector<std::pair<std::size_t,std::size_t>> prev(k+1);
    auto set=[&](std::size_t i,std::int64_t d) {
        auto v=base+i;tree[v]={d,i};
        while(v>1) {v/=2;tree[v]=std::min(tree[2*v],tree[2*v+1]);}
    };
    auto query=[&](std::size_t l,std::size_t r) {
        D a{INF,0};
        for(l+=base,r+=base;l<r;l/=2,r/=2) {
            if(l%2) a=std::min(a,tree[l++]);
            if(r%2) a=std::min(a,tree[--r]);
        }
        return a;
    };
    set(0,0);
    for(const auto& [r,l,id]:valid) {
        auto [d,j]=query(l,r);
        if(d!=INF && d+offers[id].price<tree[base+r].first) {
            set(r,d+offers[id].price);prev[r]={j,id};
        }
    }
    if(tree[base+k].first==INF) return std::nullopt;
    SetOneAnswer ans{tree[base+k].first,{}};
    for(auto v=k;v;){auto [j,id]=prev[v];ans.ids.push_back(id);v=j;}
    std::reverse(ans.ids.begin(),ans.ids.end());return ans;
}
}  // namespace eez::daily
