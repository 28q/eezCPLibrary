---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/OfflineLifetimes.hpp
    title: "\u6709\u52B9\u671F\u9593\u4ED8\u304D\u306E\u8FFD\u52A0\u30FB\u524A\u9664\
      \u3092\u30AA\u30D5\u30E9\u30A4\u30F3\u51E6\u7406\u3059\u308B (OfflineLifetimes)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_offline_dynamic_reachability.cpp
    title: tests/daily_offline_dynamic_reachability.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicReachability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicReachability.hpp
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
    \    return output;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicReachability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicReachability.hpp.html\n\
    #include \"../algorithm/OfflineLifetimes.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DirectedArcLifetime\
    \ { int from,to; long long begin,end; };\nenum class ReachabilityQueryKind { pair,\
    \ from_count, total_pairs };\nstruct TimedReachabilityQuery {\n    long long time;\n\
    \    ReachabilityQueryKind kind;\n    int from = 0, to = 0;\n};\n\n// Answers\
    \ include length-zero paths. Arc lifetimes are half-open.\ninline std::vector<std::uint64_t>\
    \ offline_dynamic_reachability(\n    int n,std::span<const DirectedArcLifetime>\
    \ arcs,\n    std::span<const TimedReachabilityQuery> queries) {\n    using Word\
    \ = std::uint64_t;\n    using Id = std::size_t;\n    if (n < 0) throw std::invalid_argument(\"\
    negative dynamic reachability size\");\n    if (arcs.size() > static_cast<Id>(std::numeric_limits<int>::max())\
    \ ||\n        queries.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n\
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
    \    return output;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/OfflineLifetimes.hpp
  isVerificationFile: false
  path: daily/graph/OfflineDynamicReachability.hpp
  requiredBy:
  - tests/daily_offline_dynamic_reachability.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/OfflineDynamicReachability.hpp
layout: document
title: "\u8FBA\u306E\u6709\u52B9\u671F\u9593\u4ED8\u304D\u6709\u5411\u30B0\u30E9\u30D5\
  \u306E\u5230\u9054\u53EF\u80FD\u6027 (OfflineDynamicReachability)"
---

有向辺の有効期間と、時刻を指定したクエリが与えられる。その時刻に有効な辺だけを使った到達可能性や、到達できる頂点の個数を求める。

## 問題例

期間内だけ通行できる一方通行の辺がある。指定時刻ごとに、二地点間の到達可否、ある地点からの到達先数、または到達可能な順序付き頂点対の総数を答える。

## API

- `offline_dynamic_reachability(n,arcs,queries)`: `DirectedArcLifetime{from,to,begin,end}` は半開区間 `[begin,end)` で有効。
- `TimedReachabilityQuery{time,kind,from,to}` の `kind` は `pair`（可否を 0/1 で返す）、`from_count`（起点から到達できる頂点数）、`total_pairs`（順序付き到達可能頂点対数）。
- 出力はクエリ入力順。長さ 0 のパスにより各頂点から自分へは到達可能。同じ時刻のクエリや、重複した辺の有効期間を許す。自己ループと空期間は到達可能性を増やさない。
- 頂点番号は $0$ 始まり。`from_count` は `to` を、`total_pairs` は両方の端点欄を参照しない。不正な頂点・逆転した有効期間は例外。
- 閉包を保持するので頂点数が小さい場合向け。増加だけのオンライン問題には `IncrementalReachability` を使う。

## 計算量

頂点数を $N$、辺数を $M$、照会数を $Q$、異なる照会時刻数を $T$、$W=\lceil N/64\rceil$ とする。
辺の有効期間を時刻のセグメント木に載せた件数を $A$ とすると、$A=O(M\log(T+1))$。どの照会時刻にも有効でない辺や自己ループは載せない。従って辺の登録があるときは $N\ge2$。

- $Q>0$：時間 $O(NW+Q\log Q+M\log(T+1)+ANW)$、領域 $O(N^2+Q+A)$。
- $Q=0$：頂点数と辺入力を検査し、閉包は作らない。時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。

クエリ時刻を圧縮し、辺の有効期間を区間木に載せる。遷移閉包をビット列で持ち、辺を追加するとき、新たに立ったビットを 64 ビット語ごとのマスクで記録して巻き戻す。
一つの探索枝上では各ビットを高々一度しか立てないため、履歴は高々 $O(N^2)$ 件。照会が $1$ 件なら、照会の整列・前処理の定数分は他の項に含まれる。

```cpp
#include "daily/graph/OfflineDynamicReachability.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        using Kind = ReachabilityQueryKind;
        const std::vector<DirectedArcLifetime> arcs{ {0,1,0,5}, {1,2,3,8} };
        const std::vector<TimedReachabilityQuery> q{ {4,Kind::pair,0,2}, {5,Kind::pair,0,2} };
        const std::vector<std::uint64_t> expected{1,0};
        assert(offline_dynamic_reachability(3,arcs,q) == expected);
}
```
