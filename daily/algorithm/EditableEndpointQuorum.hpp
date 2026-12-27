#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableEndpointQuorum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableEndpointQuorum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace eez::daily {
struct EditableQuorumPlan {
    std::uint64_t cost;
    std::int32_t left, right;
};
inline std::optional<EditableQuorumPlan>
editable_endpoint_quorum(std::int32_t l, std::int32_t r, std::vector<std::int32_t> a, std::size_t m) {
    if (m > a.size())
        return std::nullopt;
    if (!m)
        return EditableQuorumPlan{0, l, r};
    std::sort(a.begin(), a.end());
    EditableQuorumPlan best{std::numeric_limits<std::uint64_t>::max(), l, r};
    for (std::size_t i = 0; i <= a.size() - m; ++i) {
        auto x = std::min(l, a[i]), y = std::max(r, a[i + m - 1]);
        auto cost = static_cast<std::uint64_t>(std::int64_t(l) - x + std::int64_t(y) - r);
        if (cost < best.cost)
            best = {cost, x, y};
    }
    return best;
}
} // namespace eez::daily
