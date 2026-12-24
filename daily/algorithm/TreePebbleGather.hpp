#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePebbleGather.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePebbleGather.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct TreePebbleGather {std::uint64_t collected;std::vector<std::uint64_t> trips;};
// Consume k[v] units at v and create one unit at its parent.
inline TreePebbleGather tree_pebble_gather(std::span<const int> parent,
        std::span<const std::uint64_t> stock,std::span<const std::uint64_t> k) {
    using namespace transport_detail;
    Tree t(parent);check(stock.size()==parent.size() && k.size()==stock.size());
    // Work with quotients and remainders, so a child with k>1 can temporarily
    // hold more than UINT64_MAX without an intermediate stock overflow.
    std::vector<U> carry(t.n),rem(t.n);
    auto insert=[&](int v,U amount){
        if(v==t.root){carry[v]=add(carry[v],amount);return;}
        check(k[v]!=0);carry[v]=add(carry[v],amount/k[v]);const U r=amount%k[v];
        if(r>=k[v]-rem[v]){carry[v]=add(carry[v],1);rem[v]=r-(k[v]-rem[v]);}
        else rem[v]+=r;
    };
    for(int v=0;v<t.n;++v) insert(v,stock[v]);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(*it!=t.root)insert(parent[*it],carry[*it]);
    const U all=carry[t.root];carry[t.root]=0;return {all,std::move(carry)};
}
}
