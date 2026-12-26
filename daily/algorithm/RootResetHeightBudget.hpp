#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootResetHeightBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootResetHeightBudget.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct RootResetPlan{int height;std::vector<int> reset;};
inline RootResetPlan root_reset_height_budget(const std::vector<int>& p,int k){
    using namespace transport_detail;Tree t(p);check(k>=0);if(t.n==1)return {0,{}};
    auto cut=[&](int cap){std::vector<int> h(t.n),reset;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)break;
            if(p[v]!=t.root && h[v]==cap-1)reset.push_back(v);else h[p[v]]=std::max(h[p[v]],h[v]+1);
        }
        return reset;
    };
    int l=1,h=t.n-1;while(l<h){int mid=l+(h-l)/2;if(size(cut(mid).size())<=k)h=mid;else l=mid+1;}
    return {l,cut(l)};
}
} // namespace eez::daily
