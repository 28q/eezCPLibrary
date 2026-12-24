#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualFrequencyPruning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualFrequencyPruning.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace equal_frequency_pruning_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace equal_frequency_pruning_detail

struct EqualFrequencyPruningResult { std::uint64_t removed; std::uint32_t frequency; };
inline EqualFrequencyPruningResult equal_frequency_pruning(std::span<const std::uint32_t> c) {
    using namespace equal_frequency_pruning_detail;
    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.begin(),a.end());
    U sum=0, keep=0; std::uint32_t f=0;
    for (std::size_t i=0;i<a.size();++i) {
        sum+=a[i]; U cur=U(a[i])*(a.size()-i);
        if (cur>keep) { keep=cur; f=a[i]; }
    }
    return {sum-keep,f};
}
} // namespace eez::daily
