#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedPricedIntervalSteps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StockedPricedIntervalSteps.hpp.html
#include "../graph/MinCostFlow.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct StockedIntervalStep{int left,right,sign,inventory,price;};
struct StockedIntervalStepAnswer{std::int64_t cost;std::vector<std::int64_t> uses;};
// Each offer adds its fixed +1 or -1 to its whole interval, at a cost per use.
inline std::optional<StockedIntervalStepAnswer> stocked_priced_interval_steps(
        std::span<const int> p,std::span<const int> q,std::span<const StockedIntervalStep> options){
    if(p.size()!=q.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()-3))throw std::length_error("sequence too long");
    const int n=int(p.size()),s=n+1,t=n+2;MinCostFlow flow(n+3);
    for(auto [l,r,sign,cap,cost]:options){
        if(l<0 || l>r || r>n || (sign!=1 && sign!=-1) || cap<0 || cost<0)return std::nullopt;
        flow.add_edge(sign>0?l:r,sign>0?r:l,cap,cost);
    }
    std::int64_t prev=0;long long total=0;
    for(int i=0;i<=n;++i){
        auto d=i==n?std::int64_t(0):std::int64_t(q[i])-p[i];auto b=d-prev;prev=d;
        if(b>0){flow.add_edge(s,i,b,0);total+=b;}else if(b<0){flow.add_edge(i,t,-b,0);}
    }
    auto a=flow.flow(s,t,total);if(a.flow!=total)return std::nullopt;
    StockedIntervalStepAnswer out{a.cost,{}};
    for(std::size_t i=0;i<options.size();++i)out.uses.push_back(flow.edge(i).flow);
    return out;
}
}  // namespace eez::daily
