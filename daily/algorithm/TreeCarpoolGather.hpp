#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeCarpoolGather.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeCarpoolGather.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct TreeCarpoolGather {std::uint64_t trips;std::vector<std::uint64_t> by_child;};
// Each upward trip carries up to seats[v] passengers, who can transfer at stops.
inline TreeCarpoolGather tree_carpool_gather(std::span<const int> parent,
        std::span<const std::uint64_t> people,std::span<const std::uint64_t> seats) {
    using namespace transport_detail;Tree t(parent);
    check(people.size()==parent.size() && seats.size()==parent.size());
    std::vector<U> a(people.begin(),people.end());TreeCarpoolGather ans{0,std::vector<U>(t.n)};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it) if(*it!=t.root) {
        int v=*it;check(seats[v]>0);
        U cnt=a[v]/seats[v]+(a[v]%seats[v]!=0);ans.by_child[v]=cnt;
        ans.trips=add(ans.trips,cnt);
        if(parent[v]!=t.root)a[parent[v]]=add(a[parent[v]],a[v]);
    }
    return ans;
}
}
