---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/ReleasedWeightedCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ReleasedWeightedCompletion.hpp
  bundledCode: "#line 2 \"daily/optimization/ReleasedWeightedCompletion.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/optimization/ReleasedWeightedCompletion.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ReleasedCompletionJob\
    \ { std::uint64_t release,duration,weight; };\nstruct ReleasedCompletionResult\
    \ {\n    std::uint64_t cost;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ completion;\n};\n\ninline ReleasedCompletionResult released_weighted_completion(\n\
    \    std::span<const ReleasedCompletionJob> jobs) {\n    using U=std::uint64_t;\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const auto n=jobs.size();\n\
    \    if (n>14) throw std::length_error(\"released weighted completion job count\"\
    );\n    U duration=0,release=0;\n    for(auto j:jobs){\n        release=std::max(release,j.release);\n\
    \        if(j.duration>max-duration)throw std::overflow_error(\"released weighted\
    \ completion horizon\");\n        duration+=j.duration;\n    }\n    if(duration>max-release)throw\
    \ std::overflow_error(\"released weighted completion horizon\");\n    struct State{U\
    \ finish,cost;std::size_t prev,last;};\n    std::vector<State> pool{{0,0,0,0}};\n\
    \    const auto size=std::size_t{1}<<n;\n    std::vector<std::vector<std::size_t>>\
    \ frontier(size);\n    frontier[0].push_back(0);\n    std::vector<State> candidates;\n\
    \    for(std::size_t s=1;s<size;++s){\n        candidates.clear();\n        for(auto\
    \ bits=s;bits;bits&=bits-1){\n            const std::size_t i=std::countr_zero(bits);\n\
    \            const auto j=jobs[i];\n            for(auto parent:frontier[s^(std::size_t{1}<<i)]){\n\
    \                auto p=pool[parent];\n                const auto finish=std::max(p.finish,j.release)+j.duration;\n\
    \                if(finish && j.weight>(max-p.cost)/finish)continue;\n       \
    \         candidates.push_back({finish,p.cost+finish*j.weight,parent,i});\n  \
    \          }\n        }\n        std::sort(candidates.begin(),candidates.end(),[](const\
    \ auto& a,const auto& b){\n            return std::tie(a.finish,a.cost)<std::tie(b.finish,b.cost);\n\
    \        });\n        std::optional<U> best;\n        for(auto c:candidates)if(!best||c.cost<*best){\n\
    \            best=c.cost;\n            frontier[s].push_back(pool.size());pool.push_back(c);\n\
    \        }\n    }\n    if(frontier.back().empty())throw std::overflow_error(\"\
    released weighted completion objective\");\n    auto i=frontier.back().back();\n\
    \    ReleasedCompletionResult result{pool[i].cost,{},std::vector<U>(n)};\n   \
    \ for(;i;i=pool[i].prev){\n        const auto p=pool[i];\n        result.order.push_back(p.last);result.completion[p.last]=p.finish;\n\
    \    }\n    std::reverse(result.order.begin(),result.order.end());\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ReleasedWeightedCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/ReleasedWeightedCompletion.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ReleasedCompletionJob\
    \ { std::uint64_t release,duration,weight; };\nstruct ReleasedCompletionResult\
    \ {\n    std::uint64_t cost;\n    std::vector<std::size_t> order;\n    std::vector<std::uint64_t>\
    \ completion;\n};\n\ninline ReleasedCompletionResult released_weighted_completion(\n\
    \    std::span<const ReleasedCompletionJob> jobs) {\n    using U=std::uint64_t;\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const auto n=jobs.size();\n\
    \    if (n>14) throw std::length_error(\"released weighted completion job count\"\
    );\n    U duration=0,release=0;\n    for(auto j:jobs){\n        release=std::max(release,j.release);\n\
    \        if(j.duration>max-duration)throw std::overflow_error(\"released weighted\
    \ completion horizon\");\n        duration+=j.duration;\n    }\n    if(duration>max-release)throw\
    \ std::overflow_error(\"released weighted completion horizon\");\n    struct State{U\
    \ finish,cost;std::size_t prev,last;};\n    std::vector<State> pool{{0,0,0,0}};\n\
    \    const auto size=std::size_t{1}<<n;\n    std::vector<std::vector<std::size_t>>\
    \ frontier(size);\n    frontier[0].push_back(0);\n    std::vector<State> candidates;\n\
    \    for(std::size_t s=1;s<size;++s){\n        candidates.clear();\n        for(auto\
    \ bits=s;bits;bits&=bits-1){\n            const std::size_t i=std::countr_zero(bits);\n\
    \            const auto j=jobs[i];\n            for(auto parent:frontier[s^(std::size_t{1}<<i)]){\n\
    \                auto p=pool[parent];\n                const auto finish=std::max(p.finish,j.release)+j.duration;\n\
    \                if(finish && j.weight>(max-p.cost)/finish)continue;\n       \
    \         candidates.push_back({finish,p.cost+finish*j.weight,parent,i});\n  \
    \          }\n        }\n        std::sort(candidates.begin(),candidates.end(),[](const\
    \ auto& a,const auto& b){\n            return std::tie(a.finish,a.cost)<std::tie(b.finish,b.cost);\n\
    \        });\n        std::optional<U> best;\n        for(auto c:candidates)if(!best||c.cost<*best){\n\
    \            best=c.cost;\n            frontier[s].push_back(pool.size());pool.push_back(c);\n\
    \        }\n    }\n    if(frontier.back().empty())throw std::overflow_error(\"\
    released weighted completion objective\");\n    auto i=frontier.back().back();\n\
    \    ReleasedCompletionResult result{pool[i].cost,{},std::vector<U>(n)};\n   \
    \ for(;i;i=pool[i].prev){\n        const auto p=pool[i];\n        result.order.push_back(p.last);result.completion[p.last]=p.finish;\n\
    \    }\n    std::reverse(result.order.begin(),result.order.end());\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/ReleasedWeightedCompletion.hpp
  requiredBy:
  - tests/daily_cluster_and_ranked_assignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/ReleasedWeightedCompletion.hpp
