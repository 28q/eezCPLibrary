#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeTreeFloodFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeTreeFloodFlips.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline int monochrome_tree_flood_flips(const std::vector<int>& p,const std::vector<int>& color) {
    using namespace transport_detail;
    Tree t(p);check(p.size()==color.size());bits(color);
    std::vector<int> down(t.n);int diameter=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){
        int v=*it;
        for(int u:t.child[v]){int z=down[u]+(color[u]!=color[v]);diameter=std::max(diameter,down[v]+z);down[v]=std::max(down[v],z);}
    }
    return diameter/2+diameter%2;
}
} // namespace eez::daily
