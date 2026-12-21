#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParallelUnitJobSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/ParallelUnitJobSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ParallelUnitJob { std::int64_t release,deadline; };
struct ScheduledUnitJob { std::size_t id,machine;std::int64_t start; };

inline std::vector<ScheduledUnitJob> parallel_unit_job_schedule(
    std::span<const ParallelUnitJob> jobs,std::size_t machines) {
    using I=std::int64_t;
    std::vector<std::size_t> tasks;
    for (std::size_t i=0;i<jobs.size();++i) {
        if (jobs[i].release>jobs[i].deadline) throw std::invalid_argument("reversed job interval");
        if (jobs[i].release<jobs[i].deadline) tasks.push_back(i);
    }
    if (!machines) return {};
    std::sort(tasks.begin(),tasks.end(),[&](auto l,auto r){return jobs[l].release<jobs[r].release;});
    using Entry=std::pair<I,std::size_t>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> due;
    I now=tasks.empty()?0:jobs[tasks.front()].release;
    std::vector<ScheduledUnitJob> result;
    for (std::size_t i=0;i<tasks.size() || !due.empty();) {
        if (due.empty()) now=std::max(now,jobs[tasks[i]].release);
        while (i<tasks.size() && jobs[tasks[i]].release<=now) {
            const auto j=tasks[i++];
            due.emplace(jobs[j].deadline,j);
        }
        while (!due.empty() && due.top().first<=now) due.pop();
        if (due.empty()) continue;
        for (std::size_t m=0;m<machines && !due.empty();++m) {
            result.push_back({due.top().second,m,now});
            due.pop();
        }
        ++now; // Every selected job has deadline>now.
    }
    return result;
}

} // namespace eez::daily
