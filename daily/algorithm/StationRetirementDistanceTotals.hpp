#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationRetirementDistanceTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StationRetirementDistanceTotals.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct StationRetirementDistanceTotals {
    using U=std::uint64_t;
    static std::vector<U> totals(const std::vector<std::vector<std::uint32_t>>&cost,std::span<const int> retire){
        using namespace transport_detail;int n=size(cost.size());check(retire.size()==cost.size());auto d=cost;
        for(int i=0;i<n;++i)check(d[i].size()==cost.size()&&d[i][i]==0);
        std::vector<int> live;std::vector<bool> seen(n);std::vector<U>a(n);
        for(int k=n;k-->0;){int v=retire[k];check(0<=v&&v<n&&!seen[v]);seen[v]=true;live.push_back(v);
            for(int i=0;i<n;++i)for(int j=0;j<n;++j){U path=U(d[i][v])+d[v][j];if(path<d[i][j])d[i][j]=std::uint32_t(path);}
            for(int i:live)for(int j:live)a[k]=add(a[k],d[i][j]);}
        return a;
    }
};
} // namespace eez::daily
