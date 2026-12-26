#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPreferredServer.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPreferredServer.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <queue>
#include <functional>
#include <utility>

namespace eez::daily {
struct CyclicDispatch{std::vector<int> assignment,counts;};
inline CyclicDispatch cyclic_preferred_servers(int k,std::span<const std::uint64_t>a,std::span<const std::uint64_t>b){
    using namespace transport_detail;check(k>0&&a.size()==b.size()&&std::is_sorted(a.begin(),a.end()));int n=size(a.size());
    std::set<int> idle;for(int i=0;i<k;++i)idle.insert(idle.end(),i);
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;CyclicDispatch ans{std::vector<int>(n,-1),std::vector<int>(k)};
    for(int i=0;i<n;++i){while(!q.empty()&&q.top().first<=a[i]){idle.insert(q.top().second);q.pop();}if(idle.empty())continue;
        auto it=idle.lower_bound(i%k);if(it==idle.end())it=idle.begin();int v=*it;idle.erase(it);
        ++ans.counts[v];ans.assignment[i]=v;q.emplace(add(a[i],b[i]),v);}
    return ans;
}
} // namespace eez::daily
