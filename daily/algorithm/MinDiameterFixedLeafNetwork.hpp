#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinDiameterFixedLeafNetwork.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinDiameterFixedLeafNetwork.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct MinDiameterFixedLeafNetwork {
    struct Plan{int diameter;std::vector<std::pair<int,int>> edges;};
    static Plan build(int n,int leaves){
        transport_detail::check(n>=3&&2<=leaves&&leaves<n);int q=(n-1)/leaves,r=(n-1)%leaves;Plan a{2*q+(r>0)+(r>1),{}};
        int next=1;for(int i=0;i<leaves;++i){int u=0;for(int j=0;j<q+(i<r);++j){a.edges.emplace_back(u,next);u=next++;}}
        return a;
    }
};
} // namespace eez::daily
