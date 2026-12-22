---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_assignment_and_schedules.cpp
    title: tests/daily_assignment_and_schedules.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/PrecedenceMaxCostSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PrecedenceMaxCostSchedule.hpp
  bundledCode: "#line 2 \"daily/optimization/PrecedenceMaxCostSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/PrecedenceMaxCostSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PrecedenceScheduleResult\
    \ {\n    std::optional<std::int64_t> maximum_cost; // empty iff there are no jobs\n\
    \    std::vector<std::size_t> order;\n    std::vector<std::uint64_t> completion;\n\
    };\n\n// A precedence edge (a,b) requires a to precede b. penalty(i,t) is nondecreasing\
    \ in t.\ntemplate<class Penalty>\nstd::optional<PrecedenceScheduleResult> precedence_max_cost_schedule(\n\
    \    std::span<const std::uint64_t> duration,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ precedence, Penalty penalty) {\n    const auto n = duration.size();\n    using\
    \ U = std::uint64_t;\n    U now = 0;\n    for (auto v : duration) {\n        if\
    \ (v > std::numeric_limits<U>::max() - now)\n            throw std::overflow_error(\"\
    precedence schedule duration\");\n        now += v;\n    }\n    std::vector<std::vector<std::size_t>>\
    \ predecessors(n);\n    std::vector<std::size_t> outdegree(n);\n    for (auto\
    \ [a,b] : precedence) {\n        if (a >= n || b >= n) throw std::out_of_range(\"\
    precedence schedule vertex\");\n        predecessors[b].push_back(a);\n      \
    \  ++outdegree[a];\n    }\n    std::vector<std::size_t> sinks;\n    for (std::size_t\
    \ i=0;i<n;++i) if (!outdegree[i]) sinks.push_back(i);\n    PrecedenceScheduleResult\
    \ result;\n    result.order.resize(n);\n    result.completion.resize(n);\n   \
    \ for (std::size_t t=n;t--;) {\n        if (sinks.empty()) return std::nullopt;\n\
    \        std::size_t id=0;\n        std::int64_t best=penalty(sinks.front(),now);\n\
    \        for (std::size_t j=1;j<sinks.size();++j) {\n            const std::int64_t\
    \ x=penalty(sinks[j],now);\n            if (x<best || (x==best && sinks[j]<sinks[id]))\
    \ {best=x; id=j;}\n        }\n        const auto i=sinks[id];\n        sinks[id]=sinks.back();\n\
    \        sinks.pop_back();\n        result.order[t]=i;\n        result.completion[i]=now;\n\
    \        if (!result.maximum_cost || *result.maximum_cost<best) result.maximum_cost=best;\n\
    \        now-=duration[i];\n        for (auto p : predecessors[i]) if (!--outdegree[p])\
    \ sinks.push_back(p);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/PrecedenceMaxCostSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/PrecedenceMaxCostSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PrecedenceScheduleResult\
    \ {\n    std::optional<std::int64_t> maximum_cost; // empty iff there are no jobs\n\
    \    std::vector<std::size_t> order;\n    std::vector<std::uint64_t> completion;\n\
    };\n\n// A precedence edge (a,b) requires a to precede b. penalty(i,t) is nondecreasing\
    \ in t.\ntemplate<class Penalty>\nstd::optional<PrecedenceScheduleResult> precedence_max_cost_schedule(\n\
    \    std::span<const std::uint64_t> duration,\n    std::span<const std::pair<std::size_t,std::size_t>>\
    \ precedence, Penalty penalty) {\n    const auto n = duration.size();\n    using\
    \ U = std::uint64_t;\n    U now = 0;\n    for (auto v : duration) {\n        if\
    \ (v > std::numeric_limits<U>::max() - now)\n            throw std::overflow_error(\"\
    precedence schedule duration\");\n        now += v;\n    }\n    std::vector<std::vector<std::size_t>>\
    \ predecessors(n);\n    std::vector<std::size_t> outdegree(n);\n    for (auto\
    \ [a,b] : precedence) {\n        if (a >= n || b >= n) throw std::out_of_range(\"\
    precedence schedule vertex\");\n        predecessors[b].push_back(a);\n      \
    \  ++outdegree[a];\n    }\n    std::vector<std::size_t> sinks;\n    for (std::size_t\
    \ i=0;i<n;++i) if (!outdegree[i]) sinks.push_back(i);\n    PrecedenceScheduleResult\
    \ result;\n    result.order.resize(n);\n    result.completion.resize(n);\n   \
    \ for (std::size_t t=n;t--;) {\n        if (sinks.empty()) return std::nullopt;\n\
    \        std::size_t id=0;\n        std::int64_t best=penalty(sinks.front(),now);\n\
    \        for (std::size_t j=1;j<sinks.size();++j) {\n            const std::int64_t\
    \ x=penalty(sinks[j],now);\n            if (x<best || (x==best && sinks[j]<sinks[id]))\
    \ {best=x; id=j;}\n        }\n        const auto i=sinks[id];\n        sinks[id]=sinks.back();\n\
    \        sinks.pop_back();\n        result.order[t]=i;\n        result.completion[i]=now;\n\
    \        if (!result.maximum_cost || *result.maximum_cost<best) result.maximum_cost=best;\n\
    \        now-=duration[i];\n        for (auto p : predecessors[i]) if (!--outdegree[p])\
    \ sinks.push_back(p);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/PrecedenceMaxCostSchedule.hpp
  requiredBy:
  - tests/daily_assignment_and_schedules.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/PrecedenceMaxCostSchedule.hpp
