#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PatientServiceQueueOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PatientServiceQueueOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PatientQueuePlan {
    std::size_t satisfied;
    std::vector<std::size_t> order;
};
inline PatientQueuePlan patient_service_queue_order(std::span<const std::uint32_t> times) {
    if (times.size() > 1000000)
        throw std::length_error("queue");
    std::vector<std::size_t> p(times.size()), rest;
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto x, auto y) { return times[x] < times[y]; });
    PatientQueuePlan z{0, {}};
    std::uint64_t wait = 0;
    for (auto i : p)
        if (wait <= times[i]) {
            wait += times[i];
            z.order.push_back(i);
        } else
            rest.push_back(i);
    z.satisfied = z.order.size();
    z.order.insert(z.order.end(), rest.begin(), rest.end());
    return z;
}
} // namespace eez::daily
