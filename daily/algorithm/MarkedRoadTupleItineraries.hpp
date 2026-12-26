#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRoadTupleItineraries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRoadTupleItineraries.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint32_t marked_road_tuple_itineraries(const std::vector<int>& p,const std::vector<int>& marked,std::uint64_t k,std::uint32_t mod) {
    using namespace transport_detail;
    Tree t(p); check(p.size()==marked.size() && mod); bits(marked);check(!marked[t.root]);
    if(k<=1)return 0;
    std::vector<int> root(t.n),cnt(t.n);
    for(int v:t.order){root[v]=(v==t.root || marked[v])?v:root[p[v]]; ++cnt[root[v]];}
    auto pw=[&](U x) {U a=1%mod; x%=mod;for(U e=k;e;e/=2){if(e%2)a=a*x%mod; x=x*x%mod;}return a;};
    U ans=pw(t.n);
    for(int s:cnt) if(s) ans=(ans+mod-pw(s))%mod;
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
