#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleLoadTreeRegions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleLoadTreeRegions.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
inline std::optional<std::vector<int>> divisible_load_tree_regions(const std::vector<int>& p,const std::vector<std::int64_t>& load,std::uint32_t k){
    using namespace transport_detail;Tree t(p);check(load.size()==p.size() && k>0);
    std::vector<std::int64_t> residue(t.n);std::vector<int> cuts;
    for(int v=0;v<t.n;++v){auto rem=load[v]%static_cast<std::int64_t>(k);residue[v]=rem<0?rem+k:rem;}
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)continue;
        if(residue[v]==0)cuts.push_back(v);
        residue[p[v]]=(residue[p[v]]+residue[v])%k;
    }
    if(residue[t.root]!=0)return std::nullopt;
    return cuts;
}
} // namespace eez::daily
