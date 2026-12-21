#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DeadlineScheduling.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/DeadlineScheduling.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct DeadlineJob { long long duration, deadline; };
struct DeadlineSchedule { long long finish; std::vector<std::size_t> indices; };

// One machine, time starts at 0, no release dates. Keep the maximum number of jobs on time.
inline DeadlineSchedule deadline_scheduling(const std::vector<DeadlineJob>& jobs) {
    std::vector<std::size_t> order(jobs.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    for (auto [p,d] : jobs)
        if (p < 0 || d < 0) throw std::invalid_argument("negative duration or deadline");
    std::sort(order.begin(), order.end(), [&](auto i, auto j) {
        return std::tie(jobs[i].deadline, i) < std::tie(jobs[j].deadline, j);
    });
    std::priority_queue<std::pair<long long, std::size_t>> queue;
    std::vector<bool> keep(jobs.size());
    long long finish = 0;
    for (auto i : order) {
        const auto [p,d] = jobs[i];
        if (p > d - finish) {
            if (queue.empty() || queue.top().first <= p) continue;
            auto [drop,j] = queue.top();
            queue.pop();
            keep[j] = false;
            finish -= drop;
        }
        finish += p;
        keep[i] = true;
        queue.emplace(p,i);
    }
    DeadlineSchedule result{finish, {}};
    result.indices.reserve(queue.size());
    for (auto i : order) if (keep[i]) result.indices.push_back(i);
    return result;
}
} // namespace eez::daily
