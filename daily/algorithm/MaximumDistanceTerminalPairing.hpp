#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumDistanceTerminalPairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumDistanceTerminalPairing.hpp.html
#include "detail/TransportPreorder.hpp"
#include <utility>

namespace eez::daily {
struct MaximumDistanceTerminalPairing {
    struct Result{std::uint64_t total=0;std::vector<std::pair<int,int>> pairs;};
    static Result solve(std::span<const int> p,std::span<const int> marked,std::span<const std::uint32_t> length){
        using namespace transport_detail;Tree t(p);Preorder po(t);check(length.size()==p.size()&&marked.size()%2==0);int s=size(marked.size());std::vector<int> sub(t.n),a;
        for(int u:marked){check(0<=u&&u<t.n&&!sub[u]);sub[u]=1;}
        for(int v:po.at)if(sub[v])a.push_back(v);
        Result r;for(int i=0;i<s/2;++i)r.pairs.emplace_back(a[i],a[i+s/2]);
        for(auto i=t.order.rbegin();i!=t.order.rend();++i){int v=*i;if(p[v]>=0){
            r.total=add(r.total,U(std::min(sub[v],s-sub[v]))*length[v]);sub[p[v]]+=sub[v];}}
        return r;
    }
};
} // namespace eez::daily
