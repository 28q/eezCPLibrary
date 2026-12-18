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
    links: []
  bundledCode: "#line 2 \"daily/optimization/DeadlineScheduling.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <numeric>\n#include <queue>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DeadlineJob { long long duration, deadline; };\nstruct DeadlineSchedule\
    \ { long long finish; std::vector<std::size_t> indices; };\n\n// One machine,\
    \ time starts at 0, no release dates. Keep the maximum number of jobs on time.\n\
    inline DeadlineSchedule deadline_scheduling(const std::vector<DeadlineJob>& jobs)\
    \ {\n    std::vector<std::size_t> order(jobs.size());\n    std::iota(order.begin(),\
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
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <numeric>\n\
    #include <queue>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DeadlineJob { long long duration,\
    \ deadline; };\nstruct DeadlineSchedule { long long finish; std::vector<std::size_t>\
    \ indices; };\n\n// One machine, time starts at 0, no release dates. Keep the\
    \ maximum number of jobs on time.\ninline DeadlineSchedule deadline_scheduling(const\
    \ std::vector<DeadlineJob>& jobs) {\n    std::vector<std::size_t> order(jobs.size());\n\
    \    std::iota(order.begin(), order.end(), std::size_t{0});\n    for (auto [p,d]\
    \ : jobs)\n        if (p < 0 || d < 0) throw std::invalid_argument(\"negative\
    \ duration or deadline\");\n    std::sort(order.begin(), order.end(), [&](auto\
    \ i, auto j) {\n        return std::tie(jobs[i].deadline, i) < std::tie(jobs[j].deadline,\
    \ j);\n    });\n    std::priority_queue<std::pair<long long, std::size_t>> queue;\n\
    \    std::vector<bool> keep(jobs.size());\n    long long finish = 0;\n    for\
    \ (auto i : order) {\n        const auto [p,d] = jobs[i];\n        if (p > d -\
    \ finish) {\n            if (queue.empty() || queue.top().first <= p) continue;\n\
    \            auto [drop,j] = queue.top();\n            queue.pop();\n        \
    \    keep[j] = false;\n            finish -= drop;\n        }\n        finish\
    \ += p;\n        keep[i] = true;\n        queue.emplace(p,i);\n    }\n    DeadlineSchedule\
    \ result{finish, {}};\n    result.indices.reserve(queue.size());\n    for (auto\
    \ i : order) if (keep[i]) result.indices.push_back(i);\n    return result;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/DeadlineScheduling.hpp
  requiredBy:
  - tests/daily_greedy_optimization.cpp
  timestamp: '2026-12-19 00:43:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/DeadlineScheduling.hpp
layout: document
title: "\u7DE0\u5207\u5185\u306B\u5B9F\u65BD\u3067\u304D\u308B\u4ED5\u4E8B\u306E\u6700\
  \u5927\u500B\u6570"
---

処理時間と締切を持つ仕事列に対して、同時に一つだけ処理できるとき、締切に間に合う仕事の最大個数と実施順を求める。

## API

- `deadline_scheduling(jobs)`：各仕事を `{duration,deadline}` で指定する。時刻 $0$ にすべて開始可能で、仕事の中断は不要。
- 結果の `indices` は選んだ元の仕事番号を実施順に並べた列。時刻 $0$ から続けて実施すれば、各仕事は締切までに終わる。`finish` は全仕事の終了時刻。

## 制約（適用条件）

- 処理時間と締切は非負の符号付き64ビット整数。処理時間 $0$ と締切ちょうどの完了も扱う。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
