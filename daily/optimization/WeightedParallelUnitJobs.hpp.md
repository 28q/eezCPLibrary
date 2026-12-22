---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/WeightedMatroidGreedy.hpp
    title: "\u72EC\u7ACB\u6027\u30AA\u30E9\u30AF\u30EB\u306B\u3088\u308B\u6700\u5927\
      \u91CD\u307F\u30DE\u30C8\u30ED\u30A4\u30C9\u8CAA\u6B32\u6CD5"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ranked_schedules_and_matroids.cpp
    title: tests/daily_ranked_schedules_and_matroids.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedParallelUnitJobs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedParallelUnitJobs.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedParallelUnitJobs.hpp.html\n\
    #line 2 \"daily/optimization/WeightedMatroidGreedy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedMatroidGreedy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatroidGreedyMode { positive_only, basis };\nstruct MatroidGreedyStep\
    \ {\n    std::size_t element;\n    std::size_t prefix_rank;\n    bool accepted;\n\
    };\nstruct MatroidGreedyResult {\n    std::vector<std::size_t> selected;\n   \
    \ std::vector<MatroidGreedyStep> trace;\n    bool attained_requested_rank;\n};\n\
    \n// try_add(i) must add i to its internal independent set iff the addition is\n\
    // feasible; on rejection its independent set must remain unchanged.\ntemplate<class\
    \ Oracle>\nMatroidGreedyResult weighted_matroid_greedy(\n    std::span<const std::int64_t>\
    \ weights,Oracle&& try_add,\n    MatroidGreedyMode mode=MatroidGreedyMode::positive_only,\n\
    \    std::optional<std::size_t> target_rank=std::nullopt,bool trace=false) {\n\
    \    std::vector<std::size_t> order(weights.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){\n        return weights[i]==weights[j]?i<j:weights[i]>weights[j];\n\
    \    });\n    MatroidGreedyResult result{{},{},false};\n    for (auto i:order)\
    \ {\n        if (target_rank && result.selected.size()==*target_rank) break;\n\
    \        if (!target_rank && mode==MatroidGreedyMode::positive_only && weights[i]<=0)\
    \ break;\n        const bool accepted=try_add(i);\n        if (accepted) result.selected.push_back(i);\n\
    \        if (trace) result.trace.push_back({i,result.selected.size(),accepted});\n\
    \    }\n    result.attained_requested_rank=!target_rank || result.selected.size()==*target_rank;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 7 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\
    \n#include <limits>\n#line 9 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\
    \n#include <stdexcept>\n#line 11 \"daily/optimization/WeightedParallelUnitJobs.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct WeightedParallelUnitJob { std::int64_t release,deadline,weight;\
    \ };\nstruct WeightedScheduledUnitJob { std::size_t id,machine;std::int64_t start;\
    \ };\nstruct WeightedParallelUnitSchedule {\n    std::uint64_t weight;\n    std::vector<WeightedScheduledUnitJob>\
    \ jobs;\n};\n\ninline WeightedParallelUnitSchedule weighted_parallel_unit_jobs(\n\
    \    std::span<const WeightedParallelUnitJob> jobs,std::size_t machines) {\n \
    \   using I=std::int64_t;\n    using U=std::uint64_t;\n    const auto n=jobs.size(),none=std::numeric_limits<std::size_t>::max();\n\
    \    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"too many weighted unit jobs\");\n    std::vector<I> time,weights;\n\
    \    for (auto j:jobs) {\n        if (j.release>j.deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        weights.push_back(j.weight);\n        if (j.release<j.deadline)\
    \ {time.push_back(j.release);time.push_back(j.deadline);}\n    }\n    if (!machines\
    \ || time.empty()) return {0,{}};\n    std::sort(time.begin(),time.end());\n \
    \   time.erase(std::unique(time.begin(),time.end()),time.end());\n    const auto\
    \ m=time.size()-1;\n    std::vector<std::pair<std::size_t,std::size_t>> range(n);\n\
    \    for (std::size_t i=0;i<n;++i) if (jobs[i].release<jobs[i].deadline)\n   \
    \     range[i]={std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].release)-time.begin()),\n\
    \                  std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].deadline)-time.begin())};\n\
    \    std::vector<std::size_t> capacity(m),where(n,none),index(n);\n    std::vector<std::vector<std::size_t>>\
    \ owned(m);\n    for (std::size_t i=0;i<m;++i) {\n        const auto length=U(time[i+1])-U(time[i]);\n\
    \        capacity[i]=length>n/machines?n:std::size_t(length)*machines;\n    }\n\
    \    const auto try_add=[&](std::size_t root) {\n        auto [l,r]=range[root];\n\
    \        if (l==r) return false;\n        std::vector<std::size_t> via(m,none),q{root};\n\
    \        std::size_t free=none;\n        for (std::size_t t=0;t<q.size() && free==none;++t)\
    \ {\n            const auto i=q[t];\n            auto [a,b]=range[i];\n      \
    \      for(auto s=a;s<b;++s) if(via[s]==none) {\n                via[s]=i;\n \
    \               if (owned[s].size()<capacity[s]) {free=s;break;}\n           \
    \     for (auto j:owned[s]) q.push_back(j);\n            }\n        }\n      \
    \  if (free==none) return false;\n        while (free!=none) {\n            const\
    \ auto i=via[free],old=where[i];\n            if (old!=none) {\n             \
    \   auto& bag=owned[old];\n                const auto j=bag.back();\n        \
    \        bag[index[i]]=j;index[j]=index[i];bag.pop_back();\n            }\n  \
    \          auto& target=owned[free];\n            where[i]=free;index[i]=target.size();\n\
    \            target.push_back(i);\n            free=old;\n        }\n        return\
    \ true;\n    };\n    const auto chosen=weighted_matroid_greedy(weights,try_add);\n\
    \    WeightedParallelUnitSchedule out{0,{}};\n    for (auto i:chosen.selected)\
    \ {\n        const U w=U(weights[i]);\n        if (w>std::numeric_limits<U>::max()-out.weight)\n\
    \            throw std::overflow_error(\"weighted unit schedule objective\");\n\
    \        out.weight+=w;\n    }\n    for (std::size_t i=0;i<m;++i)\n        for\
    \ (std::size_t j=0;j<owned[i].size();++j)\n            out.jobs.push_back({owned[i][j],j%machines,time[i]+I(j/machines)});\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedParallelUnitJobs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedParallelUnitJobs.hpp.html\n\
    #include \"WeightedMatroidGreedy.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedParallelUnitJob\
    \ { std::int64_t release,deadline,weight; };\nstruct WeightedScheduledUnitJob\
    \ { std::size_t id,machine;std::int64_t start; };\nstruct WeightedParallelUnitSchedule\
    \ {\n    std::uint64_t weight;\n    std::vector<WeightedScheduledUnitJob> jobs;\n\
    };\n\ninline WeightedParallelUnitSchedule weighted_parallel_unit_jobs(\n    std::span<const\
    \ WeightedParallelUnitJob> jobs,std::size_t machines) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    const auto n=jobs.size(),none=std::numeric_limits<std::size_t>::max();\n\
    \    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"too many weighted unit jobs\");\n    std::vector<I> time,weights;\n\
    \    for (auto j:jobs) {\n        if (j.release>j.deadline) throw std::invalid_argument(\"\
    reversed job interval\");\n        weights.push_back(j.weight);\n        if (j.release<j.deadline)\
    \ {time.push_back(j.release);time.push_back(j.deadline);}\n    }\n    if (!machines\
    \ || time.empty()) return {0,{}};\n    std::sort(time.begin(),time.end());\n \
    \   time.erase(std::unique(time.begin(),time.end()),time.end());\n    const auto\
    \ m=time.size()-1;\n    std::vector<std::pair<std::size_t,std::size_t>> range(n);\n\
    \    for (std::size_t i=0;i<n;++i) if (jobs[i].release<jobs[i].deadline)\n   \
    \     range[i]={std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].release)-time.begin()),\n\
    \                  std::size_t(std::lower_bound(time.begin(),time.end(),jobs[i].deadline)-time.begin())};\n\
    \    std::vector<std::size_t> capacity(m),where(n,none),index(n);\n    std::vector<std::vector<std::size_t>>\
    \ owned(m);\n    for (std::size_t i=0;i<m;++i) {\n        const auto length=U(time[i+1])-U(time[i]);\n\
    \        capacity[i]=length>n/machines?n:std::size_t(length)*machines;\n    }\n\
    \    const auto try_add=[&](std::size_t root) {\n        auto [l,r]=range[root];\n\
    \        if (l==r) return false;\n        std::vector<std::size_t> via(m,none),q{root};\n\
    \        std::size_t free=none;\n        for (std::size_t t=0;t<q.size() && free==none;++t)\
    \ {\n            const auto i=q[t];\n            auto [a,b]=range[i];\n      \
    \      for(auto s=a;s<b;++s) if(via[s]==none) {\n                via[s]=i;\n \
    \               if (owned[s].size()<capacity[s]) {free=s;break;}\n           \
    \     for (auto j:owned[s]) q.push_back(j);\n            }\n        }\n      \
    \  if (free==none) return false;\n        while (free!=none) {\n            const\
    \ auto i=via[free],old=where[i];\n            if (old!=none) {\n             \
    \   auto& bag=owned[old];\n                const auto j=bag.back();\n        \
    \        bag[index[i]]=j;index[j]=index[i];bag.pop_back();\n            }\n  \
    \          auto& target=owned[free];\n            where[i]=free;index[i]=target.size();\n\
    \            target.push_back(i);\n            free=old;\n        }\n        return\
    \ true;\n    };\n    const auto chosen=weighted_matroid_greedy(weights,try_add);\n\
    \    WeightedParallelUnitSchedule out{0,{}};\n    for (auto i:chosen.selected)\
    \ {\n        const U w=U(weights[i]);\n        if (w>std::numeric_limits<U>::max()-out.weight)\n\
    \            throw std::overflow_error(\"weighted unit schedule objective\");\n\
    \        out.weight+=w;\n    }\n    for (std::size_t i=0;i<m;++i)\n        for\
    \ (std::size_t j=0;j<owned[i].size();++j)\n            out.jobs.push_back({owned[i][j],j%machines,time[i]+I(j/machines)});\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/optimization/WeightedMatroidGreedy.hpp
  isVerificationFile: false
  path: daily/optimization/WeightedParallelUnitJobs.hpp
  requiredBy:
  - tests/daily_ranked_schedules_and_matroids.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedParallelUnitJobs.hpp
layout: document
title: "\u4E26\u5217\u6A5F\u68B0\u3067\u7DE0\u5207\u5185\u306B\u7D42\u3048\u308B\u5358\
  \u4F4D\u9577\u30B8\u30E7\u30D6\u306E\u6700\u5927\u7DCF\u91CD\u307F"
---

開始可能時刻・締切・重みを持つ単位長の仕事列に対し、同じ機械を複数台使い、締切内に実施する仕事の総重みを最大化する。

## API

- `weighted_parallel_unit_jobs(jobs,machines)`：各仕事は `WeightedParallelUnitJob{release,deadline,weight}`。時刻 $t$ に開始すれば区間 $[t,t+1)$ を使用し、$release\leq t<deadline$ のとき実施可能。
- 結果の `weight` が最大値、`jobs` が元の仕事番号・機械番号・開始時刻の組 `{id,machine,start}`。仕事番号と機械番号は 0-indexed。配列は開始時刻の非減少順で、同時刻の並びは元の入力順とは限らない。重み $0$ 以下は選ばない。
- 空の実施可能区間は選ばない。機械が0台なら空の割当を返す。ただし逆転区間はその場合も `std::invalid_argument`。

## 使用例

1台なので、時刻0の候補からは重い仕事1を選ぶ。時刻1に仕事2を置くと総重み15。

~~~cpp
#include "daily/optimization/WeightedParallelUnitJobs.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const WeightedParallelUnitJob jobs[]{ {0,1,2}, {0,1,8}, {1,2,7}, {1,2,0}};
    const auto r = weighted_parallel_unit_jobs(jobs, 1);
    assert(r.weight == 15 && r.jobs.size() == 2);
    assert(r.jobs[0].id == 1 && r.jobs[1].id == 2);
}
~~~

## 制約（適用条件）

- 時刻・重みは符号付き64ビットで、負も可。仕事数は $2^{31}-1$ 以下。最適な総重みが符号なし64ビットを超える場合は `std::overflow_error`。
- 時刻を端点で区切り、区間ごとの容量への増加路を使う。最悪時間は $O(N^3)$、空間は $O(N)$。巨大な時刻範囲を展開しない。

検索例：締切内に終える仕事の価値を最大化、重み付き単位長並列スケジュール、weighted parallel unit job scheduling.
