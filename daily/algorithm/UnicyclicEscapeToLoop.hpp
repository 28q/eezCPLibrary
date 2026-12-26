#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnicyclicEscapeToLoop.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnicyclicEscapeToLoop.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
inline bool unicyclic_escape_to_loop(int n,std::vector<std::pair<int,int>>road,int pursuer,int runner){
    using namespace transport_detail;check(n>=3&&size(road.size())==n&&pursuer>=0&&pursuer<n&&runner>=0&&runner<n);
    for(auto&[a,b]:road){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);if(a>b)std::swap(a,b);}
    std::sort(road.begin(),road.end());check(std::adjacent_find(road.begin(),road.end())==road.end());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);
    for(auto[a,b]:road){g[a].push_back(b);g[b].push_back(a);++deg[a];++deg[b];}
    auto distances=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return d;};
    auto dr=distances(runner),dp=distances(pursuer);for(int d:dr)check(d>=0);
    std::queue<int>leaves;for(int i=0;i<n;++i)if(deg[i]==1)leaves.push(i);
    while(!leaves.empty()){int v=leaves.front();leaves.pop();deg[v]=0;for(int w:g[v])if(deg[w]>0&&--deg[w]==1)leaves.push(w);}
    int gate=-1;for(int i=0;i<n;++i)if(deg[i]>0&&(gate<0||dr[i]<dr[gate]))gate=i;
    return dr[gate]<dp[gate];
}
} // namespace eez::daily
