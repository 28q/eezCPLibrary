---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineLifetimes.hpp
    title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
  - icon: ':warning:'
    path: daily/graph/OfflineDynamicReachability.hpp
    title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6709\u5411\u30B0\u30E9\
      \u30D5\u306E\u5230\u9054\u53EF\u80FD\u6027 (OfflineDynamicReachability)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/OfflineDynamicReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicReachability.hpp.html\n\
    #line 2 \"daily/algorithm/OfflineLifetimes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct Lifetime { int begin, end, id; };\n\n// At\
    \ each time t, calls answer(t) with all begin <= t < end events applied\n// to\
    \ the initial state. Overlapping occurrences of the same ID apply twice.\n// Application\
    \ order is unspecified; answers must be independent of it.\n// State supplies\
    \ snapshot(), apply(id), rollback(token), answer(t).\n// Outputs written by answer()\
    \ must survive rollback.\ntemplate<class State>\nvoid run_lifetimes(int times,\
    \ std::span<const Lifetime> events, State& state) {\n    assert(times >= 0);\n\
    \    std::size_t size = 1;\n    while (size < std::size_t(times)) size *= 2;\n\
    \    if (times == 0) return;\n    std::vector<std::vector<int>> buckets(2 * size);\n\
    \    for (auto [begin, end, id] : events) {\n        assert(0 <= begin && begin\
    \ <= end && end <= times);\n        auto l = size + begin, r = size + end;\n \
    \       for (; l < r; l /= 2, r /= 2) {\n            if (l % 2) buckets[l++].push_back(id);\n\
    \            if (r % 2) buckets[--r].push_back(id);\n        }\n    }\n    auto\
    \ visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void\
    \ {\n        if (l >= std::size_t(times)) return;\n        const auto saved =\
    \ state.snapshot();\n        for (int id : buckets[i]) state.apply(id);\n    \
    \    if (r-l == 1) state.answer(int(l));\n        else {\n            auto m =\
    \ l+(r-l)/2;\n            self(self, 2*i, l, m);\n            self(self, 2*i+1,\
    \ m, r);\n        }\n        state.rollback(saved);\n    };\n    visit(visit,\
    \ 1, 0, size);\n}\n\n} // namespace eez::daily\n#line 4 \"daily/graph/OfflineDynamicReachability.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#line 7 \"daily/graph/OfflineDynamicReachability.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#line 10 \"daily/graph/OfflineDynamicReachability.hpp\"\
    \n#include <stdexcept>\n#line 12 \"daily/graph/OfflineDynamicReachability.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DirectedArcLifetime { int from,to; long long\
    \ begin,end; };\nenum class ReachabilityQueryKind { pair, from_count, total_pairs\
    \ };\nstruct TimedReachabilityQuery {\n    long long time;\n    ReachabilityQueryKind\
    \ kind;\n    int from = 0, to = 0;\n};\n\n// Answers include length-zero paths.\
    \ Arc lifetimes are half-open.\ninline std::vector<std::uint64_t> offline_dynamic_reachability(\n\
    \    int n,std::span<const DirectedArcLifetime> arcs,\n    std::span<const TimedReachabilityQuery>\
    \ queries) {\n    using Word = std::uint64_t;\n    using Id = std::size_t;\n \
    \   if (n < 0) throw std::invalid_argument(\"negative dynamic reachability size\"\
    );\n    if (arcs.size() > static_cast<Id>(std::numeric_limits<int>::max()) ||\n\
    \        queries.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"dynamic reachability input too large\");\n\
    \    auto check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    dynamic reachability vertex\");\n    };\n    std::vector<long long> times;\n \
    \   times.reserve(queries.size());\n    for (const auto [t,kind,u,v] : queries)\
    \ {\n        if (kind == ReachabilityQueryKind::pair) { check(u); check(v); }\n\
    \        else if (kind == ReachabilityQueryKind::from_count) check(u);\n     \
    \   else if (kind != ReachabilityQueryKind::total_pairs)\n            throw std::invalid_argument(\"\
    unknown dynamic reachability query kind\");\n        times.push_back(t);\n   \
    \ }\n    std::sort(times.begin(),times.end());\n    times.erase(std::unique(times.begin(),times.end()),times.end());\n\
    \    auto rank = [&](long long t) {\n        return static_cast<int>(std::lower_bound(times.begin(),times.end(),t)-times.begin());\n\
    \    };\n    std::vector<Lifetime> events;\n    for (Id i = 0; i < arcs.size();\
    \ ++i) {\n        const auto [u,v,l,r] = arcs[i];\n        check(u); check(v);\n\
    \        if (l > r) throw std::invalid_argument(\"reversed arc lifetime\");\n\
    \        const int a = rank(l), b = rank(r);\n        if (u != v && a != b) events.push_back({a,b,static_cast<int>(i)});\n\
    \    }\n    std::vector<Word> output(queries.size());\n    if (times.empty())\
    \ return output;\n    std::vector<std::vector<Id>> by_time(times.size());\n  \
    \  for (Id q = 0; q < queries.size(); ++q) by_time[rank(queries[q].time)].push_back(q);\n\
    \n    struct State {\n        struct Change { Id offset; Word bits; };\n     \
    \   int n;\n        Id width;\n        std::span<const DirectedArcLifetime> arcs;\n\
    \        std::span<const TimedReachabilityQuery> queries;\n        const std::vector<std::vector<Id>>&\
    \ by_time;\n        std::vector<Word>& result;\n        std::vector<Word> matrix;\n\
    \        std::vector<int> count;\n        std::vector<Change> history;\n     \
    \   Word total;\n\n        State(int vertices,std::span<const DirectedArcLifetime>\
    \ e,\n              std::span<const TimedReachabilityQuery> q,const std::vector<std::vector<Id>>&\
    \ at,\n              std::vector<Word>& out)\n            : n(vertices),width((static_cast<Id>(vertices)+63)/64),arcs(e),queries(q),\n\
    \              by_time(at),result(out),count(vertices,1),total(vertices) {\n \
    \           if (width && static_cast<Id>(n) > matrix.max_size()/width)\n     \
    \           throw std::length_error(\"dynamic reachability bit matrix\");\n  \
    \          matrix.resize(static_cast<Id>(n)*width);\n            for (int u =\
    \ 0; u < n; ++u)\n                matrix[static_cast<Id>(u)*width+u/64] = bit(u);\n\
    \        }\n        static Word bit(int u) { return Word{1}<<(u%64); }\n     \
    \   bool has(int u,int v) const { return matrix[static_cast<Id>(u)*width+v/64]&bit(v);\
    \ }\n        Id snapshot() const { return history.size(); }\n        void apply(int\
    \ i) {\n            const int u = arcs[i].from, v = arcs[i].to;\n            if\
    \ (has(u,v)) return;\n            for (int x = 0; x < n; ++x) if (has(x,u)) {\n\
    \                const Id row = static_cast<Id>(x)*width, src = static_cast<Id>(v)*width;\n\
    \                int delta = 0;\n                for (Id w = 0; w < width; ++w)\
    \ {\n                    const Word added = matrix[src+w]&~matrix[row+w];\n  \
    \                  if (added) {\n                        matrix[row+w] |= added;\n\
    \                        history.push_back({row+w,added});\n                 \
    \       delta += std::popcount(added);\n                    }\n              \
    \  }\n                count[x] += delta; total += delta;\n            }\n    \
    \    }\n        void rollback(Id token) {\n            while (history.size() >\
    \ token) {\n                auto [i,b] = history.back(); history.pop_back();\n\
    \                matrix[i] ^= b;\n                const int delta = std::popcount(b);\n\
    \                count[i/width] -= delta; total -= delta;\n            }\n   \
    \     }\n        void answer(int t) {\n            for (Id i : by_time[t]) {\n\
    \                const auto q = queries[i];\n                if (q.kind == ReachabilityQueryKind::pair)\
    \ result[i] = has(q.from,q.to);\n                else if (q.kind == ReachabilityQueryKind::from_count)\
    \ result[i] = count[q.from];\n                else result[i] = total;\n      \
    \      }\n        }\n    } state(n,arcs,queries,by_time,output);\n    run_lifetimes(static_cast<int>(times.size()),events,state);\n\
    \    return output;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_offline_dynamic_reachability.cpp\"\
    \n#include <random>\n\nusing namespace eez::daily;\nusing Kind=ReachabilityQueryKind;\n\
    static std::uint64_t oracle(int n,const std::vector<DirectedArcLifetime>& arcs,TimedReachabilityQuery\
    \ q) {\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v,l,r]:arcs)\
    \ if(l<=q.time && q.time<r) g[u].push_back(v);\n    auto bfs=[&](int s) {\n  \
    \      std::vector<bool> seen(n);\n        std::vector<int> todo{s}; seen[s]=true;\n\
    \        for(std::size_t i=0;i<todo.size();++i)\n            for(int v:g[todo[i]])\
    \ if(!seen[v]) {seen[v]=true;todo.push_back(v);}\n        return seen;\n    };\n\
    \    if(q.kind==Kind::pair) return bfs(q.from)[q.to];\n    if(q.kind==Kind::from_count)\
    \ {\n        const auto s=bfs(q.from);\n        return std::count(s.begin(),s.end(),true);\n\
    \    }\n    std::uint64_t answer=0;\n    for(int s=0;s<n;++s) {\n        const\
    \ auto v=bfs(s);\n        answer+=std::count(v.begin(),v.end(),true);\n    }\n\
    \    return answer;\n}\nint main() {\n    std::mt19937 rng(125407);\n    for(int\
    \ trial=0;trial<3600;++trial) {\n        const int n=trial%61==0?130:1+rng()%18;\n\
    \        std::vector<DirectedArcLifetime> e;\n        std::vector<TimedReachabilityQuery>\
    \ query;\n        for(int m=rng()%70;m;--m) {\n            int u=rng()%n,v=rng()%n,l=static_cast<int>(rng()%24)-12,r=l+rng()%23;\n\
    \            e.push_back({u,v,l,r});\n            if(m%7==0)e.push_back({u,v,l,r});\n\
    \        }\n        for(int q=31;q;--q) {\n            const long long t=static_cast<int>(rng()%42)-19;\n\
    \            query.push_back({t,static_cast<Kind>(rng()%3),static_cast<int>(rng()%n),static_cast<int>(rng()%n)});\n\
    \        }\n        const auto got=offline_dynamic_reachability(n,e,query);\n\
    \        for(std::size_t i=0;i<query.size();++i) assert(got[i]==oracle(n,e,query[i]));\n\
    \    }\n    constexpr int n=258;\n    std::vector<DirectedArcLifetime> e;\n  \
    \  for (int v=1;v<n;++v) e.push_back({v-1,v,-999,999});\n    e.push_back({n-1,0,12,15});\n\
    \    const std::vector<TimedReachabilityQuery> q{ {12,Kind::total_pairs},{-1000,Kind::total_pairs},\n\
    \        {1000,Kind::total_pairs},{15,Kind::total_pairs},{12,Kind::pair,256,17},{15,Kind::pair,256,17}\
    \ };\n    const auto got=offline_dynamic_reachability(n,e,q);\n    assert((got==std::vector<std::uint64_t>{n*n,n,n,n*(n+1)/2,1,0}));\n\
    \    const auto lo=std::numeric_limits<long long>::min(), hi=std::numeric_limits<long\
    \ long>::max();\n    const std::vector<DirectedArcLifetime> wide{ {0,1,lo,hi}\
    \ };\n    const std::vector<TimedReachabilityQuery> bounds{ {hi,Kind::from_count,0},{lo,Kind::pair,0,1}\
    \ };\n    assert((offline_dynamic_reachability(2,wide,bounds)==std::vector<std::uint64_t>{1,1}));\n\
    \    assert((offline_dynamic_reachability(0,{},std::vector<TimedReachabilityQuery>{\
    \ {0,Kind::total_pairs} })\n            ==std::vector<std::uint64_t>{0}));\n}\n"
  code: "#include \"../daily/graph/OfflineDynamicReachability.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing Kind=ReachabilityQueryKind;\n\
    static std::uint64_t oracle(int n,const std::vector<DirectedArcLifetime>& arcs,TimedReachabilityQuery\
    \ q) {\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v,l,r]:arcs)\
    \ if(l<=q.time && q.time<r) g[u].push_back(v);\n    auto bfs=[&](int s) {\n  \
    \      std::vector<bool> seen(n);\n        std::vector<int> todo{s}; seen[s]=true;\n\
    \        for(std::size_t i=0;i<todo.size();++i)\n            for(int v:g[todo[i]])\
    \ if(!seen[v]) {seen[v]=true;todo.push_back(v);}\n        return seen;\n    };\n\
    \    if(q.kind==Kind::pair) return bfs(q.from)[q.to];\n    if(q.kind==Kind::from_count)\
    \ {\n        const auto s=bfs(q.from);\n        return std::count(s.begin(),s.end(),true);\n\
    \    }\n    std::uint64_t answer=0;\n    for(int s=0;s<n;++s) {\n        const\
    \ auto v=bfs(s);\n        answer+=std::count(v.begin(),v.end(),true);\n    }\n\
    \    return answer;\n}\nint main() {\n    std::mt19937 rng(125407);\n    for(int\
    \ trial=0;trial<3600;++trial) {\n        const int n=trial%61==0?130:1+rng()%18;\n\
    \        std::vector<DirectedArcLifetime> e;\n        std::vector<TimedReachabilityQuery>\
    \ query;\n        for(int m=rng()%70;m;--m) {\n            int u=rng()%n,v=rng()%n,l=static_cast<int>(rng()%24)-12,r=l+rng()%23;\n\
    \            e.push_back({u,v,l,r});\n            if(m%7==0)e.push_back({u,v,l,r});\n\
    \        }\n        for(int q=31;q;--q) {\n            const long long t=static_cast<int>(rng()%42)-19;\n\
    \            query.push_back({t,static_cast<Kind>(rng()%3),static_cast<int>(rng()%n),static_cast<int>(rng()%n)});\n\
    \        }\n        const auto got=offline_dynamic_reachability(n,e,query);\n\
    \        for(std::size_t i=0;i<query.size();++i) assert(got[i]==oracle(n,e,query[i]));\n\
    \    }\n    constexpr int n=258;\n    std::vector<DirectedArcLifetime> e;\n  \
    \  for (int v=1;v<n;++v) e.push_back({v-1,v,-999,999});\n    e.push_back({n-1,0,12,15});\n\
    \    const std::vector<TimedReachabilityQuery> q{ {12,Kind::total_pairs},{-1000,Kind::total_pairs},\n\
    \        {1000,Kind::total_pairs},{15,Kind::total_pairs},{12,Kind::pair,256,17},{15,Kind::pair,256,17}\
    \ };\n    const auto got=offline_dynamic_reachability(n,e,q);\n    assert((got==std::vector<std::uint64_t>{n*n,n,n,n*(n+1)/2,1,0}));\n\
    \    const auto lo=std::numeric_limits<long long>::min(), hi=std::numeric_limits<long\
    \ long>::max();\n    const std::vector<DirectedArcLifetime> wide{ {0,1,lo,hi}\
    \ };\n    const std::vector<TimedReachabilityQuery> bounds{ {hi,Kind::from_count,0},{lo,Kind::pair,0,1}\
    \ };\n    assert((offline_dynamic_reachability(2,wide,bounds)==std::vector<std::uint64_t>{1,1}));\n\
    \    assert((offline_dynamic_reachability(0,{},std::vector<TimedReachabilityQuery>{\
    \ {0,Kind::total_pairs} })\n            ==std::vector<std::uint64_t>{0}));\n}\n"
  dependsOn:
  - daily/graph/OfflineDynamicReachability.hpp
  - daily/algorithm/OfflineLifetimes.hpp
  isVerificationFile: false
  path: tests/daily_offline_dynamic_reachability.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_dynamic_reachability.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_dynamic_reachability.cpp
- /library/tests/daily_offline_dynamic_reachability.cpp.html
title: tests/daily_offline_dynamic_reachability.cpp
---
