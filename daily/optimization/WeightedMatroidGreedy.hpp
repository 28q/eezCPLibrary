#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedMatroidGreedy.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {

enum class MatroidGreedyMode { positive_only, basis };
struct MatroidGreedyStep {
    std::size_t element;
    std::size_t prefix_rank;
    bool accepted;
};
struct MatroidGreedyResult {
    std::vector<std::size_t> selected;
    std::vector<MatroidGreedyStep> trace;
    bool attained_requested_rank;
};

// try_add(i) must add i to its internal independent set iff the addition is
// feasible; on rejection its independent set must remain unchanged.
template<class Oracle>
MatroidGreedyResult weighted_matroid_greedy(
    std::span<const std::int64_t> weights,Oracle&& try_add,
    MatroidGreedyMode mode=MatroidGreedyMode::positive_only,
    std::optional<std::size_t> target_rank=std::nullopt,bool trace=false) {
    std::vector<std::size_t> order(weights.size());
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto i,auto j){
        return weights[i]==weights[j]?i<j:weights[i]>weights[j];
    });
    MatroidGreedyResult result{{},{},false};
    for (auto i:order) {
        if (target_rank && result.selected.size()==*target_rank) break;
        if (!target_rank && mode==MatroidGreedyMode::positive_only && weights[i]<=0) break;
        const bool accepted=try_add(i);
        if (accepted) result.selected.push_back(i);
        if (trace) result.trace.push_back({i,result.selected.size(),accepted});
    }
    result.attained_requested_rank=!target_rank || result.selected.size()==*target_rank;
    return result;
}

} // namespace eez::daily
