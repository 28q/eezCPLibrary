#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownstreamLeafLoadCap.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DownstreamLeafLoadCap.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::uint64_t downstream_leaf_load_cap(const std::vector<int>& p,const std::vector<std::uint32_t>& people){
    using namespace transport_detail;
    Tree t(p);check(people.size()==p.size());std::vector<U> total(people.begin(),people.end()),leaves(t.n);U best=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(t.child[v].empty())leaves[v]=1;
        for(int u:t.child[v]){total[v]+=total[u];leaves[v]+=leaves[u];}
        best=std::max(best,total[v]/leaves[v]+U(total[v]%leaves[v]!=0));
    }
    return best;
}
} // namespace eez::daily
