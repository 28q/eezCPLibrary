#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopRootShortcutCoverage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopRootShortcutCoverage.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct TwoHopRootShortcutCoverage {
    static std::vector<int> endpoints(std::span<const int> p){
        transport_detail::Tree t(p);std::vector<bool> covered(t.n);std::vector<int>a;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.depth[v]<=2||covered[v])continue;int u=p[v];a.push_back(u);
            covered[u]=covered[p[u]]=true;for(int w:t.child[u])covered[w]=true;}
        return a;
    }
};
} // namespace eez::daily
