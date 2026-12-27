#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpectedRandomPreorderStationTime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpectedRandomPreorderStationTime.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<std::int64_t> expected_random_preorder_station_time(const std::vector<int>& p){
    using namespace transport_detail;Tree t(p);std::vector<int> size1(t.n,1);for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(p[*it]>=0)size1[p[*it]]+=size1[*it];
    std::vector<std::int64_t> twice(t.n);twice[t.root]=2;for(int v:t.order)if(p[v]>=0)twice[v]=twice[p[v]]+1+size1[p[v]]-size1[v];return twice;
}
} // namespace eez::daily
