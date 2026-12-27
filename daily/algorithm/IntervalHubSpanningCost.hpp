#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalHubSpanningCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalHubSpanningCost.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <optional>

namespace eez::daily {
struct IntervalHubSpanningCost {
    using U=std::uint64_t;struct Hub{int left,right;std::uint32_t price;};
    static std::optional<U> minimum(int n,std::span<const Hub> hubs){
        using namespace transport_detail;check(n>0);(void)size(hubs.size());std::vector<Hub>a(hubs.begin(),hubs.end());
        for(auto h:a)check(0<=h.left&&h.left<=h.right&&h.right<n);
        std::sort(a.begin(),a.end(),[](auto x,auto y){return x.price<y.price;});
        std::set<int> boundaries;for(int i=1;i<n;++i)boundaries.emplace_hint(boundaries.end(),i);
        U sum=0;for(auto h:a){sum=add(sum,h.price);for(auto it=boundaries.upper_bound(h.left);it!=boundaries.end()&&*it<=h.right;){sum=add(sum,h.price);it=boundaries.erase(it);}}
        if(!boundaries.empty())return {};
        return sum;
    }
};
} // namespace eez::daily
