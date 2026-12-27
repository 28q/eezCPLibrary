#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConditionalTreeCycleLength.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConditionalTreeCycleLength.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
class ConditionalTreeCycleLength {
    transport_detail::RootIndex t_;std::vector<int> size_;std::vector<std::int64_t> down_,all_;
    long double side(int u,int v)const{int n=t_.tree.n;if(!t_.po.contains(u,v))return static_cast<long double>(down_[u])/size_[u];
        int c=t_.jump(v,t_.tree.depth[v]-t_.tree.depth[u]-1);return static_cast<long double>(all_[u]-down_[c]-size_[c])/(n-size_[c]);}
public:
    explicit ConditionalTreeCycleLength(std::span<const int> p):t_(p),size_(p.size(),1),down_(p.size()),all_(p.size()){
        for(auto it=t_.tree.order.rbegin();it!=t_.tree.order.rend();++it){int u=*it;if(p[u]>=0){size_[p[u]]+=size_[u];down_[p[u]]+=down_[u]+size_[u];}}
        all_[t_.tree.root]=down_[t_.tree.root];for(int u:t_.tree.order)if(p[u]>=0)all_[u]=all_[p[u]]+t_.tree.n-2LL*size_[u];}
    long double expected(int u,int v)const{int n=t_.tree.n;transport_detail::check(u>=0&&u<n&&v>=0&&v<n&&u!=v);
        return 1.0L+t_.distance(u,v)+side(u,v)+side(v,u);}
};
} // namespace eez::daily
