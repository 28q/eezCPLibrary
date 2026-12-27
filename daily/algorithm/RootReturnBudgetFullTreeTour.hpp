#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootReturnBudgetFullTreeTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootReturnBudgetFullTreeTour.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>

namespace eez::daily {
class RootReturnBudgetFullTreeTour {
    std::vector<long long> saving{0};long long base;
public:
    explicit RootReturnBudgetFullTreeTour(std::span<const int> p){
        using namespace transport_detail;Tree t(p);base=2LL*(t.n-1);std::vector<int> leaf(t.n);std::vector<long long> gain;
        for(auto i=t.order.rbegin();i!=t.order.rend();++i){
            int u=*i;if(t.child[u].empty()){leaf[u]=u;continue;}
            int h=t.child[u][0];for(int v:t.child[u])if(t.depth[leaf[v]]>t.depth[leaf[h]])h=v;
            leaf[u]=leaf[h];for(int v:t.child[u])if(v!=h){long long x=t.depth[leaf[v]]-2LL*t.depth[u];if(x>0)gain.push_back(x);}
        }
        gain.push_back(t.depth[leaf[t.root]]);std::sort(gain.begin(),gain.end(),std::greater<>());
        for(auto x:gain)saving.push_back(saving.back()+x);
    }
    long long steps(std::uint64_t k)const{
        std::size_t use=k>=saving.size()-1?saving.size()-1:static_cast<std::size_t>(k)+1;
        return base-saving[use];
    }
};
} // namespace eez::daily
