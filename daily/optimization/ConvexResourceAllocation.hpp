#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ConvexResourceAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/ConvexResourceAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ResourceBounds { std::uint64_t lower, upper; };
struct ConvexResourceAllocationResult {
    std::vector<std::uint64_t> amount;
    std::optional<std::int64_t> last_marginal;
};

// marginal(i,j) is the gain in cost from increasing amount i from j to j+1,
// and must be nondecreasing in j. Exact total amount is required.
template<class Marginal>
std::optional<ConvexResourceAllocationResult> convex_resource_allocation(
    std::span<const ResourceBounds> bounds, std::uint64_t total, Marginal marginal) {
    using U = std::uint64_t;
    using I = std::int64_t;
    ConvexResourceAllocationResult result;
    for (auto b : bounds)
        if (b.upper < b.lower) throw std::invalid_argument("resource bounds");
    U need = total;
    for (auto b : bounds) {
        if (b.lower > need) return std::nullopt;
        need -= b.lower;
        result.amount.push_back(b.lower);
    }
    if (!need) return result;
    U capacity = 0;
    for (auto b : bounds) capacity += std::min(need - capacity, b.upper - b.lower);
    if (capacity < need) return std::nullopt;
    const auto prefix = [&](std::size_t i, I threshold, bool strict) {
        auto [a,b] = bounds[i];
        while (a < b) {
            const auto m = std::midpoint(a,b);
            const I x = marginal(i,m);
            if (x < threshold || (!strict && x == threshold)) a = m + 1;
            else b = m;
        }
        return a - bounds[i].lower;
    };
    I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();
    while (lo < hi) {
        const I mid = std::midpoint(lo,hi);
        U count = 0;
        for (std::size_t i=0;i<bounds.size() && count<need;++i)
            count += std::min(need-count,prefix(i,mid,false));
        if (count >= need) hi = mid;
        else lo = mid + 1;
    }
    result.last_marginal = lo;
    for (std::size_t i=0;i<bounds.size();++i) {
        const auto amount = prefix(i,lo,true);
        result.amount[i] += amount;
        need -= amount; // The minimal threshold guarantees sum(strictly cheaper) < original need.
    }
    for (std::size_t i=0;i<bounds.size() && need;++i) {
        const auto extra = std::min(need, prefix(i,lo,false) - (result.amount[i]-bounds[i].lower));
        result.amount[i] += extra;
        need -= extra;
    }
    return result;
}

} // namespace eez::daily
