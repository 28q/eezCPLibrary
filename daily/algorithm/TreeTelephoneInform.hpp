#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeTelephoneInform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeTelephoneInform.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
struct TreeTelephoneSchedule {int rounds; std::vector<std::tuple<int,int,int>> calls;};
// One informed vertex calls at most one neighbor per synchronous round.
inline TreeTelephoneSchedule tree_telephone_inform(std::span<const int> parent,
        std::span<const int> required) {
    using namespace transport_detail;
    Tree t(parent);check(required.size()==parent.size());bits(required);
    std::vector<int> tail(t.n,-1),start(t.n);
    for(auto it=t.order.rbegin();it!=t.order.rend();++it) {
        int v=*it,slot=0;auto& ch=t.child[v];
        std::sort(ch.begin(),ch.end(),[&](int a,int b){return tail[a]>tail[b];});
        if(required[v])tail[v]=0;
        for(int u:ch)if(tail[u]>=0)tail[v]=std::max(tail[v],++slot+tail[u]);
    }
    TreeTelephoneSchedule ans{std::max(0,tail[t.root]),{}};
    for(int v:t.order) {
        int slot=0;for(int u:t.child[v])if(tail[u]>=0){
            start[u]=start[v]+(++slot);
            ans.calls.emplace_back(start[u],v,u);
        }
    }
    return ans; // calls carry one-based round numbers; order is not chronological
}
}
