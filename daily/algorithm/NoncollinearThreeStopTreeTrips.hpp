#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncollinearThreeStopTreeTrips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoncollinearThreeStopTreeTrips.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t noncollinear_three_stop_tree_trips(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);std::vector<U> sub(t.n,1);for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)sub[p[*it]]+=sub[*it];
    U ans=0;for(int v:t.order){U seen=U(t.n)-sub[v],pairs=0;for(int u:t.child[v]){U s=sub[u];
            if(pairs>(std::numeric_limits<U>::max()-ans)/s)throw std::overflow_error("three-stop count");
            ans+=pairs*s;pairs+=seen*s;seen+=s;}}return ans;
}
} // namespace eez::daily
