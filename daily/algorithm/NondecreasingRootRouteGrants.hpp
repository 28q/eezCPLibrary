#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingRootRouteGrants.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingRootRouteGrants.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct RootRouteGrants{std::vector<int> ends;std::vector<std::uint32_t> balance;};
inline RootRouteGrants nondecreasing_root_route_grants(const std::vector<int>& p,const std::vector<std::uint32_t>& low,const std::vector<std::uint32_t>& high){
    using namespace transport_detail;Tree t(p);check(low.size()==p.size() && high.size()==p.size());RootRouteGrants out{{},std::vector<std::uint32_t>(p.size())};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;check(low[v]<=high[v]);U sum=0;for(int u:t.child[v])sum+=out.balance[u];
        if(sum<low[v]){out.ends.push_back(v);out.balance[v]=high[v];}else out.balance[v]=static_cast<std::uint32_t>(std::min<U>(high[v],sum));}
    return out;
}
} // namespace eez::daily
