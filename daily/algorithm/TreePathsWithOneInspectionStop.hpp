#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePathsWithOneInspectionStop.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePathsWithOneInspectionStop.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct TreePathsWithOneInspectionStop {
    static std::uint64_t count(const std::vector<int>& p,const std::vector<int>& mark) {
        using namespace transport_detail;Tree t(p);check(p.size()==mark.size());bits(mark);std::vector<std::array<U,2>> f(t.n);U answer=0;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;f[v][mark[v]]=1;for(int u:t.child[v]){
            auto [a,b]=f[u];answer+=f[v][0]*b+f[v][1]*a;
            if(mark[v])f[v][1]+=a;else{f[v][0]+=a;f[v][1]+=b;}}}
        return answer;
    }
};
} // namespace eez::daily
