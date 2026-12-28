#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GracePeriodMachineReuse.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GracePeriodMachineReuse.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::size_t grace_period_machine_reuse(std::vector<std::pair<std::uint32_t, std::uint32_t>> visits,
                                              std::uint32_t grace) {
    using U = std::uint64_t;
    std::sort(visits.begin(), visits.end());
    std::priority_queue<U, std::vector<U>, std::greater<>> q;
    std::size_t z = 0;
    for (auto [a, d] : visits) {
        if (!d)
            throw std::invalid_argument("zero duration");
        while (!q.empty() && q.top() + grace < a)
            q.pop();
        if (!q.empty() && q.top() <= a) {
            ++z;
            q.pop();
        }
        q.push(U(a) + d);
    }
    return z;
}
} // namespace eez::daily
