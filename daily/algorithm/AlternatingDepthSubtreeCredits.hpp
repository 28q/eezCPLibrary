#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDepthSubtreeCredits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeCredits.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/DualSegmentTree.hpp"
#include <functional>

namespace eez::daily {
class AlternatingDepthSubtreeCredits {
    using S=long long;transport_detail::Tree t;transport_detail::Preorder po;
    DualSegmentTree<S,S,std::plus<S>,std::plus<S>> delta;std::vector<std::int32_t> base;int updates=0;
    void valid(int v)const{transport_detail::check(0<=v&&v<t.n);}
public:
    AlternatingDepthSubtreeCredits(std::span<const int> p,std::span<const std::int32_t> init):t(p),po(t),
        delta(std::vector<S>(p.size()),std::plus<S>{},std::plus<S>{}),base(init.begin(),init.end()){transport_detail::check(base.size()==p.size());}
    void add(int u,std::int32_t x){valid(u);if(updates==std::numeric_limits<int>::max())throw std::length_error("subtree credit updates");
        ++updates;delta.apply(po.first[u],po.past[u],t.depth[u]%2?-S(x):S(x));}
    S get(int u)const{valid(u);S x=delta.get(po.first[u]);return base[u]+(t.depth[u]%2?-x:x);}
};
} // namespace eez::daily
