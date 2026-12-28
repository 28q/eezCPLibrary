#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwiceTraversableTreeRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwiceTraversableTreeRewards.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
class TwiceTraversableTreeRewards {
    using I=std::int64_t;transport_detail::RootIndex q;std::vector<I> closed,up,down;
public:
    TwiceTraversableTreeRewards(const std::vector<int>& p,const std::vector<std::uint32_t>& fare,const std::vector<std::uint32_t>& reward)
        :q(p),closed(p.size()),up(p.size()),down(p.size()){
        transport_detail::check(fare.size()==p.size()&&reward.size()==p.size());const auto& t=q.tree;
        std::vector<I> side(reward.begin(),reward.end());
        for(auto j=t.order.rbegin();j!=t.order.rend();++j){int v=*j;if(p[v]>=0)side[p[v]]+=std::max<I>(0,side[v]-2*I(fare[v]));}
        closed[t.root]=side[t.root];for(int u:t.order)for(int v:t.child[u]){
            I w=fare[v],other=closed[u]-std::max<I>(0,side[v]-2*w);
            closed[v]=side[v]+std::max<I>(0,other-2*w);
            up[v]=up[u]+(std::min(other,2*w)-w);down[v]=down[u]+(std::min(side[v],2*w)-w);
        }
    }
    I profit(int s,int t)const{transport_detail::check(s>=0&&t>=0&&s<q.tree.n&&t<q.tree.n);
        int l=q.lca(s,t);return closed[s]+(up[s]-up[l])+(down[t]-down[l]);}
};
} // namespace eez::daily
