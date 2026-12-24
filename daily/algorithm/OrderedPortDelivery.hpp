#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPortDelivery.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPortDelivery.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <deque>
#include <utility>
namespace eez::daily {
struct PortDeliveryPlan {std::int64_t legs;std::vector<int> ends;};
// Load boxes in input order; a trip visits their ports in that order then returns to storage.
inline std::optional<PortDeliveryPlan> ordered_port_delivery(std::span<const int> ports,
        std::span<const std::uint64_t> weights,int max_boxes,std::uint64_t max_weight) {
    using namespace transport_detail;using I=std::int64_t;
    const int n=size(ports.size());check(weights.size()==ports.size() && max_boxes>=0);
    std::vector<I> dp(std::size_t(n)+1);std::vector<int> par(dp.size());std::deque<std::pair<int,I>> dq;
    int left=0;I changes=0;U load=0;
    for(int j=0;j<n;++j){U w=weights[j];if(w>max_weight || !max_boxes)return std::nullopt;
        while(left<j && (j-left>=max_boxes || load>max_weight-w)){load-=weights[left++];}
        load+=w;changes+=j>0 && ports[j-1]!=ports[j];
        I val=dp[j]-changes;
        while(!dq.empty() && dq.back().second>=val)dq.pop_back();
        dq.emplace_back(j,val);
        while(dq.front().first<left)dq.pop_front();
        dp[j+1]=dq.front().second+changes+2;par[j+1]=dq.front().first;
    }
    PortDeliveryPlan ans{dp[n],{}};for(int i=n;i;i=par[i])ans.ends.push_back(i);std::reverse(ans.ends.begin(),ans.ends.end());return ans;
}
}
