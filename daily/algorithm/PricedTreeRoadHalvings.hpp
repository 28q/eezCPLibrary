#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedTreeRoadHalvings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedTreeRoadHalvings.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <functional>

namespace eez::daily {
inline std::uint64_t priced_tree_road_halvings(const std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<int>& price,std::uint64_t budget){
    using namespace transport_detail;
    Tree t(p);check(length.size()==p.size() && price.size()==p.size() && !length[t.root] && !price[t.root]);
    std::vector<U> leaves(t.n);std::array<std::vector<U>,2> savings;U total=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
        if(t.child[v].empty())leaves[v]=1;
        if(v==t.root)continue;
        leaves[p[v]]+=leaves[v];check(price[v]==1 || price[v]==2);U w=length[v];total=add(total,w*leaves[v]);
        for(;w;w/=2)savings[price[v]-1].push_back((w-w/2)*leaves[v]);
    }
    if(total<=budget)return 0;
    U target=total-budget;
    for(auto& a:savings){std::sort(a.begin(),a.end(),std::greater<U>());U sum=0;
        for(auto& x:a){U inc=x;x=sum;sum+=inc;}a.push_back(sum);}
    U best=std::numeric_limits<U>::max();const auto& a=savings[0];const auto& b=savings[1];
    for(std::size_t i=0;i<b.size();++i){U remaining=target> b[i]?target-b[i]:0;auto it=std::lower_bound(a.begin(),a.end(),remaining);
        if(it!=a.end())best=std::min(best,2*U(i)+U(it-a.begin()));}
    return best;
}
} // namespace eez::daily
