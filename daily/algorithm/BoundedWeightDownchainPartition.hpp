#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedWeightDownchainPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedWeightDownchainPartition.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<std::vector<int>>> bounded_weight_downchain_partition(const std::vector<int>& p,const std::vector<std::uint32_t>& w,int len,std::uint64_t cap) {
    using namespace transport_detail;
    Tree t(p);check(w.size()==p.size() && len>0);
    for(auto x:w)check(x>0);
    std::vector<int> reach(t.n),next(t.n,-1);std::vector<U> before(t.n);
    std::vector<std::pair<int,U>> stack{{t.root,0}};
    while(!stack.empty()){
        auto [v,s]=stack.back();stack.pop_back();
        if(w[v]>cap)return std::nullopt;
        int d=t.depth[v];before[d]=s;U total=s+w[v],low=total>cap?total-cap:0;
        int first=int(std::lower_bound(before.begin(),before.begin()+d+1,low)-before.begin());
        reach[v]=std::max(first,d-len+1);
        for(int u:t.child[v])stack.emplace_back(u,total);
    }
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){
        int v=*it,choose=-1;
        for(int u:t.child[v])if(reach[u]<=t.depth[v] && (choose<0 || reach[u]<reach[choose]))choose=u;
        if(choose>=0){next[v]=choose;reach[v]=reach[choose];}
    }
    std::vector<std::vector<int>> paths;
    for(int v:t.order)if(v==t.root || next[p[v]]!=v){
        paths.emplace_back();for(int u=v;u!=-1;u=next[u])paths.back().push_back(u);
    }
    return paths;
}
} // namespace eez::daily
