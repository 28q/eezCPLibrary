#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp.html
#include "detail/TransportPreorder.hpp"

namespace eez::daily {
struct MinimumWidthLeafSubtreeIntervals {
    static std::vector<std::pair<int,int>> assign(const std::vector<int>& p){
        transport_detail::Tree t(p);transport_detail::Preorder e(t);int count=0;std::vector<std::pair<int,int>> a(t.n);
        for(int v:e.at)if(t.child[v].empty()){++count;a[v]={count,count};}
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(!t.child[v].empty())a[v]={a[t.child[v].front()].first,a[t.child[v].back()].second};}
        return a;
    }
};
} // namespace eez::daily
