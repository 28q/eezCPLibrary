#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPriorityPrintOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPriorityPrintOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <vector>

namespace eez::daily {
struct RotatingPrintOrder {
    std::vector<std::size_t> jobs, rank;
};
inline RotatingPrintOrder rotating_priority_print_order(std::span<const std::int32_t> priorities) {
    std::map<std::int32_t, std::vector<std::size_t>, std::greater<>> groups;
    for (std::size_t i = 0; i < priorities.size(); ++i)
        groups[priorities[i]].push_back(i);
    RotatingPrintOrder z{{}, std::vector<std::size_t>(priorities.size())};
    std::size_t next = 0;
    for (const auto &kv : groups) {
        const auto &p = kv.second;
        auto start = std::lower_bound(p.begin(), p.end(), next);
        z.jobs.insert(z.jobs.end(), start, p.end());
        z.jobs.insert(z.jobs.end(), p.begin(), start);
        next = z.jobs.back() + 1;
    }
    for (std::size_t j = 0; j < z.jobs.size(); ++j)
        z.rank[z.jobs[j]] = j + 1;
    return z;
}
} // namespace eez::daily
