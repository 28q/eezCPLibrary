#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuccessiveBarnClosures.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SuccessiveBarnClosures.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
inline std::vector<bool> successive_barn_closures(int n,const std::vector<std::pair<int,int>>&roads,const std::vector<int>&order){
    using namespace transport_detail;check(n>=0&&size(order.size())==n);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}
    UnionFind uf(n);std::vector<bool>open(n),connected(n);int parts=0;
    for(int i=n-1;i>=0;--i){int v=order[i];check(v>=0&&v<n&&!open[v]);open[v]=true;++parts;
        for(int w:g[v])if(open[w]&&uf.merge(v,w))--parts;
        connected[i]=parts==1;}
    return connected;
}
} // namespace eez::daily