layout: document
title: "\u958B\u59CB\u53EF\u80FD\u6642\u523B\u4ED8\u304D\u306E\u91CD\u307F\u4ED8\u304D\
  \u5B8C\u4E86\u6642\u523B\u6700\u5C0F\u5316"
---

開始可能時刻・処理時間・重みを持つ仕事を1台で中断せずに実行する。重み付き完了時刻の総和を最小にする順序を求める。

## API

- `released_weighted_completion(jobs)`：各仕事は `ReleasedCompletionJob{release,duration,weight}` で指定する。
- `cost` は最小値、`order` は実施順の元の0始まりの仕事番号、`completion[i]` は元の仕事 $i$ の完了時刻。決まった順序の仕事は開始可能になり次第行うが、最適解では後から解禁される仕事を待つ場合もある。

## 使用例

時刻0に開始できる仕事があっても待つのが最適な例。仕事1を時刻1から処理して、総費用を27にする。

~~~cpp
#include "daily/optimization/ReleasedWeightedCompletion.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const ReleasedCompletionJob jobs[]{ {0,5,1}, {1,1,10}};
    const auto r = released_weighted_completion(jobs);
    assert(r.cost == 27 && r.order[0] == 1);
    assert(r.completion[1] == 2 && r.completion[0] == 7);
}
~~~

## 制約（適用条件）

- $N>14$ は `std::length_error`。全時刻と重みは `uint64_t`。
  最大解禁時刻と処理時間総和の和が範囲外なら、実際の最適順で各時刻が収まる場合でも `std::overflow_error`。
  この時刻検査を通れば、目的値が範囲外になる候補順は除外する。最適目的値も範囲外なら `std::overflow_error`。
- 処理済み集合ごとに完了時刻と費用の非劣状態を保持する。試した遷移数 $T$ で時間 $O(2^N+T\log T)$（$T\le1$ なら $O(2^N)$）、空間 $O(2^N+T)$。最悪では順列数規模になる。

検索例：リリース時刻付き単一機械の重み付き完了時刻、順列DP、released single machine weighted completion time.
