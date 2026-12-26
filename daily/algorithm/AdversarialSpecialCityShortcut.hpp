#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialSpecialCityShortcut.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialSpecialCityShortcut.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
struct SpecialCityRoad{int distance,a,b;};
inline SpecialCityRoad adversarial_special_city_shortcut(int n,const std::vector<std::pair<int,int>>&roads,std::vector<int>special,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&special.size()>=2);std::vector<bool>seen(n);
    for(int v:special){check(v>=0&&v<n&&!seen[v]);seen[v]=true;}std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){
        check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}
    auto bfs=[&](int st){std::vector<int>d(n,-1),q{st};d[st]=0;for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(d[u]<0){d[u]=d[q[i]]+1;q.push_back(u);}return d;};
    auto a=bfs(s),b=bfs(t);for(int x:a)check(x>=0);
    std::sort(special.begin(),special.end(),[&](int x,int y){int dx=a[x]-b[x],dy=a[y]-b[y];return dx!=dy?dx<dy:x<y;});
    int top=special[0];SpecialCityRoad out{-1,-1,-1};for(std::size_t i=1;i<special.size();++i){int v=special[i];int val=static_cast<int>(std::min<std::int64_t>(a[t],std::int64_t(a[top])+1+b[v]));
        if(val>out.distance)out={val,top,v};
        if(a[v]>a[top])top=v;}
    return out;
}
} // namespace eez::daily
