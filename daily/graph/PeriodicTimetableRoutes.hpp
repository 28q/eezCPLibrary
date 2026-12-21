#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PeriodicTimetableRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/PeriodicTimetableRoutes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct PeriodicTripArc {
    int from,to;
    std::uint64_t first,period,duration;
    std::optional<std::uint64_t> last = std::nullopt;
};
struct TimedRouteStep { std::size_t arc_id; std::uint64_t departure,arrival; };
struct PeriodicTimetableRoute { std::uint64_t departure,arrival; std::vector<TimedRouteStep> rides; };

class PeriodicTimetableRoutes {
    using W = std::uint64_t;
    using Id = std::size_t;
    std::vector<PeriodicTripArc> arcs;
    std::vector<std::vector<Id>> out,in;
    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative timetable graph size");
        return n;
    }
    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= out.size()) throw std::out_of_range("timetable vertex");
    }
    static std::optional<W> next_trip(const PeriodicTripArc& a,W t) {
        constexpr W max = std::numeric_limits<W>::max();
        W dep = a.first;
        if (t > a.first) {
            if (!a.period) return std::nullopt;
            const W mod = (t-a.first)%a.period, wait = mod ? a.period-mod : 0;
            if (wait > max-t) return std::nullopt;
            dep = t+wait;
        }
        if ((a.last && dep > *a.last) || a.duration > max-dep) return std::nullopt;
        return dep;
    }
    static std::optional<W> previous_trip(const PeriodicTripArc& a,W deadline) {
        if (deadline < a.duration) return std::nullopt;
        W cap = deadline-a.duration;
        if (a.last) cap = std::min(cap,*a.last);
        if (cap < a.first) return std::nullopt;
        return a.period ? cap-(cap-a.first)%a.period : a.first;
    }
    std::optional<PeriodicTimetableRoute> solve(int s,int t,W time,bool reverse) const {
        check(s); check(t);
        if (s == t) return PeriodicTimetableRoute{time,time,{}};
        const int start = reverse ? t : s, finish = reverse ? s : t;
        std::vector<std::optional<W>> best(out.size());
        std::vector<TimedRouteStep> used(out.size());
        using Item = std::pair<W,int>;
        auto compare = [reverse](Item a,Item b) { return reverse ? a.first < b.first : a.first > b.first; };
        std::priority_queue<Item,std::vector<Item>,decltype(compare)> q(compare);
        best[start] = time;
        q.emplace(time,start);
        while (!q.empty()) {
            const auto [x,u] = q.top(); q.pop();
            if (x != *best[u]) continue;
            if (u == finish) break;
            for (Id id : reverse ? in[u] : out[u]) {
                const auto& a = arcs[id];
                const int v = reverse ? a.from : a.to;
                const auto dep = reverse ? previous_trip(a,x) : next_trip(a,x);
                if (!dep) continue;
                const W arrival = *dep+a.duration, candidate = reverse ? *dep : arrival;
                if (!best[v] || (reverse ? candidate > *best[v] : candidate < *best[v])) {
                    best[v] = candidate;
                    used[v] = {id,*dep,arrival};
                    q.emplace(candidate,v);
                }
            }
        }
        if (!best[finish]) return std::nullopt;
        PeriodicTimetableRoute result{0,0,{}};
        for (int v = finish; v != start;) {
            const auto step = used[v];
            result.rides.push_back(step);
            v = reverse ? arcs[step.arc_id].to : arcs[step.arc_id].from;
        }
        if (!reverse) std::reverse(result.rides.begin(),result.rides.end());
        result.departure = result.rides.front().departure;
        result.arrival = result.rides.back().arrival;
        return result;
    }

public:
    PeriodicTimetableRoutes(int n,std::span<const PeriodicTripArc> input)
        : arcs(input.begin(),input.end()),out(checked(n)),in(n) {
        for (Id i = 0; i < arcs.size(); ++i) {
            auto [u,v,f,p,d,l] = arcs[i];
            check(u); check(v);
            if (l && *l < f) throw std::invalid_argument("last timetable departure precedes first");
            out[u].push_back(i);
            in[v].push_back(i);
        }
    }
    std::optional<PeriodicTimetableRoute> earliest(int u,int v,W ready) const {
        return solve(u,v,ready,false);
    }
    std::optional<PeriodicTimetableRoute> latest(int u,int v,W deadline) const {
        return solve(u,v,deadline,true);
    }
};

} // namespace eez::daily
