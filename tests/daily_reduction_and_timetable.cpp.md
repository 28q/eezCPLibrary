---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DAGTransitiveReduction.hpp
    title: "DAG \u306E\u63A8\u79FB\u7C21\u7D04 (DAGTransitiveReduction)"
  - icon: ':warning:'
    path: daily/graph/ScheduledEarliestArrival.hpp
    title: "\u6642\u523B\u8868\u30CD\u30C3\u30C8\u30EF\u30FC\u30AF\u306E\u6700\u65E9\
      \u5230\u7740 (ScheduledEarliestArrival)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DAGTransitiveReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGTransitiveReduction.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DAGTransitiveReduction.hpp\"\
    \n#include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#line 12 \"daily/graph/DAGTransitiveReduction.hpp\"\n\nnamespace\
    \ eez::daily {\n\ninline std::optional<std::vector<std::size_t>> dag_transitive_reduction(\n\
    \    int n,std::span<const std::pair<int,int>> edges) {\n    using Id=std::size_t;\n\
    \    using Word=std::uint64_t;\n    if(n<0) throw std::invalid_argument(\"negative\
    \ DAG vertex count\");\n    std::vector<std::vector<int>> g(n);\n    std::vector<std::vector<Id>>\
    \ outgoing(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"DAG endpoint\"\
    );\n        g[u].push_back(v);outgoing[u].push_back(i);\n    }\n    const auto\
    \ topo=topological_sort(g);\n    if(!topo.acyclic()) return std::nullopt;\n  \
    \  std::vector<int> number(n);\n    for(int i=0;i<n;++i) number[topo.order[i]]=i;\n\
    \    std::vector<int> indegree(n);\n    for(auto& row:outgoing) {\n        std::sort(row.begin(),row.end(),[&](Id\
    \ a,Id b) {\n            return std::pair{number[edges[a].second],a}<std::pair{number[edges[b].second],b};\n\
    \        });\n        row.erase(std::unique(row.begin(),row.end(),[&](Id a,Id\
    \ b) {\n            return edges[a].second==edges[b].second;\n        }),row.end());\n\
    \        for(auto e:row) ++indegree[edges[e].second];\n    }\n    std::vector<bool>\
    \ keep(edges.size()),candidate(n);\n    for(const auto& row:outgoing) for(Id id:row)\
    \ {\n        const int v=edges[id].second;\n        if(row.size()==1 || indegree[v]==1)\
    \ keep[id]=true;\n        else candidate[v]=true;\n    }\n    std::vector<int>\
    \ targets;\n    for(int v:topo.order) if(candidate[v]) targets.push_back(v);\n\
    \    std::vector<Word> mask(n),reach(n);\n    // A direct successor can be an\
    \ alternate path only if its topological rank is earlier.\n    for(Id base=0;base<targets.size();base+=64)\
    \ {\n        const Id width=std::min(Id{64},targets.size()-base);\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=Word{1}<<j;\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            Word seen=0;\n            for(Id\
    \ id:outgoing[u]) {\n                const int v=edges[id].second;\n         \
    \       if(mask[v] && !(seen&mask[v])) keep[id]=true;\n                seen|=reach[v];\n\
    \            }\n            reach[u]=seen|mask[u];\n        }\n        for(Id\
    \ j=0;j<width;++j) mask[targets[base+j]]=0;\n    }\n    std::vector<Id> result;\n\
    \    for(Id i=0;i<keep.size();++i) if(keep[i]) result.push_back(i);\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/graph/ScheduledEarliestArrival.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ScheduledEarliestArrival.hpp.html\n\
    #line 7 \"daily/graph/ScheduledEarliestArrival.hpp\"\n#include <numeric>\n#line\
    \ 12 \"daily/graph/ScheduledEarliestArrival.hpp\"\n#include <tuple>\n#line 15\
    \ \"daily/graph/ScheduledEarliestArrival.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ ScheduledTrip { int from,to; std::int64_t departure,arrival; };\n\nclass ScheduledEarliestArrival\
    \ {\n    using I=std::int64_t;\n    using Id=std::size_t;\n    struct Link { int\
    \ to; std::vector<Id> ordered,suffix_best; };\n    int n_;\n    std::vector<ScheduledTrip>\
    \ trips_;\n    std::vector<std::vector<Link>> links_;\n\n    void check(int v)\
    \ const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"scheduled route\
    \ vertex\");\n    }\n\npublic:\n    class Paths {\n        friend class ScheduledEarliestArrival;\n\
    \        int source_;\n        std::vector<std::optional<I>> times_;\n       \
    \ std::vector<int> parent_;\n        std::vector<Id> trip_;\n\n        Paths(int\
    \ n,int s):source_(s),times_(n),parent_(n,-1),trip_(n) {}\n\n    public:\n   \
    \     std::optional<I> arrival(int target) const {return times_.at(target);}\n\
    \        const std::vector<std::optional<I>>& arrivals() const {return times_;}\n\
    \        std::optional<std::vector<Id>> itinerary(int target) const {\n      \
    \      if(!arrival(target)) return std::nullopt;\n            std::vector<Id>\
    \ route;\n            for(int v=target;v!=source_;v=parent_[v]) route.push_back(trip_[v]);\n\
    \            std::reverse(route.begin(),route.end());\n            return route;\n\
    \        }\n    };\n\n    ScheduledEarliestArrival(int n,std::span<const ScheduledTrip>\
    \ trips):n_(n),trips_(trips.begin(),trips.end()) {\n        if(n<0) throw std::invalid_argument(\"\
    negative scheduled route size\");\n        for(auto [u,v,d,a]:trips_) {\n    \
    \        check(u);check(v);\n            if(a<d) throw std::invalid_argument(\"\
    arrival precedes departure\");\n        }\n        links_.resize(n);\n       \
    \ std::vector<Id> order(trips_.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \        std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n            const\
    \ auto& a=trips_[i];const auto& b=trips_[j];\n            return std::tuple{a.from,a.to,a.departure,i}<std::tuple{b.from,b.to,b.departure,j};\n\
    \        });\n        for(Id i:order) {\n            const auto& t=trips_[i];\n\
    \            auto& row=links_[t.from];\n            if(row.empty() || row.back().to!=t.to)\
    \ row.push_back({t.to,{},{}});\n            row.back().ordered.push_back(i);\n\
    \        }\n        for(auto& row:links_) for(auto& link:row) {\n            link.suffix_best.resize(link.ordered.size());\n\
    \            Id best=link.ordered.back();\n            for(Id j=link.ordered.size();j-->0;)\
    \ {\n                const Id a=link.ordered[j];\n                if(std::pair{trips_[a].arrival,a}<std::pair{trips_[best].arrival,best})\
    \ best=a;\n                link.suffix_best[j]=best;\n            }\n        }\n\
    \    }\n\n    Paths earliest_from(int source,I start_time) const {\n        check(source);\n\
    \        Paths out(n_,source);\n        out.times_[source]=start_time;\n     \
    \   using Item=std::pair<I,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        queue.emplace(start_time,source);\n        while(!queue.empty())\
    \ {\n            const auto [time,u]=queue.top();queue.pop();\n            if(*out.times_[u]!=time)\
    \ continue;\n            for(const Link& link:links_[u]) {\n                const\
    \ auto it=std::lower_bound(link.ordered.begin(),link.ordered.end(),time,\n   \
    \                 [&](Id j,I t){return trips_[j].departure<t;});\n           \
    \     if(it==link.ordered.end()) continue;\n                const Id id=link.suffix_best[it-link.ordered.begin()];\n\
    \                const auto arrive=trips_[id].arrival;\n                if(!out.times_[link.to]\
    \ || arrive<*out.times_[link.to]) {\n                    out.times_[link.to]=arrive;out.parent_[link.to]=u;out.trip_[link.to]=id;\n\
    \                    queue.emplace(arrive,link.to);\n                }\n     \
    \       }\n        }\n        return out;\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 4 \"tests/daily_reduction_and_timetable.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/daily_reduction_and_timetable.cpp\"\n#include <limits>\n#line 9 \"\
    tests/daily_reduction_and_timetable.cpp\"\n#include <random>\n#line 12 \"tests/daily_reduction_and_timetable.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(128467);\n\
    \    auto draw=[&](unsigned x){return static_cast<int>(gen()%x);};\n    for(int\
    \ it=0;it<2900;++it) {\n        const int n=draw(18);\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<n;++i)\
    \ for(int j=i+1;j<n;++j) if(!draw(4)) {\n            edges.emplace_back(order[i],order[j]);\n\
    \            if(!draw(3)) edges.push_back(edges.back());\n        }\n        std::shuffle(edges.begin(),edges.end(),gen);\n\
    \        std::vector<std::size_t> expected;\n        for(std::size_t i=0;i<edges.size();++i)\
    \ {\n            const auto [s,t]=edges[i];\n            if(std::find(edges.begin(),edges.end(),edges[i])!=edges.begin()+i)\
    \ continue;\n            std::vector<bool> seen(n);\n            seen[s]=true;\n\
    \            for(int u:order) if(seen[u]) for(auto [a,b]:edges)\n            \
    \    if(a==u && std::pair{a,b}!=std::pair{s,t}) seen[b]=true;\n            if(!seen[t])\
    \ expected.push_back(i);\n        }\n        assert(dag_transitive_reduction(n,edges)==expected);\n\
    \    }\n    const std::vector<std::pair<int,int>> cycle{ {0,1}, {1,2}, {2,0} },loop{\
    \ {0,0} };\n    assert(!dag_transitive_reduction(3,cycle));\n    assert(!dag_transitive_reduction(1,loop));\n\
    \    {\n        // Over 64 tested targets and over 64 essential target bits across\
    \ blocks.\n        std::vector<std::pair<int,int>> edges;\n        for(int v=1;v<150;++v)\
    \ edges.emplace_back(0,v);\n        for(int v=1;v<149;++v) edges.emplace_back(v,v+1);\n\
    \        const auto x=dag_transitive_reduction(150,edges);\n        assert(x->size()==149\
    \ && x->front()==0 && x->at(1)==149);\n    }\n    for(int it=0;it<2600;++it) {\n\
    \        const int n=1+draw(12),m=draw(45);\n        std::vector<ScheduledTrip>\
    \ trips;\n        for(int i=0;i<m;++i) {\n            const int time=draw(41)-20;\n\
    \            trips.push_back({draw(n),draw(n),time,time+draw(9)});\n        }\n\
    \        ScheduledEarliestArrival schedule(n,trips);\n        for(int j=0;j<4;++j)\
    \ {\n            const int s=draw(n),start=draw(47)-23;\n            std::vector<std::optional<std::int64_t>>\
    \ expected(n);\n            expected[s]=start;\n            for(int k=0;k<n;++k)\
    \ for(auto t:trips)\n                if(expected[t.from] && *expected[t.from]<=t.departure\
    \ &&\n                    (!expected[t.to] || t.arrival<*expected[t.to])) expected[t.to]=t.arrival;\n\
    \            const auto x=schedule.earliest_from(s,start);\n            assert(x.arrivals()==expected);\n\
    \            for(int v=0;v<n;++v) {\n                const auto ids=x.itinerary(v);\n\
    \                assert(bool(ids)==bool(expected[v]));\n                if(ids)\
    \ {\n                    int u=s;std::int64_t time=start;\n                  \
    \  for(auto i:*ids) {\n                        const auto tr=trips.at(i);\n  \
    \                      assert(tr.from==u && tr.departure>=time);\n           \
    \             time=tr.arrival;u=tr.to;\n                    }\n              \
    \      assert(u==v && time==expected[v]);\n                }\n            }\n\
    \        }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ScheduledTrip> trips{ {0,1,lo,hi}, {0,1,0,0}, {1,2,0,hi},\
    \ {2,1,hi,hi} };\n    const ScheduledEarliestArrival schedule(3,trips);\n    auto\
    \ x=schedule.earliest_from(0,lo);\n    const std::vector<std::size_t> optimal{1,2};\n\
    \    assert(x.arrival(2)==hi && x.itinerary(2)==optimal);\n}\n"
  code: "#include \"../daily/graph/DAGTransitiveReduction.hpp\"\n#include \"../daily/graph/ScheduledEarliestArrival.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <random>\n#include <utility>\n\
    #include <vector>\nusing namespace eez::daily;\n\nint main() {\n    std::mt19937\
    \ gen(128467);\n    auto draw=[&](unsigned x){return static_cast<int>(gen()%x);};\n\
    \    for(int it=0;it<2900;++it) {\n        const int n=draw(18);\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<n;++i)\
    \ for(int j=i+1;j<n;++j) if(!draw(4)) {\n            edges.emplace_back(order[i],order[j]);\n\
    \            if(!draw(3)) edges.push_back(edges.back());\n        }\n        std::shuffle(edges.begin(),edges.end(),gen);\n\
    \        std::vector<std::size_t> expected;\n        for(std::size_t i=0;i<edges.size();++i)\
    \ {\n            const auto [s,t]=edges[i];\n            if(std::find(edges.begin(),edges.end(),edges[i])!=edges.begin()+i)\
    \ continue;\n            std::vector<bool> seen(n);\n            seen[s]=true;\n\
    \            for(int u:order) if(seen[u]) for(auto [a,b]:edges)\n            \
    \    if(a==u && std::pair{a,b}!=std::pair{s,t}) seen[b]=true;\n            if(!seen[t])\
    \ expected.push_back(i);\n        }\n        assert(dag_transitive_reduction(n,edges)==expected);\n\
    \    }\n    const std::vector<std::pair<int,int>> cycle{ {0,1}, {1,2}, {2,0} },loop{\
    \ {0,0} };\n    assert(!dag_transitive_reduction(3,cycle));\n    assert(!dag_transitive_reduction(1,loop));\n\
    \    {\n        // Over 64 tested targets and over 64 essential target bits across\
    \ blocks.\n        std::vector<std::pair<int,int>> edges;\n        for(int v=1;v<150;++v)\
    \ edges.emplace_back(0,v);\n        for(int v=1;v<149;++v) edges.emplace_back(v,v+1);\n\
    \        const auto x=dag_transitive_reduction(150,edges);\n        assert(x->size()==149\
    \ && x->front()==0 && x->at(1)==149);\n    }\n    for(int it=0;it<2600;++it) {\n\
    \        const int n=1+draw(12),m=draw(45);\n        std::vector<ScheduledTrip>\
    \ trips;\n        for(int i=0;i<m;++i) {\n            const int time=draw(41)-20;\n\
    \            trips.push_back({draw(n),draw(n),time,time+draw(9)});\n        }\n\
    \        ScheduledEarliestArrival schedule(n,trips);\n        for(int j=0;j<4;++j)\
    \ {\n            const int s=draw(n),start=draw(47)-23;\n            std::vector<std::optional<std::int64_t>>\
    \ expected(n);\n            expected[s]=start;\n            for(int k=0;k<n;++k)\
    \ for(auto t:trips)\n                if(expected[t.from] && *expected[t.from]<=t.departure\
    \ &&\n                    (!expected[t.to] || t.arrival<*expected[t.to])) expected[t.to]=t.arrival;\n\
    \            const auto x=schedule.earliest_from(s,start);\n            assert(x.arrivals()==expected);\n\
    \            for(int v=0;v<n;++v) {\n                const auto ids=x.itinerary(v);\n\
    \                assert(bool(ids)==bool(expected[v]));\n                if(ids)\
    \ {\n                    int u=s;std::int64_t time=start;\n                  \
    \  for(auto i:*ids) {\n                        const auto tr=trips.at(i);\n  \
    \                      assert(tr.from==u && tr.departure>=time);\n           \
    \             time=tr.arrival;u=tr.to;\n                    }\n              \
    \      assert(u==v && time==expected[v]);\n                }\n            }\n\
    \        }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<ScheduledTrip> trips{ {0,1,lo,hi}, {0,1,0,0}, {1,2,0,hi},\
    \ {2,1,hi,hi} };\n    const ScheduledEarliestArrival schedule(3,trips);\n    auto\
    \ x=schedule.earliest_from(0,lo);\n    const std::vector<std::size_t> optimal{1,2};\n\
    \    assert(x.arrival(2)==hi && x.itinerary(2)==optimal);\n}\n"
  dependsOn:
  - daily/graph/DAGTransitiveReduction.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/graph/ScheduledEarliestArrival.hpp
  isVerificationFile: false
  path: tests/daily_reduction_and_timetable.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_reduction_and_timetable.cpp
layout: document
redirect_from:
- /library/tests/daily_reduction_and_timetable.cpp
- /library/tests/daily_reduction_and_timetable.cpp.html
title: tests/daily_reduction_and_timetable.cpp
---
