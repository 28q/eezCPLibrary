#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PreemptiveDeadlineSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/PreemptiveDeadlineSchedule.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct PreemptiveDeadlineJob { std::int64_t release,duration,deadline; };
struct PreemptiveSchedulePiece { std::size_t job;std::int64_t start,end; };
struct PreemptiveDeadlineResult {
    std::optional<std::int64_t> max_lateness;
    std::vector<std::int64_t> completion;
    std::vector<PreemptiveSchedulePiece> pieces;
};

inline PreemptiveDeadlineResult preemptive_deadline_schedule(
    std::span<const PreemptiveDeadlineJob> jobs) {
    using I=std::int64_t;
    const auto n=jobs.size();
    std::vector<I> rem,completion(n);
    std::vector<std::size_t> order(n);
    for (auto j:jobs) {
        if (j.release<0 || j.duration<0 || j.deadline<0)
            throw std::invalid_argument("negative scheduling time");
        rem.push_back(j.duration);
    }
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto a,auto b) {
        return jobs[a].release<jobs[b].release;
    });
    using Entry=std::pair<I,std::size_t>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> pending;
    std::vector<PreemptiveSchedulePiece> pieces;
    I now=0;
    std::size_t next=0;
    while (next<n || !pending.empty()) {
        if (pending.empty()) now=std::max(now,jobs[order[next]].release);
        while (next<n && jobs[order[next]].release<=now) {
            const auto i=order[next++];
            if (rem[i]) pending.emplace(jobs[i].deadline,i);
            else completion[i]=jobs[i].release;
        }
        if (pending.empty()) continue;
        const auto i=pending.top().second;
        I run=rem[i];
        if (next<n) run=std::min(run,jobs[order[next]].release-now);
        if (run>std::numeric_limits<I>::max()-now)
            throw std::overflow_error("preemptive schedule completion");
        const auto end=now+run;
        if (!pieces.empty() && pieces.back().job==i && pieces.back().end==now)
            pieces.back().end=end;
        else pieces.push_back({i,now,end});
        rem[i]-=run;
        now=end;
        if (!rem[i]) {pending.pop();completion[i]=end;}
    }
    std::optional<I> lateness;
    for (std::size_t i=0;i<n;++i) {
        auto x=completion[i]-jobs[i].deadline;
        if (!lateness || x>*lateness) lateness=x;
    }
    return {lateness,std::move(completion),std::move(pieces)};
}

} // namespace eez::daily
