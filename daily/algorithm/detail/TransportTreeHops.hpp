#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportTreeHops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html
#include "TransportTree.hpp"

namespace eez::daily::transport_detail {
struct TreeHops {std::vector<int> distance,order;};
inline TreeHops tree_hops(const Tree& t,const std::vector<int>& parent,int start) {
    check(start>=0 && start<t.n);
    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;
    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];
        auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};
        visit(parent[v]);for(int u:t.child[v])visit(u);
    }
    return result;
}
}
