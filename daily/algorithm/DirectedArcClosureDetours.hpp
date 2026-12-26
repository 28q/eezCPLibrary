#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectedArcClosureDetours.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectedArcClosureDetours.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
inline std::vector<int> directed_arc_detours(int n,std::span<const std::pair<int,int>> arcs,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());
    std::vector<std::vector<int>> g(n);for(int i=0;i<m;++i){auto [u,v]=arcs[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(i);}
    std::vector<int>via(n,-1);
    auto bfs=[&](int ban){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);
        while(!q.empty()){int u=q.front();q.pop();if(u==t)break;
            for(int i:g[u]){int v=arcs[i].second;if(i!=ban&&d[v]<0){d[v]=d[u]+1;if(ban==-1)via[v]=i;q.push(v);}}}return d[t];};
    int original=bfs(-1);std::vector<int>ans(m,original);
    if(original>=0)for(int v=t;v!=s;v=arcs[via[v]].first)ans[via[v]]=bfs(via[v]);
    return ans;
}
} // namespace eez::daily
