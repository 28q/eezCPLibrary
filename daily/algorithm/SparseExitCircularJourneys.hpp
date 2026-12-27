#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseExitCircularJourneys.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseExitCircularJourneys.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct SparseExitCircularJourneys {
    using Edge=std::pair<int,int>;
    static std::vector<int> counts(int n,std::span<const Edge> exits,int s,int k,int mod=998244353){
        using transport_detail::check;check(n>0&&0<=s&&s<n&&k>=0&&mod>0);std::vector<Edge>e(exits.begin(),exits.end());
        for(auto[u,v]:e)check(0<=u&&u<n&&0<=v&&v<n&&u!=v&&(u+1==n?0:u+1)!=v);
        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int>a(n),value(e.size());a[s]=1%mod;
        int head=0;auto slot=[&](int x){return x>=n-head?x-(n-head):head+x;};
        for(int step=0;step<k;++step){for(std::size_t i=0;i<e.size();++i)value[i]=a[slot(e[i].first)];
            head=head?head-1:n-1;for(std::size_t i=0;i<e.size();++i){int&v=a[slot(e[i].second)];v=int((std::int64_t(v)+value[i])%mod);}}
        std::rotate(a.begin(),a.begin()+head,a.end());return a;
    }
};
} // namespace eez::daily
