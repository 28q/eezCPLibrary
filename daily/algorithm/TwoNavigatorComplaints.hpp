#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoNavigatorComplaints.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoNavigatorComplaints.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct NavigatorRoad{int u,v;std::uint32_t a,b;};
inline int two_navigator_complaints(int n,std::span<const NavigatorRoad> roads,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(roads.size());
    std::vector<std::vector<int>> out(n),back(n);int id=0;
    for(auto [u,v,a,b]:roads){check(u>=0&&u<n&&v>=0&&v<n&&a>0&&b>0);out[u].push_back(id);back[v].push_back(id++);}
    constexpr U inf=std::numeric_limits<U>::max();
    auto sp=[&](const auto& adj,int source,bool reverse,auto weight){
        using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>> q;
        std::vector<U> d(n,inf);d[source]=0;q.emplace(0,source);
        while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;
            for(int j:adj[u]){auto e=roads[j];int v=reverse?e.u:e.v;U y=x+weight(e);
                if(y<d[v]){d[v]=y;q.emplace(y,v);}}
        }return d;
    };
    auto a=sp(back,t,true,[](auto e){return e.a;});
    if(a[s]==inf)return -1;
    auto b=sp(back,t,true,[](auto e){return e.b;});
    auto d=sp(out,s,false,[&](auto e){
        if(a[e.v]==inf)return 2;
        return int(a[e.u]!=a[e.v]+e.a)+int(b[e.u]!=b[e.v]+e.b);
    });
    if(d[t]>static_cast<U>(std::numeric_limits<int>::max()))throw std::overflow_error("navigation penalties");
    return static_cast<int>(d[t]);
}
} // namespace eez::daily
