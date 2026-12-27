#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShynessThresholdInvitations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ShynessThresholdInvitations.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>

namespace eez::daily {
inline std::size_t shyness_threshold_invitations(std::span<const std::uint64_t> counts) {
    std::size_t up = 0, added = 0;
    for (std::size_t i = 0; i < counts.size(); ++i)
        if (counts[i]) {
            if (up < i) {
                added += i - up;
                up = i;
            }
            up += static_cast<std::size_t>(std::min<std::uint64_t>(counts[i], counts.size() - up));
        }
    return added;
}
} // namespace eez::daily
