#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PositiveComponentPeeling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PositiveComponentPeeling.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct PositivePeel{std::size_t left,right;int amount;};
// On a maximal positive component, subtract its current minimum everywhere.
inline std::optional<std::vector<PositivePeel>> positive_component_peeling(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    const auto n=p.size();std::vector<PositivePeel> ans;if(!n)return ans;
    std::vector<std::size_t> lc(n,n),rc(n,n),st;std::vector<int> d(n);
    for(std::size_t i=0;i<n;++i){
        if(q[i]<0 || p[i]<q[i])return std::nullopt;
        d[i]=p[i]-q[i];auto last=n;
        while(!st.empty() && p[st.back()]>p[i]){last=st.back();st.pop_back();}
        if(!st.empty())rc[st.back()]=i;
        lc[i]=last;st.push_back(i);
    }
    const auto root=st.front();std::vector<std::size_t> order{root},lo(n),hi(n);
    std::vector<int> mn=d,mx=d;
    for(std::size_t k=0;k<order.size();++k){
        const auto x=order[k];
        if(lc[x]!=n)order.push_back(lc[x]);
        if(rc[x]!=n)order.push_back(rc[x]);
    }
    for(auto it=order.rbegin();it!=order.rend();++it){
        const auto x=*it;lo[x]=x;hi[x]=x+1;
        for(auto y:{lc[x],rc[x]})if(y!=n){
            lo[x]=std::min(lo[x],lo[y]);hi[x]=std::max(hi[x],hi[y]);
            mn[x]=std::min(mn[x],mn[y]);mx[x]=std::max(mx[x],mx[y]);
        }
    }
    std::vector<std::pair<std::size_t,int>> todo{ {root,0} };
    while(!todo.empty()){
        const auto [x,base]=todo.back();todo.pop_back();
        if(mn[x]==base && mx[x]==base)continue;
        if(q[x]!=0)return std::nullopt;
        if(p[x]>base)ans.push_back({lo[x],hi[x],p[x]-base});
        for(auto y:{rc[x],lc[x]})if(y!=n)todo.emplace_back(y,p[x]);
    }
    return ans;
}
}  // namespace eez::daily
