#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoadBreakPairLoss.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadBreakPairLoss.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/Lowlink.hpp"
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t,int> single_road_break_pair_loss(int n,const std::vector<std::pair<int,int>>& edges){
    using namespace transport_detail;check(n>0);size(edges.size());Lowlink low(n,edges);int c=size(low.groups.size());std::vector<std::vector<std::pair<int,int>>> g(c);
    for(auto[a,b,id]:low.bridge_forest){g[a].emplace_back(b,static_cast<int>(id));g[b].emplace_back(a,static_cast<int>(id));}
    std::vector<int> order{0},p(c,-1),id(c,-1);p[0]=0;for(std::size_t i=0;i<order.size();++i)for(auto[u,e]:g[order[i]])if(p[u]<0){p[u]=order[i];id[u]=e;order.push_back(u);}
    check(order.size()==low.groups.size());std::vector<U> sum(c);U loss=0;int chosen=-1;
    for(auto it=order.rbegin();it!=order.rend();++it){int v=*it;sum[v]+=low.groups[v].size();if(v==0)continue;U l=sum[v]*(U(n)-sum[v]);
        if(l>loss){loss=l;chosen=id[v];}sum[p[v]]+=sum[v];}
    return {U(n)*(n-1)/2-loss,chosen};
}
} // namespace eez::daily
