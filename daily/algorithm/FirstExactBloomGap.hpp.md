---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExactBloomGap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExactBloomGap.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstExactBloomGap.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExactBloomGap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExactBloomGap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExactBloomGap {\n  int day, left, right;\n};\n\
    inline std::optional<ExactBloomGap> first_exact_bloom_gap(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative gap\");\n  }\n  std::set<int>\
    \ s;\n  std::optional<ExactBloomGap> first;\n  int n = (int)a.size();\n  for (int\
    \ i = 0; i < n; ++i) {\n    int x = a[i];\n    if (x < 0 || x >= n) {\n      throw\
    \ std::invalid_argument(\"invalid flower position\");\n    }\n    auto [it, ok]\
    \ = s.insert(x);\n    if (!ok) {\n      throw std::invalid_argument(\"duplicate\
    \ flower\");\n    }\n    if (first) {\n      continue;\n    }\n    if (it != s.begin())\
    \ {\n      int l = *std::prev(it);\n      if (x - l - 1 == k) {\n        first\
    \ = ExactBloomGap{i + 1, l, x};\n      }\n    }\n    auto nx = std::next(it);\n\
    \    if (!first && nx != s.end() && *nx - x - 1 == k) {\n      first = ExactBloomGap{i\
    \ + 1, x, *nx};\n    }\n  }\n  return first;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExactBloomGap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExactBloomGap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExactBloomGap {\n  int day, left, right;\n};\n\
    inline std::optional<ExactBloomGap> first_exact_bloom_gap(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative gap\");\n  }\n  std::set<int>\
    \ s;\n  std::optional<ExactBloomGap> first;\n  int n = (int)a.size();\n  for (int\
    \ i = 0; i < n; ++i) {\n    int x = a[i];\n    if (x < 0 || x >= n) {\n      throw\
    \ std::invalid_argument(\"invalid flower position\");\n    }\n    auto [it, ok]\
    \ = s.insert(x);\n    if (!ok) {\n      throw std::invalid_argument(\"duplicate\
    \ flower\");\n    }\n    if (first) {\n      continue;\n    }\n    if (it != s.begin())\
    \ {\n      int l = *std::prev(it);\n      if (x - l - 1 == k) {\n        first\
    \ = ExactBloomGap{i + 1, l, x};\n      }\n    }\n    auto nx = std::next(it);\n\
    \    if (!first && nx != s.end() && *nx - x - 1 == k) {\n      first = ExactBloomGap{i\
    \ + 1, x, *nx};\n    }\n  }\n  return first;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstExactBloomGap.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstExactBloomGap.hpp
layout: document
title: "\u4E21\u7AEF\u3060\u3051\u54B2\u3044\u305F\u6307\u5B9A\u5E45\u306E\u9699\u9593\
  \u304C\u521D\u3081\u3066\u73FE\u308C\u308B\u65E5"
---

毎日、それまで空いていた位置に花が一つ咲く。左右の端が開花済みで、その間にちょうど $K$ 個の未開花位置が連続する組が初めて生じる日を求める。

## API

`eez::daily::first_exact_bloom_gap(order,k)`

1始まりの最初の日と、条件を満たす両端の位置。存在しなければ `nullopt`。 入力は位置 $0,\ldots,N-1$ の順列。端点は0始まり。$K$ は非負で、同じ日のどれか一組を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FirstExactBloomGap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=first_exact_bloom_gap({0,2,1},1); assert(p && p->day==2 && p->left==0 && p->right==2);
}
~~~

## 成立する理由

新しい組の両端の片方は、今咲いた点でなければならない。そこから順序集合内の直近の左右の点を見れば、間がすべて未開花かつ幅がちょうど $K$ か判定できる。

**関連問題：** [LC683](https://leetcode.com/problems/k-empty-slots/)
