#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalTicketAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalTicketAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct IntervalTicketStock{std::size_t left,right;int stock;};
struct IntervalTicketUse{std::size_t group,position;std::int64_t times;};
// A ticket is consumed at exactly one position of its interval, adding one unit.
inline std::optional<std::vector<IntervalTicketUse>> interval_ticket_allocation(
        std::span<const int> p,std::span<const int> q,std::span<const IntervalTicketStock> groups){
    if(p.size()!=q.size())return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> order;
    for(std::size_t j=0;j<groups.size();++j){
        const auto [l,r,c]=groups[j];if(l>r || r>p.size() || c<0)return std::nullopt;
        if(c)order.emplace_back(l,j);
    }
    std::sort(order.begin(),order.end());using E=std::tuple<std::size_t,std::size_t,std::int64_t>;
    std::priority_queue<E,std::vector<E>,std::greater<E>> heap;
    std::vector<IntervalTicketUse> ans;std::size_t pos=0;
    for(std::size_t i=0;i<p.size();++i){
        auto need=std::int64_t(q[i])-p[i];if(need<0)return std::nullopt;
        while(pos<order.size() && order[pos].first==i){
            const auto j=order[pos++].second;heap.emplace(groups[j].right,j,groups[j].stock);
        }
        while(need){
            while(!heap.empty() && std::get<0>(heap.top())<=i)heap.pop();
            if(heap.empty())return std::nullopt;
            auto [r,j,c]=heap.top();heap.pop();const auto take=std::min(c,need);ans.push_back({j,i,take});
            if(take<c)heap.emplace(r,j,c-take);
            need-=take;
        }
    }
    return ans;
}
}  // namespace eez::daily
