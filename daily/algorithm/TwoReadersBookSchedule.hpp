#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoReadersBookSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoReadersBookSchedule.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>
namespace eez::daily {
struct TwoReadersBookSchedule {
    std::uint64_t finish{};
    std::array<std::vector<std::uint64_t>, 2> start;
};
// Both readers process every book once. A book cannot be shared or interrupted.
inline TwoReadersBookSchedule schedule_two_readers(std::span<const std::uint32_t> duration) {
    if (duration.size() > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("more than UINT32_MAX books");
    TwoReadersBookSchedule out;
    if (duration.empty())
        return out;
    const auto top = static_cast<std::size_t>(std::max_element(duration.begin(), duration.end()) -
                                              duration.begin());
    const std::uint64_t longest = duration[top];
    for (auto &s : out.start)
        s.resize(duration.size());
    std::uint64_t prefix = 0;
    for (std::size_t i = 0; i < duration.size(); ++i)
        if (i != top) {
            out.start[0][i] = longest + prefix;
            out.start[1][i] = prefix;
            prefix += duration[i];
        }
    out.start[1][top] = std::max(prefix, longest);
    out.finish = out.start[1][top] + longest;
    return out;
}
} // namespace eez::daily
