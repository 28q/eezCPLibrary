#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestOtherTownTripExpense.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestOtherTownTripExpense.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::vector<std::optional<std::pair<std::uint64_t,int>>> largest_other_town_trip_expense(const std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<std::uint32_t>& fee){
    using namespace transport_detail;Tree t(p);check(p.size()==length.size() && p.size()==fee.size());using Val=std::pair<U,int>;
    std::vector<Val> down(t.n);std::vector<std::optional<Val>> up(t.n),out(t.n);
    auto append=[](Val x,U d){x.first+=d;return x;};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;down[v]={fee[v],v};for(int u:t.child[v])down[v]=std::max(down[v],append(down[u],length[u]));}
    for(int v:t.order){std::optional<Val> first,second;int source=-1;
        auto offer=[&](Val x,int id){if(!first || x>*first){second=first;first=x;source=id;}else if(!second || x>*second)second=x;};
        if(up[v])offer(*up[v],-1);
        for(int u:t.child[v])offer(append(down[u],length[u]),u);
        out[v]=first;offer({fee[v],v},-1);
        for(int u:t.child[v])up[u]=append(source==u?*second:*first,length[u]);}
    return out;
}
} // namespace eez::daily
