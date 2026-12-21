#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CriticalPathSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CriticalPathSchedule.hpp.html
#include "TopologicalSort.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct PrecedenceTask { std::uint64_t duration,release=0; };
struct PrecedenceLag { int before,after; std::uint64_t lag=0; };
struct CriticalSchedule {
    std::uint64_t makespan;
    std::vector<std::uint64_t> earliest,latest,slack;
    std::vector<int> critical_path;
};

inline CriticalSchedule critical_path_schedule(std::span<const PrecedenceTask> tasks,
                                               std::span<const PrecedenceLag> edges) {
    using W=std::uint64_t;
    using Id=std::size_t;
    if (tasks.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("too many precedence tasks");
    const int n=static_cast<int>(tasks.size());
    auto add=[](W a,W b) {
        if (b>std::numeric_limits<W>::max()-a) throw std::overflow_error("schedule time");
        return a+b;
    };
    std::vector<std::vector<int>> g(n);
    std::vector<std::vector<Id>> arcs(n);
    for (Id i=0;i<edges.size();++i) {
        const auto [a,b,z]=edges[i]; (void)z;
        if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range("precedence task");
        g[a].push_back(b); arcs[a].push_back(i);
    }
    auto topo=topological_sort(g);
    if (!topo.acyclic()) throw std::invalid_argument("cyclic precedence");
    CriticalSchedule out{0,std::vector<W>(n),std::vector<W>(n),std::vector<W>(n),{}};
    std::vector<int> pred(n,-1);
    for (int v=0;v<n;++v) out.earliest[v]=tasks[v].release;
    int last=-1;
    for (int u:topo.order) {
        const W finish=add(out.earliest[u],tasks[u].duration);
        if (last==-1 || finish>out.makespan) { out.makespan=finish; last=u; }
        for (Id e:arcs[u]) {
            const auto& edge=edges[e];
            const W start=add(finish,edge.lag);
            if (start>out.earliest[edge.after]) { out.earliest[edge.after]=start; pred[edge.after]=u; }
        }
    }
    for (auto i=topo.order.rbegin();i!=topo.order.rend();++i) {
        const int u=*i;
        out.latest[u]=out.makespan-tasks[u].duration;
        for (Id e:arcs[u]) {
            const auto& edge=edges[e];
            out.latest[u]=std::min(out.latest[u],out.latest[edge.after]-edge.lag-tasks[u].duration);
        }
        out.slack[u]=out.latest[u]-out.earliest[u];
    }
    for (int u=last;u!=-1;u=pred[u]) out.critical_path.push_back(u);
    std::reverse(out.critical_path.begin(),out.critical_path.end());
    return out;
}
}  // namespace eez::daily
