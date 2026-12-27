---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPriorityPrintOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPriorityPrintOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/RotatingPriorityPrintOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPriorityPrintOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <span>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RotatingPrintOrder {\n    std::vector<std::size_t> jobs, rank;\n};\ninline\
    \ RotatingPrintOrder rotating_priority_print_order(std::span<const std::int32_t>\
    \ priorities) {\n    std::map<std::int32_t, std::vector<std::size_t>, std::greater<>>\
    \ groups;\n    for (std::size_t i = 0; i < priorities.size(); ++i)\n        groups[priorities[i]].push_back(i);\n\
    \    RotatingPrintOrder z{{}, std::vector<std::size_t>(priorities.size())};\n\
    \    std::size_t next = 0;\n    for (const auto &kv : groups) {\n        const\
    \ auto &p = kv.second;\n        auto start = std::lower_bound(p.begin(), p.end(),\
    \ next);\n        z.jobs.insert(z.jobs.end(), start, p.end());\n        z.jobs.insert(z.jobs.end(),\
    \ p.begin(), start);\n        next = z.jobs.back() + 1;\n    }\n    for (std::size_t\
    \ j = 0; j < z.jobs.size(); ++j)\n        z.rank[z.jobs[j]] = j + 1;\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPriorityPrintOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPriorityPrintOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <span>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RotatingPrintOrder {\n    std::vector<std::size_t> jobs, rank;\n};\ninline\
    \ RotatingPrintOrder rotating_priority_print_order(std::span<const std::int32_t>\
    \ priorities) {\n    std::map<std::int32_t, std::vector<std::size_t>, std::greater<>>\
    \ groups;\n    for (std::size_t i = 0; i < priorities.size(); ++i)\n        groups[priorities[i]].push_back(i);\n\
    \    RotatingPrintOrder z{{}, std::vector<std::size_t>(priorities.size())};\n\
    \    std::size_t next = 0;\n    for (const auto &kv : groups) {\n        const\
    \ auto &p = kv.second;\n        auto start = std::lower_bound(p.begin(), p.end(),\
    \ next);\n        z.jobs.insert(z.jobs.end(), start, p.end());\n        z.jobs.insert(z.jobs.end(),\
    \ p.begin(), start);\n        next = z.jobs.back() + 1;\n    }\n    for (std::size_t\
    \ j = 0; j < z.jobs.size(); ++j)\n        z.rank[z.jobs[j]] = j + 1;\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingPriorityPrintOrder.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingPriorityPrintOrder.hpp
layout: document
title: "\u9AD8\u512A\u5148\u5EA6\u304C\u6B8B\u308B\u9593\u306F\u5148\u982D\u3092\u672B\
  \u5C3E\u306B\u56DE\u3059\u5370\u5237\u30AD\u30E5\u30FC\u306E\u5B8C\u4E86\u9806\u3092\
  \u6C42\u3081\u308B"
---

優先度つきジョブが順に並ぶ。先頭が今の最高優先度なら印刷し、それ以外は列末尾へ回す。 全ジョブの実行順と各ジョブの完了順位を返す。

## API

`rotating_priority_print_order(priorities)`。ジョブ番号は0始まり、完了順位は1始まり。

~~~cpp
#include "daily/algorithm/RotatingPriorityPrintOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{1,1,9,1,1,1}; auto a=rotating_priority_print_order(p); assert(a.rank[0]==5);
}
~~~

## 正当性と計算量

優先度の高い組から順に全て印刷される。一組を取り出すときは、前の組で最後に印刷した位置の次から元の添字の円周順に進む。組ごとの整列済み添字に二分探索すると、一件ずつの待ち行列回転を省略できる。

時間 $O(N\log N)$、空間 $O(N)$。
