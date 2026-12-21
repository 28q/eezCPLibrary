#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ConvexKernelMin.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html
#include "../algorithm/Smawk.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct ConvexKernelMinimum {
    __int128_t value;
    std::size_t source;
    friend bool operator==(const ConvexKernelMinimum&, const ConvexKernelMinimum&) = default;
};

namespace convex_kernel_detail {
using I = __int128_t;
using Size = std::size_t;
using Span = std::span<const std::int64_t>;

inline void convex(Span kernel) {
    for (Size i = 2; i < kernel.size(); ++i)
        if (I(kernel[i]) - kernel[i - 1] < I(kernel[i - 1]) - kernel[i - 2])
            throw std::invalid_argument("convex kernel differences must be nondecreasing");
}

template<class Source, class Target, class Output>
void search(Span costs, Span kernel, Size rows, I first, Source source, Target target, Output output) {
    if (!rows || kernel.empty() || costs.empty()) return;
    const auto offset = [&](Size i, Size j) { return I(target(i)) - I(source(j)) - first; };
    const auto category = [&](I v) {
        if (v < 0) return 1;                   // Right of the valid interval.
        return v < I(kernel.size()) ? 2 : 0;    // Valid, or left of that interval.
    };
    const auto value = [&](Size j, I v) { return I(costs[j]) + kernel[static_cast<Size>(v)]; };
    const auto minima = smawk(rows, costs.size(), [&](Size row, Size a, Size b) {
        const I x = offset(row, a), y = offset(row, b);
        const int xa = category(x), ya = category(y);
        if (xa != ya) return xa > ya;
        if (xa == 2) return value(a, x) < value(b, y);
        // A rightward preference among left-padding columns survives later rows.
        return xa == 0 && a > b;
    });
    for (Size row = 0; row < rows; ++row) {
        const Size j = minima[row];
        const I x = offset(row, j);
        if (category(x) == 2) output(row, ConvexKernelMinimum{value(j, x), j});
    }
}
} // namespace convex_kernel_detail

inline std::vector<std::optional<ConvexKernelMinimum>> convex_kernel_min(
    std::span<const std::int64_t> sources, std::span<const std::int64_t> costs,
    std::span<const std::int64_t> targets, std::span<const std::int64_t> kernel,
    std::int64_t first_offset) {
    using namespace convex_kernel_detail;
    if (sources.size() != costs.size()) throw std::invalid_argument("source and cost counts differ");
    if (!std::is_sorted(sources.begin(), sources.end()) ||
        !std::is_sorted(targets.begin(), targets.end()))
        throw std::invalid_argument("convex kernel coordinates must be sorted");
    convex(kernel);
    std::vector<std::optional<ConvexKernelMinimum>> result(targets.size());
    search(costs, kernel, targets.size(), first_offset,
           [&](Size j) { return sources[j]; }, [&](Size i) { return targets[i]; },
           [&](Size i, ConvexKernelMinimum x) { result[i] = x; });
    return result;
}

inline std::vector<__int128_t> minplus_convex_arbitrary(
    std::span<const std::int64_t> convex_kernel, std::span<const std::int64_t> arbitrary) {
    using namespace convex_kernel_detail;
    if (convex_kernel.empty() || arbitrary.empty()) return {};
    convex(convex_kernel);
    if (convex_kernel.size() > std::numeric_limits<Size>::max() - (arbitrary.size() - 1))
        throw std::length_error("min-plus result is too large");
    std::vector<I> result(convex_kernel.size() + (arbitrary.size() - 1));
    const auto coordinate = [](Size i) { return i; };
    search(arbitrary, convex_kernel, result.size(), 0, coordinate, coordinate,
           [&](Size i, ConvexKernelMinimum x) { result[i] = x.value; });
    return result;
}

} // namespace eez::daily
