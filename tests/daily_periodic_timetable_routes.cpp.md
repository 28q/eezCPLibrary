---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/PeriodicTimetableRoutes.hpp
    title: "\u5468\u671F\u7684\u306A\u6642\u523B\u8868\u306E\u6700\u65E9\u5230\u7740\
      \u30FB\u6700\u9045\u51FA\u767A (PeriodicTimetableRoutes)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/PeriodicTimetableRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/PeriodicTimetableRoutes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PeriodicTripArc\
    \ {\n    int from,to;\n    std::uint64_t first,period,duration;\n    std::optional<std::uint64_t>\
    \ last = std::nullopt;\n};\nstruct TimedRouteStep { std::size_t arc_id; std::uint64_t\
    \ departure,arrival; };\nstruct PeriodicTimetableRoute { std::uint64_t departure,arrival;\
    \ std::vector<TimedRouteStep> rides; };\n\nclass PeriodicTimetableRoutes {\n \
    \   using W = std::uint64_t;\n    using Id = std::size_t;\n    std::vector<PeriodicTripArc>\
    \ arcs;\n    std::vector<std::vector<Id>> out,in;\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative timetable graph\
    \ size\");\n        return n;\n    }\n    void check(int v) const {\n        if\
    \ (v < 0 || static_cast<Id>(v) >= out.size()) throw std::out_of_range(\"timetable\
    \ vertex\");\n    }\n    static std::optional<W> next_trip(const PeriodicTripArc&\
    \ a,W t) {\n        constexpr W max = std::numeric_limits<W>::max();\n       \
    \ W dep = a.first;\n        if (t > a.first) {\n            if (!a.period) return\
    \ std::nullopt;\n            const W mod = (t-a.first)%a.period, wait = mod ?\
    \ a.period-mod : 0;\n            if (wait > max-t) return std::nullopt;\n    \
    \        dep = t+wait;\n        }\n        if ((a.last && dep > *a.last) || a.duration\
    \ > max-dep) return std::nullopt;\n        return dep;\n    }\n    static std::optional<W>\
    \ previous_trip(const PeriodicTripArc& a,W deadline) {\n        if (deadline <\
    \ a.duration) return std::nullopt;\n        W cap = deadline-a.duration;\n   \
    \     if (a.last) cap = std::min(cap,*a.last);\n        if (cap < a.first) return\
    \ std::nullopt;\n        return a.period ? cap-(cap-a.first)%a.period : a.first;\n\
    \    }\n    std::optional<PeriodicTimetableRoute> solve(int s,int t,W time,bool\
    \ reverse) const {\n        check(s); check(t);\n        if (s == t) return PeriodicTimetableRoute{time,time,{}};\n\
    \        const int start = reverse ? t : s, finish = reverse ? s : t;\n      \
    \  std::vector<std::optional<W>> best(out.size());\n        std::vector<TimedRouteStep>\
    \ used(out.size());\n        using Item = std::pair<W,int>;\n        auto compare\
    \ = [reverse](Item a,Item b) { return reverse ? a.first < b.first : a.first >\
    \ b.first; };\n        std::priority_queue<Item,std::vector<Item>,decltype(compare)>\
    \ q(compare);\n        best[start] = time;\n        q.emplace(time,start);\n \
    \       while (!q.empty()) {\n            const auto [x,u] = q.top(); q.pop();\n\
    \            if (x != *best[u]) continue;\n            if (u == finish) break;\n\
    \            for (Id id : reverse ? in[u] : out[u]) {\n                const auto&\
    \ a = arcs[id];\n                const int v = reverse ? a.from : a.to;\n    \
    \            const auto dep = reverse ? previous_trip(a,x) : next_trip(a,x);\n\
    \                if (!dep) continue;\n                const W arrival = *dep+a.duration,\
    \ candidate = reverse ? *dep : arrival;\n                if (!best[v] || (reverse\
    \ ? candidate > *best[v] : candidate < *best[v])) {\n                    best[v]\
    \ = candidate;\n                    used[v] = {id,*dep,arrival};\n           \
    \         q.emplace(candidate,v);\n                }\n            }\n        }\n\
    \        if (!best[finish]) return std::nullopt;\n        PeriodicTimetableRoute\
    \ result{0,0,{}};\n        for (int v = finish; v != start;) {\n            const\
    \ auto step = used[v];\n            result.rides.push_back(step);\n          \
    \  v = reverse ? arcs[step.arc_id].to : arcs[step.arc_id].from;\n        }\n \
    \       if (!reverse) std::reverse(result.rides.begin(),result.rides.end());\n\
    \        result.departure = result.rides.front().departure;\n        result.arrival\
    \ = result.rides.back().arrival;\n        return result;\n    }\n\npublic:\n \
    \   PeriodicTimetableRoutes(int n,std::span<const PeriodicTripArc> input)\n  \
    \      : arcs(input.begin(),input.end()),out(checked(n)),in(n) {\n        for\
    \ (Id i = 0; i < arcs.size(); ++i) {\n            auto [u,v,f,p,d,l] = arcs[i];\n\
    \            check(u); check(v);\n            if (l && *l < f) throw std::invalid_argument(\"\
    last timetable departure precedes first\");\n            out[u].push_back(i);\n\
    \            in[v].push_back(i);\n        }\n    }\n    std::optional<PeriodicTimetableRoute>\
    \ earliest(int u,int v,W ready) const {\n        return solve(u,v,ready,false);\n\
    \    }\n    std::optional<PeriodicTimetableRoute> latest(int u,int v,W deadline)\
    \ const {\n        return solve(u,v,deadline,true);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_periodic_timetable_routes.cpp\"\n#include\
    \ <cassert>\n#include <random>\n#include <sstream>\n\nusing namespace eez::daily;\n\
    using W=std::uint64_t;\nstatic void sample(const char* text,int want) {\n    std::istringstream\
    \ in(text); int n,m,s,t;in>>n>>m>>s>>t;\n    std::vector<PeriodicTripArc> arcs;\n\
    \    while(m--) {\n        int u,v;W trip,period;in>>u>>v>>trip>>period;\n   \
    \     arcs.push_back({u-1,v-1,0,period,trip});arcs.push_back({v-1,u-1,0,period,trip});\n\
    \    }\n    const auto a=PeriodicTimetableRoutes(n,arcs).earliest(s-1,t-1,0);\n\
    \    assert((a?static_cast<int>(a->arrival):-1)==want);\n}\nint main() {\n   \
    \ std::mt19937 rng(197647);\n    constexpr W H=160;\n    for(int trial=0;trial<4300;++trial)\
    \ {\n        const int n=1+rng()%8,s=rng()%n,t=rng()%n;\n        const W ready=rng()%18,\
    \ deadline=rng()%90;\n        std::vector<PeriodicTripArc> arcs;\n        for(int\
    \ m=rng()%30;m;--m) {\n            PeriodicTripArc a{static_cast<int>(rng()%n),static_cast<int>(rng()%n),\n\
    \                rng()%13,rng()%10,rng()%9};\n            if(rng()%3==0)a.last=a.first+rng()%25;\n\
    \            arcs.push_back(a);\n        }\n        std::vector<std::vector<int>>\
    \ graph((H+1)*n),reverse(graph.size());\n        auto link=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};\n\
    \        for(W x=0;x<H;++x)for(int v=0;v<n;++v)link(static_cast<int>(x*n+v),static_cast<int>((x+1)*n+v));\n\
    \        for(const auto& a:arcs)for(W dep=a.first;dep<=H && (!a.last||dep<=*a.last);)\
    \ {\n            if(dep+a.duration<=H)link(static_cast<int>(dep*n+a.from),static_cast<int>((dep+a.duration)*n+a.to));\n\
    \            if(!a.period)break;\n            dep+=a.period;\n        }\n    \
    \    auto reach=[&](const auto& g,int start) {\n            std::vector<bool>\
    \ seen(g.size());\n            std::vector<int> q{start};seen[start]=true;\n \
    \           for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(!seen[v]){seen[v]=true;q.push_back(v);}\n\
    \            return seen;\n        };\n        const auto f=reach(graph,static_cast<int>(ready*n+s));\n\
    \        const auto b=reach(reverse,static_cast<int>(deadline*n+t));\n       \
    \ std::optional<W> min,max;\n        for(W x=0;x<=H;++x) {\n            if(!min&&f[x*n+t])min=x;\n\
    \            if(b[x*n+s])max=x;\n        }\n        const PeriodicTimetableRoutes\
    \ x(n,arcs);\n        const auto ea=x.earliest(s,t,ready),ld=x.latest(s,t,deadline);\n\
    \        assert(bool(ea)==bool(min)&&bool(ld)==bool(max));\n        if(ea)assert(ea->arrival==*min);\n\
    \        if(ld)assert(ld->departure==*max);\n        for(auto a:{ea,ld})if(a)\
    \ {\n            int v=s;W now=a->departure;\n            if(s!=t)assert(!a->rides.empty()&&a->departure==a->rides.front().departure);\n\
    \            for(auto e:a->rides) {\n                const auto p=arcs[e.arc_id];\n\
    \                assert(p.from==v && e.departure>=now && e.departure>=p.first\
    \ && (!p.last || e.departure<=*p.last));\n                assert((p.period?(e.departure-p.first)%p.period==0:e.departure==p.first));\n\
    \                assert(e.arrival==e.departure+p.duration);\n                now=e.arrival;v=p.to;\n\
    \            }\n            assert(v==t&&a->arrival==now);\n        }\n      \
    \  if(ea)assert(ea->departure>=ready);\n        if(ld)assert(ld->arrival<=deadline);\n\
    \    }\n    sample(\"3 2 1 3 1 2 2 3 2 3 3 4\",7);\n    sample(\"3 2 3 1 1 2 2\
    \ 3 2 3 3 4\",5);\n    sample(\"3 0 3 1\",-1);\n    sample(\"9 14 6 7 3 1 4 1\
    \ 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 8 3 2 7 9 5 2 8 4 1 9 7 1 6 9 3 9\
    \ 9 3 7 5 1 5 8 2 9 7 4 9 4 4\",26);\n    constexpr auto max=std::numeric_limits<W>::max();\n\
    \    const std::vector<PeriodicTripArc> wide{ {0,1,max-2,2,0}, {1,2,max,0,0},\
    \ {0,2,max,1,1} };\n    const PeriodicTimetableRoutes x(3,wide);\n    assert(x.earliest(0,2,max-1)->arrival==max);\n\
    \    assert(x.latest(0,2,max)->departure==max);\n    assert(!x.latest(0,2,max-1));\n\
    \    constexpr int n=120000;std::vector<PeriodicTripArc> line;\n    for(int v=1;v<n;++v)line.push_back({v-1,v,0,1,1});\n\
    \    const PeriodicTimetableRoutes big(n,line);\n    assert(big.earliest(0,n-1,11)->arrival==n+10);\n\
    \    assert(big.latest(0,n-1,n+8)->departure==9);\n}\n"
  code: "#include \"../daily/graph/PeriodicTimetableRoutes.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <sstream>\n\nusing namespace eez::daily;\nusing W=std::uint64_t;\n\
    static void sample(const char* text,int want) {\n    std::istringstream in(text);\
    \ int n,m,s,t;in>>n>>m>>s>>t;\n    std::vector<PeriodicTripArc> arcs;\n    while(m--)\
    \ {\n        int u,v;W trip,period;in>>u>>v>>trip>>period;\n        arcs.push_back({u-1,v-1,0,period,trip});arcs.push_back({v-1,u-1,0,period,trip});\n\
    \    }\n    const auto a=PeriodicTimetableRoutes(n,arcs).earliest(s-1,t-1,0);\n\
    \    assert((a?static_cast<int>(a->arrival):-1)==want);\n}\nint main() {\n   \
    \ std::mt19937 rng(197647);\n    constexpr W H=160;\n    for(int trial=0;trial<4300;++trial)\
    \ {\n        const int n=1+rng()%8,s=rng()%n,t=rng()%n;\n        const W ready=rng()%18,\
    \ deadline=rng()%90;\n        std::vector<PeriodicTripArc> arcs;\n        for(int\
    \ m=rng()%30;m;--m) {\n            PeriodicTripArc a{static_cast<int>(rng()%n),static_cast<int>(rng()%n),\n\
    \                rng()%13,rng()%10,rng()%9};\n            if(rng()%3==0)a.last=a.first+rng()%25;\n\
    \            arcs.push_back(a);\n        }\n        std::vector<std::vector<int>>\
    \ graph((H+1)*n),reverse(graph.size());\n        auto link=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};\n\
    \        for(W x=0;x<H;++x)for(int v=0;v<n;++v)link(static_cast<int>(x*n+v),static_cast<int>((x+1)*n+v));\n\
    \        for(const auto& a:arcs)for(W dep=a.first;dep<=H && (!a.last||dep<=*a.last);)\
    \ {\n            if(dep+a.duration<=H)link(static_cast<int>(dep*n+a.from),static_cast<int>((dep+a.duration)*n+a.to));\n\
    \            if(!a.period)break;\n            dep+=a.period;\n        }\n    \
    \    auto reach=[&](const auto& g,int start) {\n            std::vector<bool>\
    \ seen(g.size());\n            std::vector<int> q{start};seen[start]=true;\n \
    \           for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(!seen[v]){seen[v]=true;q.push_back(v);}\n\
    \            return seen;\n        };\n        const auto f=reach(graph,static_cast<int>(ready*n+s));\n\
    \        const auto b=reach(reverse,static_cast<int>(deadline*n+t));\n       \
    \ std::optional<W> min,max;\n        for(W x=0;x<=H;++x) {\n            if(!min&&f[x*n+t])min=x;\n\
    \            if(b[x*n+s])max=x;\n        }\n        const PeriodicTimetableRoutes\
    \ x(n,arcs);\n        const auto ea=x.earliest(s,t,ready),ld=x.latest(s,t,deadline);\n\
    \        assert(bool(ea)==bool(min)&&bool(ld)==bool(max));\n        if(ea)assert(ea->arrival==*min);\n\
    \        if(ld)assert(ld->departure==*max);\n        for(auto a:{ea,ld})if(a)\
    \ {\n            int v=s;W now=a->departure;\n            if(s!=t)assert(!a->rides.empty()&&a->departure==a->rides.front().departure);\n\
    \            for(auto e:a->rides) {\n                const auto p=arcs[e.arc_id];\n\
    \                assert(p.from==v && e.departure>=now && e.departure>=p.first\
    \ && (!p.last || e.departure<=*p.last));\n                assert((p.period?(e.departure-p.first)%p.period==0:e.departure==p.first));\n\
    \                assert(e.arrival==e.departure+p.duration);\n                now=e.arrival;v=p.to;\n\
    \            }\n            assert(v==t&&a->arrival==now);\n        }\n      \
    \  if(ea)assert(ea->departure>=ready);\n        if(ld)assert(ld->arrival<=deadline);\n\
    \    }\n    sample(\"3 2 1 3 1 2 2 3 2 3 3 4\",7);\n    sample(\"3 2 3 1 1 2 2\
    \ 3 2 3 3 4\",5);\n    sample(\"3 0 3 1\",-1);\n    sample(\"9 14 6 7 3 1 4 1\
    \ 5 9 2 6 5 3 5 8 9 7 9 3 2 3 8 4 6 2 6 4 3 8 3 2 7 9 5 2 8 4 1 9 7 1 6 9 3 9\
    \ 9 3 7 5 1 5 8 2 9 7 4 9 4 4\",26);\n    constexpr auto max=std::numeric_limits<W>::max();\n\
    \    const std::vector<PeriodicTripArc> wide{ {0,1,max-2,2,0}, {1,2,max,0,0},\
    \ {0,2,max,1,1} };\n    const PeriodicTimetableRoutes x(3,wide);\n    assert(x.earliest(0,2,max-1)->arrival==max);\n\
    \    assert(x.latest(0,2,max)->departure==max);\n    assert(!x.latest(0,2,max-1));\n\
    \    constexpr int n=120000;std::vector<PeriodicTripArc> line;\n    for(int v=1;v<n;++v)line.push_back({v-1,v,0,1,1});\n\
    \    const PeriodicTimetableRoutes big(n,line);\n    assert(big.earliest(0,n-1,11)->arrival==n+10);\n\
    \    assert(big.latest(0,n-1,n+8)->departure==9);\n}\n"
  dependsOn:
  - daily/graph/PeriodicTimetableRoutes.hpp
  isVerificationFile: false
  path: tests/daily_periodic_timetable_routes.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_periodic_timetable_routes.cpp
layout: document
redirect_from:
- /library/tests/daily_periodic_timetable_routes.cpp
- /library/tests/daily_periodic_timetable_routes.cpp.html
title: tests/daily_periodic_timetable_routes.cpp
---
