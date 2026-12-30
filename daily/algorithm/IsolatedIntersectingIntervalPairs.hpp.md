---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_16.cpp
    title: tests/sequence_transforms/range2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<int, int>>\nisolated_intersecting_interval_pairs(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  int n = (int)a.size();\n  std::vector<std::tuple<int,\
    \ int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    auto [l, r] = a[i];\n\
    \    if (l > r) {\n      throw std::invalid_argument(\"reversed interval\");\n\
    \    }\n    ord.emplace_back(r, l, i);\n  }\n  std::sort(ord.begin(), ord.end());\n\
    \  std::vector<int> rights;\n  std::size_t cap = 1;\n  while (cap < a.size())\
    \ {\n    cap *= 2;\n  }\n  E none{std::numeric_limits<int>::min(), -1};\n  std::vector<E>\
    \ seg(2 * cap, none);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] =\
    \ ord[i];\n    (void)id;\n    rights.push_back(r);\n    seg[cap + i] = {l, i};\n\
    \  }\n  for (std::size_t p = cap; p-- > 1;) {\n    seg[p] = std::max(seg[2 * p],\
    \ seg[2 * p + 1]);\n  }\n  auto maxleft = [&](int lo, int hi) {\n    E best =\
    \ none;\n    for (std::size_t l = cap + lo, r = cap + hi; l < r; l /= 2, r /=\
    \ 2) {\n      if (l & 1) {\n        best = std::max(best, seg[l++]);\n      }\n\
    \      if (r & 1) {\n        best = std::max(best, seg[--r]);\n      }\n    }\n\
    \    return best;\n  };\n  std::vector<int> d(n + 1), from(n + 1), mate(n + 1,\
    \ -1);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] = ord[i];\n    (void)r;\n\
    \    (void)id;\n    int first = (int)(std::lower_bound(rights.begin(), rights.end(),\
    \ l) - rights.begin());\n    d[i + 1] = d[i];\n    from[i + 1] = i;\n    if (first\
    \ < i) {\n      auto [lx, j] = maxleft(first, i);\n      int k =\n          (int)(std::lower_bound(rights.begin(),\
    \ rights.end(), std::min(l, lx)) - rights.begin());\n      if (d[k] + 1 > d[i\
    \ + 1]) {\n        d[i + 1] = d[k] + 1;\n        from[i + 1] = k;\n        mate[i\
    \ + 1] = j;\n      }\n    }\n  }\n  std::vector<E> pairs;\n  for (int i = n; i;\
    \ i = from[i]) {\n    if (mate[i] >= 0) {\n      pairs.emplace_back(std::get<2>(ord[mate[i]]),\
    \ std::get<2>(ord[i - 1]));\n    }\n  }\n  std::reverse(pairs.begin(), pairs.end());\n\
    \  return pairs;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<int, int>>\nisolated_intersecting_interval_pairs(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  int n = (int)a.size();\n  std::vector<std::tuple<int,\
    \ int, int>> ord;\n  for (int i = 0; i < n; ++i) {\n    auto [l, r] = a[i];\n\
    \    if (l > r) {\n      throw std::invalid_argument(\"reversed interval\");\n\
    \    }\n    ord.emplace_back(r, l, i);\n  }\n  std::sort(ord.begin(), ord.end());\n\
    \  std::vector<int> rights;\n  std::size_t cap = 1;\n  while (cap < a.size())\
    \ {\n    cap *= 2;\n  }\n  E none{std::numeric_limits<int>::min(), -1};\n  std::vector<E>\
    \ seg(2 * cap, none);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] =\
    \ ord[i];\n    (void)id;\n    rights.push_back(r);\n    seg[cap + i] = {l, i};\n\
    \  }\n  for (std::size_t p = cap; p-- > 1;) {\n    seg[p] = std::max(seg[2 * p],\
    \ seg[2 * p + 1]);\n  }\n  auto maxleft = [&](int lo, int hi) {\n    E best =\
    \ none;\n    for (std::size_t l = cap + lo, r = cap + hi; l < r; l /= 2, r /=\
    \ 2) {\n      if (l & 1) {\n        best = std::max(best, seg[l++]);\n      }\n\
    \      if (r & 1) {\n        best = std::max(best, seg[--r]);\n      }\n    }\n\
    \    return best;\n  };\n  std::vector<int> d(n + 1), from(n + 1), mate(n + 1,\
    \ -1);\n  for (int i = 0; i < n; ++i) {\n    auto [r, l, id] = ord[i];\n    (void)r;\n\
    \    (void)id;\n    int first = (int)(std::lower_bound(rights.begin(), rights.end(),\
    \ l) - rights.begin());\n    d[i + 1] = d[i];\n    from[i + 1] = i;\n    if (first\
    \ < i) {\n      auto [lx, j] = maxleft(first, i);\n      int k =\n          (int)(std::lower_bound(rights.begin(),\
    \ rights.end(), std::min(l, lx)) - rights.begin());\n      if (d[k] + 1 > d[i\
    \ + 1]) {\n        d[i + 1] = d[k] + 1;\n        from[i + 1] = k;\n        mate[i\
    \ + 1] = j;\n      }\n    }\n  }\n  std::vector<E> pairs;\n  for (int i = n; i;\
    \ i = from[i]) {\n    if (mate[i] >= 0) {\n      pairs.emplace_back(std::get<2>(ord[mate[i]]),\
    \ std::get<2>(ord[i - 1]));\n    }\n  }\n  std::reverse(pairs.begin(), pairs.end());\n\
    \  return pairs;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
layout: document
title: "\u540C\u3058\u7D44\u306E\u4E8C\u533A\u9593\u306F\u4EA4\u5DEE\u3057\u7570\u306A\
  \u308B\u7D44\u306F\u4EA4\u5DEE\u3057\u306A\u3044\u6700\u5927\u7D44\u6570"
---

閉区間の列から何本かを削る。残りを、同じ組の二本は共通点を持ち、異なる組の区間は共通点を持たないよう分ける。最大数の組を残す。

## API

`eez::daily::isolated_intersecting_interval_pairs(intervals)`

残す元添字の組。最少削除数は入力本数からその二倍を引いたもの。 端点は符号付き整数で、同一点の閉区間や同一内容の別入力を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IsolatedIntersectingIntervalPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=isolated_intersecting_interval_pairs({ {0,2},{2,4},{5,7},{6,8} }); assert(p.size()==2);
}
~~~

## 成立する理由

右端の昇順で最後のペアを確定する。現在の区間と交差する以前の候補は右端順の連続範囲。その中で左端が最大の相手はペア全体の左端を最も右にでき、それ以前の確定ペア数で他の相手に劣らない。

**関連問題：** [CF1841D](https://codeforces.com/contest/1841/problem/D)
