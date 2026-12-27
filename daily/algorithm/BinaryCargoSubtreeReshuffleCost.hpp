#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BinaryCargoSubtreeReshuffleCost.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <array>

namespace eez::daily {
struct BinaryCargoSubtreeReshuffleCost {
    static std::optional<std::uint64_t> solve(std::span<const int> p,std::span<const std::uint32_t> price,std::span<const int> a,std::span<const int> b){
        using namespace transport_detail;Tree t(p);check(p.size()==price.size()&&p.size()==a.size()&&p.size()==b.size());bits(a);bits(b);
        std::vector<std::uint32_t> cheap(price.begin(),price.end());std::vector<std::array<int,2>> miss(t.n);
        for(int u:t.order){if(p[u]>=0)cheap[u]=std::min(cheap[u],cheap[p[u]]);if(a[u]!=b[u])++miss[u][a[u]];}
        U total=0;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,k=std::min(miss[v][0],miss[v][1]);total+=2*U(k)*cheap[v];
            miss[v][0]-=k;miss[v][1]-=k;if(p[v]>=0)for(int j=0;j<2;++j)miss[p[v]][j]+=miss[v][j];}
        if(miss[t.root][0]||miss[t.root][1])return {};
        return total;
    }
};
} // namespace eez::daily
