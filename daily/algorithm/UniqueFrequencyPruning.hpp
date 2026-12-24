#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFrequencyPruning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFrequencyPruning.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace distinct_frequency_deletions_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace distinct_frequency_deletions_detail

inline std::uint64_t distinct_frequency_deletions(std::span<const std::uint32_t> c) {
    using namespace distinct_frequency_deletions_detail;
    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.rbegin(),a.rend());
    U removed=0,cap=std::numeric_limits<std::uint32_t>::max();
    for (U x:a) { U y=std::min(x,cap); removed+=x-y; cap=y? y-1:0; }
    return removed;
}
} // namespace eez::daily
