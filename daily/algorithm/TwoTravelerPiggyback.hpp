#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTravelerPiggyback.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTravelerPiggyback.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t,int>> two_traveler_piggyback(int n,
      std::span<const std::pair<int,int>> roads,int a,int b,int t,std::uint32_t ca,std::uint32_t cb,std::uint32_t joint){
    using namespace transport_detail;auto valid=[&](int v){return v>=0&&v<n;};
    check(valid(a)&&valid(b)&&valid(t));std::vector<std::vector<int>> g(n);
    for(auto [u,v]:roads){check(valid(u)&&valid(v));g[u].push_back(v);g[v].push_back(u);}
    auto bfs=[&](int s){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);
        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}return d;};
    auto x=bfs(a),y=bfs(b),z=bfs(t);if(x[t]<0||y[t]<0)return {};
    std::pair<U,int> best{U(x[t])*ca+U(y[t])*cb,t};
    for(int i=0;i<n;++i)if(x[i]>=0){
        U apart=U(x[i])*ca+U(y[i])*cb,shared=U(z[i])*joint;
        if(shared>std::numeric_limits<U>::max()-apart)continue;
        best=std::min(best,std::pair{apart+shared,i});
    }
    return best;
}
} // namespace eez::daily
