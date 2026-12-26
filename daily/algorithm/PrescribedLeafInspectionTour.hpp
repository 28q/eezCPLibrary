#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLeafInspectionTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLeafInspectionTour.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<int>> prescribed_leaf_inspection_tour(const std::vector<int>&parent,const std::vector<int>&leaves){
    using namespace transport_detail;if(parent.empty()){check(leaves.empty());return std::vector<int>{};}Tree t(parent);int n=t.n,count=size(leaves.size());
    std::vector<int>lo(n,count),hi(n,-1),num(n);for(int i=0;i<count;++i){int v=leaves[i];check(v>=0&&v<n&&t.child[v].empty()&&num[v]==0);lo[v]=hi[v]=i;num[v]=1;}
    for(int i=0;i<n;++i)if(t.child[i].empty())check(num[i]==1);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v]){num[v]+=num[u];lo[v]=std::min(lo[v],lo[u]);hi[v]=std::max(hi[v],hi[u]);}
        if(hi[v]-lo[v]+1!=num[v])return std::nullopt;
        std::sort(t.child[v].begin(),t.child[v].end(),[&](int a,int b){return lo[a]<lo[b];});}
    std::vector<int>route{t.root};std::vector<std::pair<int,std::size_t>>stack{{t.root,0}};while(!stack.empty()){auto&[v,i]=stack.back();
        if(i<t.child[v].size()){int u=t.child[v][i++];route.push_back(u);stack.emplace_back(u,0);}
        else{stack.pop_back();if(!stack.empty())route.push_back(stack.back().first);}}
    return route;
}
} // namespace eez::daily
