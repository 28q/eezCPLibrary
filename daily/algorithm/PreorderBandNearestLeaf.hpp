#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreorderBandNearestLeaf.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PreorderBandNearestLeaf.hpp.html
#include "detail/TransportPreorder.hpp"
#include "../data-structure/LazySegmentTree.hpp"
#include <optional>
#include <functional>

namespace eez::daily {
struct PreorderLeafQuery{int station,first,past;};
inline std::vector<std::optional<std::pair<std::int64_t,int>>> preorder_band_nearest_leaf(const std::vector<int>& p,const std::vector<std::uint32_t>& length,const std::vector<PreorderLeafQuery>& queries){
    using namespace transport_detail;Tree t(p);Preorder e(t);check(p.size()==length.size());int count=size(queries.size());using I=std::int64_t;using S=std::pair<I,int>;S none{std::numeric_limits<I>::max(),-1};
    std::vector<I> depth(t.n);std::vector<S> leaves(t.n,none);for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+length[v];if(t.child[v].empty())leaves[e.first[v]]={depth[v],v};}
    auto op=[](S a,S b){return std::min(a,b);};auto map=[](I z,S a){if(a.second>=0)a.first+=z;return a;};std::plus<I> compose;
    LazySegmentTree<S,I,decltype(op),decltype(map),decltype(compose)> seg(std::move(leaves),none,op,map,compose);
    std::vector<std::vector<int>> ask(t.n);for(int i=0;i<count;++i){auto[v,l,r]=queries[i];check(v>=0 && v<t.n && l>=0 && l<=r && r<=t.n);ask[v].push_back(i);}
    std::vector<std::optional<S>> ans(count);
    auto move=[&](int v,I d){seg.apply(0,e.first[v],d);seg.apply(e.first[v],e.past[v],-d);seg.apply(e.past[v],t.n,d);};
    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();
        if(out){if(p[v]>=0)move(v,-I(length[v]));continue;}if(p[v]>=0)move(v,length[v]);
        for(int i:ask[v]){auto z=seg.fold(queries[i].first,queries[i].past);if(z.second>=0)ans[i]=z;}
        st.emplace_back(v,true);for(int u:t.child[v])st.emplace_back(u,false);}
    return ans;
}
} // namespace eez::daily
