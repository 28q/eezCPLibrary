#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp.html
#include "detail/TransportPreorder.hpp"
#include <numeric>

namespace eez::daily {
struct ThresholdTruckTollsOnRootRoad {
    struct Order{int station;std::uint32_t weight;};
    static std::vector<std::uint64_t> answer(const std::vector<int>& p,const std::vector<std::uint32_t>& limit,const std::vector<std::uint64_t>& toll,const std::vector<Order>& orders) {
        using namespace transport_detail;Tree t(p);check(p.size()==limit.size()&&p.size()==toll.size()&&!limit[t.root]&&!toll[t.root]);Preorder tour(t);
        auto edges=t.order;edges.erase(edges.begin());std::sort(edges.begin(),edges.end(),[&](int x,int y){return limit[x]<limit[y];});
        std::vector<int>idx(size(orders.size()));std::iota(idx.begin(),idx.end(),0);for(auto z:orders)check(0<=z.station&&z.station<t.n);
        std::sort(idx.begin(),idx.end(),[&](int a,int b){return orders[a].weight<orders[b].weight;});
        std::size_t n=p.size(),j=0;std::vector<U>seg(2*n),res(orders.size());
        auto mark=[&](int v){auto l=n+tour.first[v],r=n+tour.past[v];for(;l<r;l/=2,r/=2){if(l%2){seg[l]=std::gcd(seg[l],toll[v]);++l;}if(r%2){--r;seg[r]=std::gcd(seg[r],toll[v]);}}};
        for(int id:idx){auto z=orders[id];while(j<edges.size()&&limit[edges[j]]<=z.weight)mark(edges[j++]);
            for(auto i=n+tour.first[z.station];i;i/=2)res[id]=std::gcd(res[id],seg[i]);}
        return res;
    }
};
} // namespace eez::daily
