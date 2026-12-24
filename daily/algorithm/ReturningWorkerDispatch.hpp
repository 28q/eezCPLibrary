#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReturningWorkerDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReturningWorkerDispatch.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <numeric>
#include <queue>
#include <utility>
namespace eez::daily {
struct ReturningWorkerRequest {
    std::uint64_t time, amount, away_duration;
};
struct ReturningWorkerPlan {
    std::vector<std::uint64_t> received;
    std::vector<int> recipient;
};
// Deliver each arriving load to the lowest-numbered available worker, who then becomes unavailable.
inline ReturningWorkerPlan returning_worker_dispatch(int workers,
                                                     std::span<const ReturningWorkerRequest> requests) {
    using namespace transport_detail;
    check(workers >= 0);
    for (std::size_t i = 1; i < requests.size(); ++i)
        check(requests[i - 1].time <= requests[i].time);
    std::vector<int> ready(workers);
    std::iota(ready.begin(), ready.end(), 0);
    std::priority_queue<int, std::vector<int>, std::greater<int>> available(std::greater<int>{},
                                                                            std::move(ready));
    using Event = std::pair<U, int>;
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> returning;
    ReturningWorkerPlan out{std::vector<U>(workers), {}};
    out.recipient.reserve(requests.size());
    for (auto [t, amount, d] : requests) {
        while (!returning.empty() && returning.top().first <= t) {
            available.push(returning.top().second);
            returning.pop();
        }
        if (available.empty()) {
            out.recipient.push_back(-1);
            continue;
        }
        int v = available.top();
        available.pop();
        out.received[v] = add(out.received[v], amount);
        out.recipient.push_back(v);
        // A return beyond all representable request times cannot affect any future assignment.
        if (d <= ~U(0) - t)
            returning.emplace(t + d, v);
    }
    return out;
}
} // namespace eez::daily
