#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsymmetricSlopeLowering.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricSlopeLowering.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SlopeLoweringPlan {
    std::uint64_t moves;
    std::vector<int> result;
};
// Lower individual entries until each edge rise <=up[i] and fall <=down[i].
inline std::optional<SlopeLoweringPlan> asymmetric_slope_lowering(std::span<const int> p,
                                                                  std::span<const int> up,
                                                                  std::span<const int> down) {
    const auto m = p.empty() ? 0 : p.size() - 1;
    if (up.size() != m || down.size() != m)
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("slope length");
    SlopeLoweringPlan out{0, {p.begin(), p.end()}};
    for (std::size_t i = 0; i < m; ++i) {
        if (up[i] < 0 || down[i] < 0)
            return std::nullopt;
        out.result[i + 1] =
            int(std::min<std::int64_t>(out.result[i + 1], std::int64_t(out.result[i]) + up[i]));
    }
    for (auto j = m; j > 0; --j)
        out.result[j - 1] = int(
            std::min<std::int64_t>(out.result[j - 1], std::int64_t(out.result[j]) + down[j - 1]));
    for (std::size_t i = 0; i < p.size(); ++i)
        out.moves += std::uint64_t(std::int64_t(p[i]) - out.result[i]);
    return out;
}
} // namespace eez::daily
