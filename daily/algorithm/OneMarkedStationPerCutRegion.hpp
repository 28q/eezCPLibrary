#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneMarkedStationPerCutRegion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneMarkedStationPerCutRegion.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
inline std::uint32_t one_marked_station_per_cut_region(const std::vector<int>& p,const std::vector<int>& marked,std::uint32_t mod){
    using namespace transport_detail;Tree t(p);check(p.size()==marked.size() && mod>0);bits(marked);
    std::vector<std::array<U,2>> f(t.n);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;f[v][marked[v]]=1%mod;
        for(int u:t.child[v]){auto [a,b]=f[v];auto [c,d]=f[u];U sum=(c+d)%mod;
            f[v]={a*sum%mod,((b*sum)%mod+(a*d)%mod)%mod};}}
    return static_cast<std::uint32_t>(f[t.root][1]);
}
} // namespace eez::daily
