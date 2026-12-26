#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonpreemptiveSeniority.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonpreemptiveSeniority.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <numeric>
#include <queue>
#include <utility>

namespace eez::daily {
struct SeniorityServicePlan {std::vector<std::uint64_t> start;std::uint64_t max_wait=0;};
inline SeniorityServicePlan nonpreemptive_seniority(std::span<const std::pair<std::uint32_t,std::uint32_t>> jobs){
    int n=transport_detail::size(jobs.size());std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int i,int j){return jobs[i].first<jobs[j].first;});
    std::priority_queue<int,std::vector<int>,std::greater<>> waiting;int k=0;std::uint64_t t=0;
    SeniorityServicePlan p{std::vector<std::uint64_t>(n),0};
    while(k<n||!waiting.empty()){
        if(waiting.empty())t=std::max<std::uint64_t>(t,jobs[order[k]].first);
        while(k<n&&jobs[order[k]].first<=t)waiting.push(order[k++]);
        int i=waiting.top();waiting.pop();p.start[i]=t;
        p.max_wait=std::max(p.max_wait,t-jobs[i].first);t+=jobs[i].second;
    }return p;
}
} // namespace eez::daily
