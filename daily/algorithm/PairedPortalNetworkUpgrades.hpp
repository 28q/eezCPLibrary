#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedPortalNetworkUpgrades.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedPortalNetworkUpgrades.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <array>
#include <numeric>
#include <optional>

namespace eez::daily {
struct FourPortalStation{std::array<int,4>portal;std::uint32_t price;};
struct PortalUpgradePlan{std::uint64_t cost;std::vector<int>stations;};
inline std::optional<PortalUpgradePlan> paired_portal_network_upgrades(const std::vector<FourPortalStation>&stations){
    using namespace transport_detail;int n=size(stations.size());if(n>std::numeric_limits<int>::max()/2)throw std::length_error("portal count");int m=2*n;
    std::vector<int>count(m);UnionFind uf(m);for(auto st:stations){auto p=st.portal;for(int i=0;i<4;++i){
            check(p[i]>=0&&p[i]<m&&count[p[i]]<2);for(int j=0;j<i;++j)check(p[i]!=p[j]);++count[p[i]];}
        uf.merge(p[0],p[1]);uf.merge(p[2],p[3]);}
    for(int x:count)check(x==2);
    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int i,int j){
        return stations[i].price!=stations[j].price?stations[i].price<stations[j].price:i<j;});
    PortalUpgradePlan r{0,{}};for(int i:order){auto st=stations[i];if(uf.merge(st.portal[0],st.portal[2])){r.cost+=st.price;r.stations.push_back(i);}}
    if(n&&uf.component_count()!=1)return std::nullopt;
    return r;
}
} // namespace eez::daily
