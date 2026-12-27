#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableDownwardAndDepotRoads.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableDownwardAndDepotRoads.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/LazySegmentTree.hpp"
#include <functional>

namespace eez::daily {
class EditableDownwardAndDepotRoads{
    using I=std::int64_t;struct S{I depth,key;};struct Min{S operator()(S a,S b) const{return {std::min(a.depth,b.depth),std::min(a.key,b.key)};}};
    static constexpr I inf=std::numeric_limits<I>::max();
    struct Add{S operator()(I d,S a) const{if(a.depth!=inf)a.depth+=d;if(a.key!=inf)a.key+=d;return a;}};
    using Seg=LazySegmentTree<S,I,Min,Add,std::plus<I>>;transport_detail::Tree tree_;transport_detail::Preorder order_;std::vector<std::uint32_t> down_,back_;Seg seg_;
    void check_node(int v) const{transport_detail::check(v>=0 && v<tree_.n);}
    static Seg make(const transport_detail::Tree& t,const transport_detail::Preorder& e,const std::vector<int>& p,const std::vector<std::uint32_t>& w,const std::vector<std::uint32_t>& b){
        transport_detail::check(p.size()==w.size() && p.size()==b.size());std::vector<I> depth(p.size());std::vector<S> init(p.size());
        for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+w[v];init[e.first[v]]={depth[v],depth[v]+(p[v]<0?0:b[v])};}return Seg(std::move(init),{inf,inf},Min{},Add{},std::plus<I>{});}
public:
    EditableDownwardAndDepotRoads(const std::vector<int>& p,std::vector<std::uint32_t> down,std::vector<std::uint32_t> back):tree_(p),order_(tree_),down_(std::move(down)),back_(std::move(back)),seg_(make(tree_,order_,p,down_,back_)){}
    void set_down(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);seg_.apply(order_.first[v],order_.past[v],I(fee)-down_[v]);down_[v]=fee;}
    void set_back(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);I depth=seg_.get(order_.first[v]).depth;seg_.set(order_.first[v],{depth,depth+fee});back_[v]=fee;}
    std::uint64_t fare(int s,int t){check_node(s);check_node(t);I x=seg_.get(order_.first[s]).depth,y=seg_.get(order_.first[t]).depth;
        if(order_.contains(s,t))return static_cast<std::uint64_t>(y-x);
        return static_cast<std::uint64_t>(seg_.fold(order_.first[s],order_.past[s]).key-x)+static_cast<std::uint64_t>(y);}
};
} // namespace eez::daily
