#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTraversalPotionRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTraversalPotionRoute.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct PotionRouteResult {int traversals,collected;};
inline PotionRouteResult minimum_traversal_potion_route(const std::vector<int>& parent,const std::vector<int>& spawn){
    using namespace transport_detail;Tree tree(parent);int leaves=0;
    for(auto& c:tree.child) leaves+=c.empty();
    check(spawn.size()>=static_cast<std::size_t>(leaves));
    for(int v:spawn)check(v>=0&&v<tree.n);
    std::vector<int>freq(tree.n),free(tree.n);for(int i=0;i<leaves;++i)++freq[spawn[i]];
    for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int v=*it;
        free[v]=tree.child[v].empty();for(int w:tree.child[v])free[v]+=free[w];free[v]-=std::min(free[v],freq[v]);}
    return {leaves,leaves-free[tree.root]};
}
} // namespace eez::daily