layout: document
title: "\u5148\u884C\u5236\u7D04\u3064\u304D\u30B9\u30B1\u30B8\u30E5\u30FC\u30EB\u306E\
  \u6700\u5927\u8CBB\u7528\u6700\u5C0F\u5316"
---

処理順の制約と、各仕事の完了時刻による費用が与えられる。1台で全仕事を処理するとき、各仕事の費用の最大値を最小にする。

## API

- `precedence_max_cost_schedule(duration, precedence, penalty)`：辺 `{a,b}` は $a$ を $b$ より先に処理する制約。`penalty(i,t)` は仕事 $i$ を時刻 $t$ に完了した費用。
- 結果の `order` が実施順、`completion[i]` が元の仕事 $i$ の完了時刻。`maximum_cost` は最大費用で、仕事がなければ結果は存在し、空の配列と `maximum_cost == std::nullopt` を返す。制約に閉路があれば外側の結果が `std::nullopt`。範囲外の仕事番号は `std::out_of_range`。

## 使用例

仕事0は仕事2より先にする。仕事1の完了が遅いと費用が増えるので、仕事1・0・2の順で最大費用を6にできる。

~~~cpp
#include "daily/optimization/PrecedenceMaxCostSchedule.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>

int main() {
    using namespace eez::daily;
    const std::uint64_t duration[]{2,1,3};
    const std::pair<std::size_t,std::size_t> before[]{ {0,2}};
    const auto r = precedence_max_cost_schedule(duration, before, [](auto i, auto time) {
        return (i == 1 ? 5 : 1) * static_cast<std::int64_t>(time);
    });
    assert(r && r->maximum_cost == 6 && r->order[0] == 1 && r->completion[2] == 6);
}
~~~

## 制約（適用条件）

- 処理は時刻 $0$ から中断・休止なし。処理時間 $0$ も可。全処理時間が符号なし64ビットを超えると `std::overflow_error`。費用は符号付き64ビットで、仕事ごとに完了時刻に対して単調非減少。
- 仕事数を $N$、制約数を $M$ とすると、コールバックの呼び出しは最大 $N(N+1)/2$ 回。コールバックを除く時間は $O(M+N^2)$、追加領域は $O(N+M)$。
- 後続が残っていない仕事から、その時刻での費用が最小のものを選び、末尾から確定する。
