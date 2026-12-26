---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedStepSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedStepSubsequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedStepSubsequence.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedStepSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedStepSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> bounded_step_subsequence(const std::vector<int> &a,\
    \ int lo, int hi) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (lo\
    \ > hi) {\n    throw std::invalid_argument(\"reversed difference band\");\n  }\n\
    \  auto xs = a;\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  std::size_t cap = 1;\n  while (cap < xs.size()) {\n\
    \    cap *= 2;\n  }\n  using E = std::pair<int, int>;\n  std::vector<E> tr(2 *\
    \ cap, {0, -1});\n  std::vector<int> parent(a.size(), -1);\n  for (int i = 0;\
    \ i < static_cast<int>(a.size()); ++i) {\n    auto v = std::int64_t(a[i]);\n \
    \   auto left = std::lower_bound(xs.begin(), xs.end(), v - hi) - xs.begin(),\n\
    \         right = std::upper_bound(xs.begin(), xs.end(), v - lo) - xs.begin();\n\
    \    E best{0, -1};\n    for (std::size_t l = left + cap, r = right + cap; l <\
    \ r; l /= 2, r /= 2) {\n      if (l & 1) {\n        best = std::max(best, tr[l++]);\n\
    \      }\n      if (r & 1) {\n        best = std::max(best, tr[--r]);\n      }\n\
    \    }\n    parent[i] = best.second;\n    std::size_t j =\n        cap + static_cast<std::size_t>(std::lower_bound(xs.begin(),\
    \ xs.end(), a[i]) - xs.begin());\n    tr[j] = std::max(tr[j], E{best.first + 1,\
    \ i});\n    while (j > 1) {\n      j /= 2;\n      tr[j] = std::max(tr[2 * j],\
    \ tr[2 * j + 1]);\n    }\n  }\n  std::vector<int> out;\n  for (int j = tr[1].second;\
    \ j >= 0; j = parent[j]) {\n    out.push_back(j);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedStepSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedStepSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> bounded_step_subsequence(const std::vector<int> &a,\
    \ int lo, int hi) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (lo\
    \ > hi) {\n    throw std::invalid_argument(\"reversed difference band\");\n  }\n\
    \  auto xs = a;\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  std::size_t cap = 1;\n  while (cap < xs.size()) {\n\
    \    cap *= 2;\n  }\n  using E = std::pair<int, int>;\n  std::vector<E> tr(2 *\
    \ cap, {0, -1});\n  std::vector<int> parent(a.size(), -1);\n  for (int i = 0;\
    \ i < static_cast<int>(a.size()); ++i) {\n    auto v = std::int64_t(a[i]);\n \
    \   auto left = std::lower_bound(xs.begin(), xs.end(), v - hi) - xs.begin(),\n\
    \         right = std::upper_bound(xs.begin(), xs.end(), v - lo) - xs.begin();\n\
    \    E best{0, -1};\n    for (std::size_t l = left + cap, r = right + cap; l <\
    \ r; l /= 2, r /= 2) {\n      if (l & 1) {\n        best = std::max(best, tr[l++]);\n\
    \      }\n      if (r & 1) {\n        best = std::max(best, tr[--r]);\n      }\n\
    \    }\n    parent[i] = best.second;\n    std::size_t j =\n        cap + static_cast<std::size_t>(std::lower_bound(xs.begin(),\
    \ xs.end(), a[i]) - xs.begin());\n    tr[j] = std::max(tr[j], E{best.first + 1,\
    \ i});\n    while (j > 1) {\n      j /= 2;\n      tr[j] = std::max(tr[2 * j],\
    \ tr[2 * j + 1]);\n    }\n  }\n  std::vector<int> out;\n  for (int j = tr[1].second;\
    \ j >= 0; j = parent[j]) {\n    out.push_back(j);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedStepSubsequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedStepSubsequence.hpp
layout: document
title: "\u63A1\u7528\u5F8C\u306E\u96A3\u63A5\u5DEE\u304C\u6307\u5B9A\u7BC4\u56F2\u306E\
  \u6700\u9577\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\u308B"
---

整数列から要素を削除する。残った列の隣接差「次の値−直前の値」が毎回 $[L,R]$ に入るようにして、最も多くの位置を残す。

## API

`eez::daily::bounded_step_subsequence(a, lo, hi)`

最長の残存部分列の元添字リスト。 $L>R$ の場合は `invalid_argument`。非減少に限定されず負の範囲・差 0 も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedStepSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=bounded_step_subsequence({1,4,3,7,6},1,3); assert(p.size()==3);
}
~~~

## 成立する理由

値 $v$ を末尾に採用する直前の値は $[v-R,v-L]$ の中から選ぶ。この範囲での最長長とその末尾添字を値圧縮したセグメント木で持ち、現在位置を読んでから一点を更新する。親ポインタをたどれば元位置の増加も保証される。

**関連問題：** [ABC339E](https://atcoder.jp/contests/abc339/tasks/abc339_e)
