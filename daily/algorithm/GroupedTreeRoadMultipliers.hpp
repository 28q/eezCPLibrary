#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedTreeRoadMultipliers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedTreeRoadMultipliers.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint32_t grouped_tree_road_multipliers(const std::vector<int>&parent,std::vector<std::uint32_t>factors,std::uint32_t mod=1000000007){
    using namespace transport_detail;check(mod>0);for(auto x:factors)check(x>=2);Tree t(parent);check(t.n>=2);
    std::vector<int>sz(t.n,1);std::vector<U>contrib;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(parent[v]>=0){contrib.push_back(U(sz[v])*(t.n-sz[v]));sz[parent[v]]+=sz[v];}}
    std::sort(contrib.begin(),contrib.end());std::sort(factors.begin(),factors.end());std::size_t e=contrib.size(),m=factors.size(),ones=e>m?e-m:0;U out=0;
    for(std::size_t i=0;i<e;++i){U mult=1;if(i>=ones){std::size_t j=i-ones;if(i+1==e){for(;j<m;++j)mult=(mult*factors[j])%mod;}else mult=factors[j];}
        out=(out+(contrib[i]%mod)*mult)%mod;}
    return static_cast<std::uint32_t>(out);
}
} // namespace eez::daily
