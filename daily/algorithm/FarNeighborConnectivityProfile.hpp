#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarNeighborConnectivityProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FarNeighborConnectivityProfile.hpp.html
#include "detail/TransportTreeHops.hpp"

namespace eez::daily {
struct FarNeighborConnectivityProfile {
    static std::vector<int> counts(const std::vector<int>& parent) {
        using namespace transport_detail;Tree t(parent);auto far=[](const auto&d){return static_cast<int>(std::max_element(d.begin(),d.end())-d.begin());};
        auto a=tree_hops(t,parent,far(t.depth)).distance,b=tree_hops(t,parent,far(a)).distance;
        std::vector<int>freq(t.n),answer(t.n);for(int v=0;v<t.n;++v)++freq[std::max(a[v],b[v])];
        int single=0;for(int k=0;k<t.n;++k){single+=freq[k];answer[k]=single+(single<t.n);}return answer;
    }
};
} // namespace eez::daily
