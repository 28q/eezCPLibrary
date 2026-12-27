#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointWholeDepotSubtrees.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointWholeDepotSubtrees.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct DisjointWholeDepotSubtrees {
    using I=std::int64_t;struct Plan{I sum;int first,second;};
    static std::optional<Plan> maximum(std::span<const int> p,std::span<const std::int32_t> weight){
        transport_detail::Tree t(p);transport_detail::check(p.size()==weight.size());std::vector<I>sum(weight.begin(),weight.end());std::vector<int>best(t.n);std::optional<Plan>ans;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,left=-1;for(int c:t.child[v]){sum[v]+=sum[c];int u=best[c];
                if(left>=0){I w=sum[left]+sum[u];if(!ans||w>ans->sum)ans=Plan{w,left,u};}if(left<0||sum[u]>sum[left])left=u;}
            best[v]=left>=0&&sum[left]>sum[v]?left:v;}
        return ans;
    }
};
} // namespace eez::daily
