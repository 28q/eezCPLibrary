#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricTreeActivationTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricTreeActivationTimes.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::uint64_t> asymmetric_tree_activation_times(const std::vector<int>& p,const std::vector<std::uint32_t>& delay){
    using namespace transport_detail;Tree t(p);check(p.size()==delay.size());std::vector<U> down(t.n),second(t.n),up(t.n),finish(t.n);std::vector<int> best(t.n,-1);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v]){
        U time=delay[u]+down[u];if(time>down[v]){second[v]=down[v];down[v]=time;best[v]=u;}else second[v]=std::max(second[v],time);}}
    for(int v:t.order){finish[v]=std::max(up[v],down[v]);for(int u:t.child[v])up[u]=U(delay[v])+std::max(up[v],u==best[v]?second[v]:down[v]);}
    return finish;
}
} // namespace eez::daily
