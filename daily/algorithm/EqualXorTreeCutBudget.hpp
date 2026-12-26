#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorTreeCutBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorTreeCutBudget.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline bool equal_xor_tree_cut_budget(const std::vector<int>& p,std::vector<std::uint64_t> value,int k){
    using namespace transport_detail;
    Tree t(p);check(value.size()==p.size());
    if(t.n<2 || k<2)return false;
    U x=0;for(U z:value)x^=z;
    if(!x)return true;
    if(k<3)return false;
    int count=0;
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){
        int v=*it;if(v==t.root)break;
        if(value[v]==x){if(++count==2)return true;}
        else value[p[v]]^=value[v];
    }
    return false;
}
} // namespace eez::daily
