#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PrecedenceMaxCostSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/PrecedenceMaxCostSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct PrecedenceScheduleResult {
    std::optional<std::int64_t> maximum_cost; // empty iff there are no jobs
    std::vector<std::size_t> order;
    std::vector<std::uint64_t> completion;
};

// A precedence edge (a,b) requires a to precede b. penalty(i,t) is nondecreasing in t.
template<class Penalty>
std::optional<PrecedenceScheduleResult> precedence_max_cost_schedule(
    std::span<const std::uint64_t> duration,
    std::span<const std::pair<std::size_t,std::size_t>> precedence, Penalty penalty) {
    const auto n = duration.size();
    using U = std::uint64_t;
    U now = 0;
    for (auto v : duration) {
        if (v > std::numeric_limits<U>::max() - now)
            throw std::overflow_error("precedence schedule duration");
        now += v;
    }
    std::vector<std::vector<std::size_t>> predecessors(n);
    std::vector<std::size_t> outdegree(n);
    for (auto [a,b] : precedence) {
        if (a >= n || b >= n) throw std::out_of_range("precedence schedule vertex");
        predecessors[b].push_back(a);
        ++outdegree[a];
    }
    std::vector<std::size_t> sinks;
    for (std::size_t i=0;i<n;++i) if (!outdegree[i]) sinks.push_back(i);
    PrecedenceScheduleResult result;
    result.order.resize(n);
    result.completion.resize(n);
    for (std::size_t t=n;t--;) {
        if (sinks.empty()) return std::nullopt;
        std::size_t id=0;
        std::int64_t best=penalty(sinks.front(),now);
        for (std::size_t j=1;j<sinks.size();++j) {
            const std::int64_t x=penalty(sinks[j],now);
            if (x<best || (x==best && sinks[j]<sinks[id])) {best=x; id=j;}
        }
        const auto i=sinks[id];
        sinks[id]=sinks.back();
        sinks.pop_back();
        result.order[t]=i;
        result.completion[i]=now;
        if (!result.maximum_cost || *result.maximum_cost<best) result.maximum_cost=best;
        now-=duration[i];
        for (auto p : predecessors[i]) if (!--outdegree[p]) sinks.push_back(p);
    }
    return result;
}

} // namespace eez::daily
