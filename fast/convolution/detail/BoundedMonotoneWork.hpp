#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneWork.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html
#include <cstdint>

namespace eez::fast::bounded_monotone_min_plus_detail {
// Per-call watchdog for heuristic tree searches. Charge expanded dyadic
// nodes once per completed diagonal (or a fixed-size SIMD packet). Every
// internal node has two children, every leaf tests a fixed number of pairs,
// and root/edge work is O(log L) per output. The last group's overshoot is
// O(min(n,m)). No partial output is usable; the public caller starts a fresh
// exact computation if this particular signal is raised.
struct TreeBudgetExceeded {};
struct TreeBudget {
    std::uint64_t remaining;
    void charge(std::uint64_t expanded) {
        if (expanded > remaining) throw TreeBudgetExceeded{};
        remaining -= expanded;
    }
};
} // namespace eez::fast::bounded_monotone_min_plus_detail
