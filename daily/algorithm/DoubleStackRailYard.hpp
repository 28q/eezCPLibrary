#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleStackRailYard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleStackRailYard.hpp.html
#include "detail/YardRanks.hpp"
namespace eez::daily {
struct DoubleStackRailAction {int source,stack;bool push;};
inline std::optional<std::vector<DoubleStackRailAction>> double_stack_rail_yard(
        std::span<const int> arrival,std::span<const int> departure) {
    auto r=transport_detail::ranks(arrival,departure);if(!r)return std::nullopt;
    const auto& a=*r;const int n=static_cast<int>(a.size());std::vector<int> suffix(std::size_t(n)+1,n),color(n,-1);
    std::vector<std::vector<int>> g(n);
    for(int i=n;i--;)suffix[i]=std::min(a[i],suffix[i+1]);
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)
        if(suffix[j+1]<a[i] && a[i]<a[j]){g[i].push_back(j);g[j].push_back(i);}
    for(int i=0;i<n;++i)if(color[i]==-1){
        color[i]=0;std::vector<int> q{i};for(std::size_t k=0;k<q.size();++k)for(int v:g[q[k]]){
            if(color[v]<0){color[v]=1-color[q[k]];q.push_back(v);}
            else if(color[v]==color[q[k]])return std::nullopt;
        }
    }
    std::vector<int> st[2];std::vector<DoubleStackRailAction> ans;int need=0;
    for(int i=0;i<n;++i){
        int c=color[i];st[c].push_back(i);ans.push_back({i,c,true});
        for(;;){
            int h=-1;for(int s=0;s<2;++s)if(!st[s].empty() && a[st[s].back()]==need){h=s;break;}
            if(h<0)break;
            ans.push_back({st[h].back(),h,false});st[h].pop_back();++need;
        }
    }
    if(need<n)return std::nullopt;
    return ans;
}
}
