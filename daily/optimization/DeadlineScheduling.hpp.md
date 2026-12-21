---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_greedy_optimization.cpp
    title: tests/daily_greedy_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/DeadlineScheduling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DeadlineScheduling.hpp
  bundledCode: "#line 2 \"daily/optimization/DeadlineScheduling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/DeadlineScheduling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <queue>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DeadlineJob { long long duration, deadline; };\n\
    struct DeadlineSchedule { long long finish; std::vector<std::size_t> indices;\
    \ };\n\n// One machine, time starts at 0, no release dates. Keep the maximum number\
    \ of jobs on time.\ninline DeadlineSchedule deadline_scheduling(const std::vector<DeadlineJob>&\
    \ jobs) {\n    std::vector<std::size_t> order(jobs.size());\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    for (auto [p,d] : jobs)\n        if (p <\
    \ 0 || d < 0) throw std::invalid_argument(\"negative duration or deadline\");\n\
    \    std::sort(order.begin(), order.end(), [&](auto i, auto j) {\n        return\
    \ std::tie(jobs[i].deadline, i) < std::tie(jobs[j].deadline, j);\n    });\n  \
    \  std::priority_queue<std::pair<long long, std::size_t>> queue;\n    std::vector<bool>\
    \ keep(jobs.size());\n    long long finish = 0;\n    for (auto i : order) {\n\
    \        const auto [p,d] = jobs[i];\n        if (p > d - finish) {\n        \
    \    if (queue.empty() || queue.top().first <= p) continue;\n            auto\
    \ [drop,j] = queue.top();\n            queue.pop();\n            keep[j] = false;\n\
    \            finish -= drop;\n        }\n        finish += p;\n        keep[i]\
    \ = true;\n        queue.emplace(p,i);\n    }\n    DeadlineSchedule result{finish,\
    \ {}};\n    result.indices.reserve(queue.size());\n    for (auto i : order) if\
    \ (keep[i]) result.indices.push_back(i);\n    return result;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DeadlineScheduling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/DeadlineScheduling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <queue>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DeadlineJob { long long duration, deadline; };\n\
    struct DeadlineSchedule { long long finish; std::vector<std::size_t> indices;\
    \ };\n\n// One machine, time starts at 0, no release dates. Keep the maximum number\
    \ of jobs on time.\ninline DeadlineSchedule deadline_scheduling(const std::vector<DeadlineJob>&\
    \ jobs) {\n    std::vector<std::size_t> order(jobs.size());\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    for (auto [p,d] : jobs)\n        if (p <\
    \ 0 || d < 0) throw std::invalid_argument(\"negative duration or deadline\");\n\
    \    std::sort(order.begin(), order.end(), [&](auto i, auto j) {\n        return\
    \ std::tie(jobs[i].deadline, i) < std::tie(jobs[j].deadline, j);\n    });\n  \
    \  std::priority_queue<std::pair<long long, std::size_t>> queue;\n    std::vector<bool>\
    \ keep(jobs.size());\n    long long finish = 0;\n    for (auto i : order) {\n\
    \        const auto [p,d] = jobs[i];\n        if (p > d - finish) {\n        \
    \    if (queue.empty() || queue.top().first <= p) continue;\n            auto\
    \ [drop,j] = queue.top();\n            queue.pop();\n            keep[j] = false;\n\
    \            finish -= drop;\n        }\n        finish += p;\n        keep[i]\
    \ = true;\n        queue.emplace(p,i);\n    }\n    DeadlineSchedule result{finish,\
    \ {}};\n    result.indices.reserve(queue.size());\n    for (auto i : order) if\
    \ (keep[i]) result.indices.push_back(i);\n    return result;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/DeadlineScheduling.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/DeadlineScheduling.hpp
layout: document
title: "\u7DE0\u5207\u5185\u306B\u5B9F\u65BD\u3067\u304D\u308B\u4ED5\u4E8B\u306E\u6700\
  \u5927\u500B\u6570"
---

処理時間と締切を持つ仕事列に対して、1台で中断せず締切までに終えられる仕事の最大個数と、その実施順を求める。

全仕事は時刻0から開始可能。選んだ仕事を時刻0から空き時間なしで処理する。選ばなかった仕事の実施順は求めない。

## API

- `eez::daily::deadline_scheduling(jobs)`：`DeadlineJob{duration,deadline}` の `std::vector` を渡す。
- 結果の `indices` は元の0始まり添字を実施順に並べた列。最大個数は `indices.size()`、`finish` は最後に選んだ仕事の終了時刻。選択が空なら `finish=0`。
- 処理時間・締切は非負の `long long`。負なら `invalid_argument`。処理時間0と締切ちょうどの完了も扱う。

## 計算量

仕事数 $N\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。
仕事を締切順に見て、締切に間に合わなくなると処理時間の長い仕事を除く。

~~~cpp
#include "daily/optimization/DeadlineScheduling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const auto chosen = deadline_scheduling({ {4, 4}, {2, 5}, {2, 5}});
    assert((chosen.indices == std::vector<std::size_t>{1, 2}));
    assert(chosen.finish == 4);
}
~~~
