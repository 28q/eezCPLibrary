#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchableSquareBranchSupply.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchableSquareBranchSupply.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>

namespace eez::daily {
struct SwitchableSquareBranchSupply {
    static long double required(const std::vector<int>& p,const std::vector<int>& percent,const std::vector<int>& square,
                                const std::vector<long double>& demand){
        transport_detail::Tree t(p);using transport_detail::check;check(percent.size()==p.size()&&square.size()==p.size()&&demand.size()==p.size());
        auto need=demand;for(auto y:need)check(std::isfinite(y)&&y>=0);
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;int sum=0;
            for(int u:t.child[v]){check(percent[u]>=1&&percent[u]<=100&&(square[u]==0||square[u]==1));sum+=percent[u];check(sum<=100);
                long double x=need[u];if(square[u])x=std::min(x,std::sqrt(x));need[v]=std::max(need[v],x/(percent[u]/100.L));}
            if(!t.child[v].empty())check(sum==100);
            if(!std::isfinite(need[v]))throw std::overflow_error("supply outside floating range");
        }
        return need[t.root];
    }
};
} // namespace eez::daily
