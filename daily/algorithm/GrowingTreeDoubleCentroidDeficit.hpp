#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
struct GrowingTreeDoubleCentroidDeficit {
    static std::vector<int> extra(const std::vector<int>& p){
        transport_detail::RootIndex q(p);int n=q.tree.n;transport_detail::check(p[0]==-1);
        std::vector<int> bit(p.size()+1),out(n);int center=0,largest=0;
        auto put=[&](int v){for(std::size_t j=std::size_t(q.po.first[v])+1;j<bit.size();j+=j&-j)++bit[j];};
        auto pref=[&](std::size_t j){int sum=0;for(;j;j-=j&-j)sum+=bit[j];return sum;};
        auto size=[&](int v){return pref(q.po.past[v])-pref(q.po.first[v]);};
        put(0);out[0]=1;
        for(int v=1;v<n;++v){transport_detail::check(p[v]>=0&&p[v]<v);put(v);int count=v+1,next,side;
            if(q.po.contains(center,v)){next=q.jump(v,q.tree.depth[v]-q.tree.depth[center]-1);side=size(next);}
            else {next=p[center];side=count-size(center);}
            largest=std::max(largest,side);if(side>count/2){center=next;largest=count-side;}out[v]=count-2*largest;}
        return out;
    }
};
} // namespace eez::daily
