#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedCompletionSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedCompletionSchedule.hpp.html
#include "../math/RationalCompare.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct WeightedCompletionJob { std::int64_t duration,weight; };
struct WeightedCompletionResult {
    std::uint64_t cost;
    std::vector<std::size_t> order;
    std::vector<std::uint64_t> completion;
};

// Smith's rule for one machine with all jobs available at time 0.
inline WeightedCompletionResult weighted_completion_schedule(
    std::span<const WeightedCompletionJob> jobs) {
    using U=std::uint64_t;
    constexpr U max=std::numeric_limits<U>::max();
    for(auto j:jobs)if(j.duration<0 || j.weight<0)
        throw std::invalid_argument("negative scheduling duration or weight");
    WeightedCompletionResult result{0,std::vector<std::size_t>(jobs.size()),std::vector<U>(jobs.size())};
    std::iota(result.order.begin(),result.order.end(),std::size_t{0});
    std::sort(result.order.begin(),result.order.end(),[&](auto i,auto j){
        const auto a=jobs[i],b=jobs[j];
        if (!a.weight || !b.weight) return !a.weight&&!b.weight?i<j:bool(a.weight);
        const auto cmp=rational_compare(a.duration,a.weight,b.duration,b.weight);
        return cmp==0?i<j:cmp<0;
    });
    U now=0;
    for (auto i:result.order) {
        auto j=jobs[i];
        if (U(j.duration)>max-now) throw std::overflow_error("weighted schedule completion");
        now+=U(j.duration);
        result.completion[i]=now;
        if (now && U(j.weight)>(max-result.cost)/now)
            throw std::overflow_error("weighted completion objective");
        result.cost+=now*U(j.weight);
    }
    return result;
}

} // namespace eez::daily
