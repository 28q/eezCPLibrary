#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownstreamFillUpstreamDrain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DownstreamFillUpstreamDrain.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/DualSegmentTree.hpp"

namespace eez::daily {
class DownstreamFillUpstreamDrain {
    using U=std::uint64_t;struct Max{U operator()(U a,U b)const{return std::max(a,b);}};
    transport_detail::Preorder po;DualSegmentTree<U,U,Max,Max> wet;SegmentTree<U,Max> dry;U timer=0;
    void valid(int v)const{transport_detail::check(v>=0&&std::size_t(v)<po.first.size());}
    U tick(){timer=transport_detail::add(timer,1);return timer;}
public:
    explicit DownstreamFillUpstreamDrain(std::span<const int> p):po(transport_detail::Tree(p)),wet(std::vector<U>(p.size()),Max{},Max{}),dry(p.size(),0,Max{}){}
    void fill(int v){valid(v);wet.apply(po.first[v],po.past[v],tick());}
    void drain(int v){valid(v);dry.set(po.first[v],tick());}
    bool full(int v)const{valid(v);return wet.get(po.first[v])>dry.fold(po.first[v],po.past[v]);}
};
} // namespace eez::daily
