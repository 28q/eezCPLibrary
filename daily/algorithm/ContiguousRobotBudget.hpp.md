---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContiguousRobotBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContiguousRobotBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/ContiguousRobotBudget.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContiguousRobotBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContiguousRobotBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<int, int> contiguous_robot_budget(const\
    \ std::vector<int> &a,\n                                                   const\
    \ std::vector<int> &running,\n                                               \
    \    std::int64_t budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != running.size() || budget < 0) {\n    throw std::invalid_argument(\"invalid\
    \ budget or length\");\n  }\n  std::deque<int> q;\n  std::pair<int, int> best{0,\
    \ 0};\n  std::int64_t sum = 0;\n  int l = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if (a[i] < 0 || running[i] < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n    while (!q.empty() && a[q.back()] <= a[i]) {\n  \
    \    q.pop_back();\n    }\n    q.push_back(i);\n    sum += running[i];\n    while\
    \ (l <= i && (a[q.front()] > budget || sum > (budget - a[q.front()]) / (i - l\
    \ + 1))) {\n      if (q.front() == l) {\n        q.pop_front();\n      }\n   \
    \   sum -= running[l++];\n    }\n    if (i + 1 - l > best.second - best.first)\
    \ {\n      best = {l, i + 1};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContiguousRobotBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContiguousRobotBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<int, int> contiguous_robot_budget(const\
    \ std::vector<int> &a,\n                                                   const\
    \ std::vector<int> &running,\n                                               \
    \    std::int64_t budget) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != running.size() || budget < 0) {\n    throw std::invalid_argument(\"invalid\
    \ budget or length\");\n  }\n  std::deque<int> q;\n  std::pair<int, int> best{0,\
    \ 0};\n  std::int64_t sum = 0;\n  int l = 0;\n  for (int i = 0; i < (int)a.size();\
    \ ++i) {\n    if (a[i] < 0 || running[i] < 0) {\n      throw std::invalid_argument(\"\
    negative cost\");\n    }\n    while (!q.empty() && a[q.back()] <= a[i]) {\n  \
    \    q.pop_back();\n    }\n    q.push_back(i);\n    sum += running[i];\n    while\
    \ (l <= i && (a[q.front()] > budget || sum > (budget - a[q.front()]) / (i - l\
    \ + 1))) {\n      if (q.front() == l) {\n        q.pop_front();\n      }\n   \
    \   sum -= running[l++];\n    }\n    if (i + 1 - l > best.second - best.first)\
    \ {\n      best = {l, i + 1};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContiguousRobotBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContiguousRobotBudget.hpp
layout: document
title: "\u6700\u5927\u8D77\u52D5\u8CBB\u3068\u7D2F\u7A4D\u904B\u8EE2\u8CBB\u3067\u7A3C\
  \u50CD\u53EF\u80FD\u306A\u6700\u9577\u533A\u9593"
---

起動費 $C_i$ と単位運転費 $R_i$ を持つロボット列がある。連続区間を稼働させる費用が $\max C_i+L\sum R_i$ のとき、予算内で最長の区間を求める。

## API

`eez::daily::contiguous_robot_budget(charge,running,budget)`

最長区間の半開端点。並ぶときは最左。 両列は同長かつ非負、予算も非負。稼働不能なら `[0,0)`。積を直接評価せず除算で比較する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ContiguousRobotBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=contiguous_robot_budget({3,6,1,3,4},{2,1,3,4,5},25); assert(p.first==0 && p.second==3);
}
~~~

## 成立する理由

費用は非負なので右端を延ばすと下がらず、左端を縮めれば上がらない。区間最大費は減少キュー、累積運転費は加減で維持し、各右端について最長の実行可能区間を調べる。

**関連問題：** [LC2398](https://leetcode.com/problems/maximum-number-of-robots-within-budget/)
