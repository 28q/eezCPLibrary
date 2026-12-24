#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedCooldownWaits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCooldownWaits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OrderedWaitPlan {
    std::int64_t finish;
    std::vector<std::int64_t> starts;
};
// Keep task order; unit durations, release times and a task-specific cooldown
// imposed AFTER each occurrence on later occurrences of that same label.
inline std::optional<OrderedWaitPlan> ordered_cooldown_waits(std::span<const int> label,
                                                             std::span<const int> release,
                                                             std::span<const int> cooldown) {
    if (label.size() != release.size() || label.size() != cooldown.size())
        return std::nullopt;
    if (label.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("task length");
    OrderedWaitPlan out{0, {}};
    std::map<int, std::int64_t> ready;
    for (std::size_t i = 0; i < label.size(); ++i) {
        if (release[i] < 0 || cooldown[i] < 0)
            return std::nullopt;
        auto &next = ready[label[i]];
        const auto s = std::max({out.finish, next, std::int64_t(release[i])});
        out.starts.push_back(s);
        out.finish = s + 1;
        next = out.finish + cooldown[i];
    }
    return out;
}
} // namespace eez::daily
