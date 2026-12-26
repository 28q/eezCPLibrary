---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeDoublingGcdWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeDoublingGcdWindow.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneTimeDoublingGcdWindow.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeDoublingGcdWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeDoublingGcdWindow.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DoubledGcdWindow\
    \ {\n  std::int64_t score;\n  int left, right;\n  bool doubled;\n};\n// If doubled,\
    \ double exactly the entries with minimum power of two on [left,right).\ninline\
    \ DoubledGcdWindow one_time_doubling_gcd_window(const std::vector<int> &a, int\
    \ k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative doubling budget\"\
    );\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  std::vector<std::pair<int,\
    \ int>> old, cur;\n  std::array<std::vector<int>, std::numeric_limits<unsigned>::digits>\
    \ seen;\n  DoubledGcdWindow best{0, 0, 0, false};\n  for (int r = 0; r < static_cast<int>(a.size());\
    \ ++r) {\n    if (a[r] <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n    seen[std::countr_zero(static_cast<unsigned>(a[r]))].push_back(r);\n\
    \    cur.clear();\n    const auto append = [&](int g, int earliest) {\n      if\
    \ (cur.empty() || cur.back().first != g) {\n        cur.emplace_back(g, earliest);\n\
    \      }\n    };\n    for (auto [g, l] : old) {\n      append(std::gcd(g, a[r]),\
    \ l);\n    }\n    append(a[r], r);\n    for (std::size_t j = 0; j < cur.size();\
    \ ++j) {\n      auto [g, l] = cur[j];\n      const int stop = j + 1 == cur.size()\
    \ ? r + 1 : cur[j + 1].second;\n      auto score = std::int64_t(g) * (r - l +\
    \ 1);\n      if (score > best.score) {\n        best = {score, l, r + 1, false};\n\
    \      }\n      const auto &v = seen[std::countr_zero(static_cast<unsigned>(g))];\n\
    \      if (v.size() > static_cast<std::size_t>(k)) {\n        l = std::max(l,\
    \ 1 + v[v.size() - 1 - static_cast<std::size_t>(k)]);\n      }\n      if (l >=\
    \ stop) {\n        continue;\n      }\n      score = std::int64_t(2) * g * (r\
    \ - l + 1);\n      if (score > best.score) {\n        best = {score, l, r + 1,\
    \ true};\n      }\n    }\n    cur.swap(old);\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeDoublingGcdWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeDoublingGcdWindow.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DoubledGcdWindow\
    \ {\n  std::int64_t score;\n  int left, right;\n  bool doubled;\n};\n// If doubled,\
    \ double exactly the entries with minimum power of two on [left,right).\ninline\
    \ DoubledGcdWindow one_time_doubling_gcd_window(const std::vector<int> &a, int\
    \ k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative doubling budget\"\
    );\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  std::vector<std::pair<int,\
    \ int>> old, cur;\n  std::array<std::vector<int>, std::numeric_limits<unsigned>::digits>\
    \ seen;\n  DoubledGcdWindow best{0, 0, 0, false};\n  for (int r = 0; r < static_cast<int>(a.size());\
    \ ++r) {\n    if (a[r] <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n    seen[std::countr_zero(static_cast<unsigned>(a[r]))].push_back(r);\n\
    \    cur.clear();\n    const auto append = [&](int g, int earliest) {\n      if\
    \ (cur.empty() || cur.back().first != g) {\n        cur.emplace_back(g, earliest);\n\
    \      }\n    };\n    for (auto [g, l] : old) {\n      append(std::gcd(g, a[r]),\
    \ l);\n    }\n    append(a[r], r);\n    for (std::size_t j = 0; j < cur.size();\
    \ ++j) {\n      auto [g, l] = cur[j];\n      const int stop = j + 1 == cur.size()\
    \ ? r + 1 : cur[j + 1].second;\n      auto score = std::int64_t(g) * (r - l +\
    \ 1);\n      if (score > best.score) {\n        best = {score, l, r + 1, false};\n\
    \      }\n      const auto &v = seen[std::countr_zero(static_cast<unsigned>(g))];\n\
    \      if (v.size() > static_cast<std::size_t>(k)) {\n        l = std::max(l,\
    \ 1 + v[v.size() - 1 - static_cast<std::size_t>(k)]);\n      }\n      if (l >=\
    \ stop) {\n        continue;\n      }\n      score = std::int64_t(2) * g * (r\
    \ - l + 1);\n      if (score > best.score) {\n        best = {score, l, r + 1,\
    \ true};\n      }\n    }\n    cur.swap(old);\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneTimeDoublingGcdWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTimeDoublingGcdWindow.hpp
layout: document
title: "\u5404\u70B9\u4E00\u5EA6\u306E\u500D\u5316\u3067\u533A\u9593\u306E\u9577\u3055\
  \xD7GCD\u3092\u6700\u5927\u5316\u3059\u308B"
---

正整数列の高々 $K$ 点を一度ずつ2倍にする。連続区間の長さと最大公約数の積を最大化する。

## API

`eez::daily::one_time_doubling_gcd_window(a,k)`

最大値 `score`、半開区間 `left,right` と倍化指示 `doubled`。 `doubled` が真なら選んだ区間で2の指数が最小の全要素を2倍にする。非正の要素・負の予算は `invalid_argument`。空列はスコア0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B$ を最大要素のビット長として、$O(NB^2)$ 時間・$O(N+B)$ 空間（GCDに $O(B)$ を見込む）。

## 使用例

~~~cpp
#include "daily/algorithm/OneTimeDoublingGcdWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=one_time_doubling_gcd_window({2,4},1);
    assert(x.score==8 && x.doubled && x.left==0 && x.right==2);
}
~~~

## 成立する理由

固定区間の奇数部分は改善せず、GCDを2倍にできる条件は2の最小指数を持つ要素が高々 $K$ 個であること。右端を固定した接尾辞の異なるGCDは約数列を作り、高々 $B$ 種類。各GCDの左端候補は連続し、最も左のものが最長。指数別に発生位置を持てば、倍化可能な左端の下限も1回の参照で得られる。

**関連問題：** [LC3574](https://leetcode.com/problems/maximize-subarray-gcd-score/)
