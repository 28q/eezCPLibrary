#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTreeToLineRewires.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTreeToLineRewires.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <tuple>
#include <utility>

namespace eez::daily {
struct RewireToLine {int old_u,old_v,new_u,new_v;};
inline std::vector<RewireToLine> minimum_tree_to_line_rewires(const std::vector<int>& p){
    using namespace transport_detail;
    Tree t(p);std::vector<std::array<int,2>> dp(t.n),pick(t.n,{-1,-1});
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,base=0,k=0;
        for(int u:t.child[v]){base+=dp[u][0];int gain=1+dp[u][1]-dp[u][0];
            if(gain>0 && k<2)pick[v][k++]=u;}
        dp[v]={base+k,base+(k>0)};
    }
    std::vector<int> kept(t.n);std::vector<std::vector<int>> path(t.n);
    for(int v:t.order){int cap=2-kept[v];for(int j=0;j<cap;++j){
        int u=pick[v][j];if(u<0)break;kept[u]=1;path[v].push_back(u);path[u].push_back(v);
    }}
    using P=std::pair<int,int>;std::vector<int> id(t.n,-1);std::vector<P> ends;
    for(int r=0;r<t.n;++r)if(id[r]<0 && path[r].size()<=1){
        int prev=-1,v=r,c=size(ends.size());for(;;){id[v]=c;int next=-1;for(int u:path[v])if(u!=prev)next=u;
            if(next==-1)break;
            prev=v;v=next;
        }
        ends.emplace_back(r,v);
    }
    std::vector<std::vector<std::tuple<int,int,int>>> adj(ends.size());
    for(int v:t.order)if(v!=t.root && !kept[v]){int u=p[v],a=id[u],b=id[v];adj[a].emplace_back(b,u,v);adj[b].emplace_back(a,v,u);}
    std::vector<int> par(ends.size(),-1),q{0};int tail=ends[0].second;std::vector<RewireToLine> out;
    for(std::size_t i=0;i<q.size();++i){int a=q[i];for(auto [b,u,v]:adj[a])if(b!=par[a]){
        par[b]=a;q.push_back(b);out.push_back({u,v,tail,ends[b].first});tail=ends[b].second;
    }}
    return out;
}
} // namespace eez::daily
