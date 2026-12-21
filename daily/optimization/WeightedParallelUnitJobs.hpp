#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedParallelUnitJobs.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedParallelUnitJobs.hpp.html
#include "WeightedMatroidGreedy.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct WeightedParallelUnitJob { std::int64_t release,deadline,weight; };
struct WeightedScheduledUnitJob { std::size_t id,machine;std::int64_t start; };
struct WeightedParallelUnitSchedule {
    std::uint64_t weight;
    std::vector<WeightedScheduledUnitJob> jobs;
};

inline WeightedParallelUnitSchedule weighted_parallel_unit_jobs(
    std::span<const WeightedParallelUnitJob> jobs,std::size_t machines) {
    using I=std::int64_t;
    using U=std::uint64_t;
    const auto n=jobs.size(),none=std::numeric_limits<std::size_t>::max();
    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("too many weighted unit jobs");
    std::vector<I> time,weights;
    for (auto j:jobs) {
        if (j.release>j.deadline) throw std::invalid_argument("reversed job interval");
        weights.push_back(j.weight);
        if (j.release<j.deadline) {time.push_back(j.release);time.push_back(j.deadline);}
    }
    if (!machines || time.empty()) return {0,{}};
    std::sort(time.begin(),time.end());
    time.erase(std::unique(time.begin(),time.end()),time.end());
    const auto m=time.size()-1;
    std::vector<std::pair<std::size_t,std::size_t>> range(n);
    for (std::size_t i=0;i<n;++i) if (jobs[i].release<jobs[i].deadline)
        range[i]={std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].release)-time.begin()),
                  std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].deadline)-time.begin())};
    std::vector<std::size_t> capacity(m),where(n,none),index(n);
    std::vector<std::vector<std::size_t>> owned(m);
    for (std::size_t i=0;i<m;++i) {
        const auto length=U(time[i+1])-U(time[i]);
        capacity[i]=length>n/machines?n:std::size_t(length)*machines;
    }
    const auto try_add=[&](std::size_t root) {
        auto [l,r]=range[root];
        if (l==r) return false;
        std::vector<std::size_t> via(m,none),q{root};
        std::size_t free=none;
        for (std::size_t t=0;t<q.size() && free==none;++t) {
            const auto i=q[t];
            auto [a,b]=range[i];
            for(auto s=a;s<b;++s) if(via[s]==none) {
                via[s]=i;
                if (owned[s].size()<capacity[s]) {free=s;break;}
                for (auto j:owned[s]) q.push_back(j);
            }
        }
        if (free==none) return false;
        while (free!=none) {
            const auto i=via[free],old=where[i];
            if (old!=none) {
                auto& bag=owned[old];
                const auto j=bag.back();
                bag[index[i]]=j;index[j]=index[i];bag.pop_back();
            }
            auto& target=owned[free];
            where[i]=free;index[i]=target.size();
            target.push_back(i);
            free=old;
        }
        return true;
    };
    const auto chosen=weighted_matroid_greedy(weights,try_add);
    WeightedParallelUnitSchedule out{0,{}};
    for (auto i:chosen.selected) {
        const U w=U(weights[i]);
        if (w>std::numeric_limits<U>::max()-out.weight)
            throw std::overflow_error("weighted unit schedule objective");
        out.weight+=w;
    }
    for (std::size_t i=0;i<m;++i)
        for (std::size_t j=0;j<owned[i].size();++j)
            out.jobs.push_back({owned[i][j],j%machines,time[i]+I(j/machines)});
    return out;
}

} // namespace eez::daily
