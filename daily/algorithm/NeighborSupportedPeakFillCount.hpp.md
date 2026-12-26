---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedPeakFillCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedPeakFillCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborSupportedPeakFillCount.hpp\"\n \
    \            // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedPeakFillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedPeakFillCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int neighbor_supported_peak_fill_count(const std::vector<std::optional<int>>\
    \ &a, int v,\n                                              int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (v <= 0 || mod <= 0) {\n\
    \    throw std::invalid_argument(\"invalid alphabet or modulus\");\n  }\n  if\
    \ (v > 1000000) {\n    throw std::length_error(\"alphabet too large\");\n  }\n\
    \  for (auto x : a) {\n    if (x && (*x < 0 || *x >= v)) {\n      throw std::invalid_argument(\"\
    invalid fixed height\");\n    }\n  }\n  if (a.empty()) {\n    return 1 % mod;\n\
    \  }\n  using L = std::int64_t;\n  std::vector<int> need(v), good(v), n2(v), g2(v);\n\
    \  for (int x = 0; x < v; ++x) {\n    if (!a[0] || *a[0] == x) {\n      need[x]\
    \ = 1 % mod;\n    }\n  }\n  for (int i = 1; i < (int)a.size(); ++i) {\n    int\
    \ left = 0, right = 0;\n    for (int s : good) {\n      right = (int)((L(right)\
    \ + s) % mod);\n    }\n    for (int x = 0; x < v; ++x) {\n      right -= good[x];\n\
    \      if (right < 0) {\n        right += mod;\n      }\n      bool allow = !a[i]\
    \ || *a[i] == x;\n      n2[x] = allow ? left : 0;\n      g2[x] = allow ? (int)((L(right)\
    \ + good[x] + need[x]) % mod) : 0;\n      left = (int)((L(left) + need[x] + good[x])\
    \ % mod);\n    }\n    need.swap(n2);\n    good.swap(g2);\n  }\n  int result =\
    \ 0;\n  for (int x : good) {\n    result = (int)((L(result) + x) % mod);\n  }\n\
    \  return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSupportedPeakFillCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSupportedPeakFillCount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int neighbor_supported_peak_fill_count(const std::vector<std::optional<int>>\
    \ &a, int v,\n                                              int mod) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (v <= 0 || mod <= 0) {\n\
    \    throw std::invalid_argument(\"invalid alphabet or modulus\");\n  }\n  if\
    \ (v > 1000000) {\n    throw std::length_error(\"alphabet too large\");\n  }\n\
    \  for (auto x : a) {\n    if (x && (*x < 0 || *x >= v)) {\n      throw std::invalid_argument(\"\
    invalid fixed height\");\n    }\n  }\n  if (a.empty()) {\n    return 1 % mod;\n\
    \  }\n  using L = std::int64_t;\n  std::vector<int> need(v), good(v), n2(v), g2(v);\n\
    \  for (int x = 0; x < v; ++x) {\n    if (!a[0] || *a[0] == x) {\n      need[x]\
    \ = 1 % mod;\n    }\n  }\n  for (int i = 1; i < (int)a.size(); ++i) {\n    int\
    \ left = 0, right = 0;\n    for (int s : good) {\n      right = (int)((L(right)\
    \ + s) % mod);\n    }\n    for (int x = 0; x < v; ++x) {\n      right -= good[x];\n\
    \      if (right < 0) {\n        right += mod;\n      }\n      bool allow = !a[i]\
    \ || *a[i] == x;\n      n2[x] = allow ? left : 0;\n      g2[x] = allow ? (int)((L(right)\
    \ + good[x] + need[x]) % mod) : 0;\n      left = (int)((L(left) + need[x] + good[x])\
    \ % mod);\n    }\n    need.swap(n2);\n    good.swap(g2);\n  }\n  int result =\
    \ 0;\n  for (int x : good) {\n    result = (int)((L(result) + x) % mod);\n  }\n\
    \  return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborSupportedPeakFillCount.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborSupportedPeakFillCount.hpp
layout: document
title: "\u3069\u306E\u70B9\u3082\u96A3\u306B\u540C\u3058\u9AD8\u3055\u4EE5\u4E0A\u3092\
  \u3082\u3064\u88DC\u5B8C\u5217\u3092\u6570\u3048\u308B"
---

各点が固定値または自由点の列を、0以上 $V$ 未満の値で埋める。すべての点に、自分以上の値を持つ直近の左右いずれかの隣人がいる完成列を数える。

## API

`eez::daily::neighbor_supported_peak_fill_count(a,v,mod)`

指定した正の法での通り数。空列は一通り、一点だけの列は零。 自由点は optional の空値。値域サイズは1から100万まで。法が合成数でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NV)$ 時間、$O(V)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSupportedPeakFillCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_supported_peak_fill_count({std::nullopt,std::nullopt},3,100)==3);
}
~~~

## 成立する理由

現在の末尾が左隣に既に支えられたかを区別する。新しい値が大きければ以前の状態に関係なく末尾を支え、自身には右の支えが必要。等しければ両者が支え合い、小さければ元の末尾が既に支えられた場合だけ可能。値域の前後累積でまとめる。

**関連問題：** [CF1067A](https://codeforces.com/contest/1067/problem/A)
