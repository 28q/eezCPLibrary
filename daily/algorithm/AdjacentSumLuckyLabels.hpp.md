---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumLuckyLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumLuckyLabels.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentSumLuckyLabels.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumLuckyLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumLuckyLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LuckyAdjacentSumPlan {\n  int count;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline LuckyAdjacentSumPlan adjacent_sum_lucky_labels(const std::vector<int>\
    \ &a,\n                                                      const std::vector<int>\
    \ &targets) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto t\
    \ = targets;\n  std::sort(t.begin(), t.end());\n  t.erase(std::unique(t.begin(),\
    \ t.end()), t.end());\n  std::map<std::int64_t, int> cnt;\n  std::int64_t offset\
    \ = 0, initial = 0;\n  int best = 0, n = static_cast<int>(a.size()) + 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (int v : t) {\n      auto x = (i % 2 ? offset\
    \ - v : v - offset);\n      int c = ++cnt[x];\n      if (c > best) {\n       \
    \ best = c;\n        initial = x;\n      }\n    }\n    if (i + 1 < n) {\n    \
    \  offset = a[i] - offset;\n    }\n  }\n  std::vector<std::int64_t> values(n);\n\
    \  values[0] = initial;\n  for (int i = 1; i < n; ++i) {\n    values[i] = a[i\
    \ - 1] - values[i - 1];\n  }\n  return {best, values};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumLuckyLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumLuckyLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LuckyAdjacentSumPlan {\n  int count;\n  std::vector<std::int64_t>\
    \ values;\n};\ninline LuckyAdjacentSumPlan adjacent_sum_lucky_labels(const std::vector<int>\
    \ &a,\n                                                      const std::vector<int>\
    \ &targets) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  auto t\
    \ = targets;\n  std::sort(t.begin(), t.end());\n  t.erase(std::unique(t.begin(),\
    \ t.end()), t.end());\n  std::map<std::int64_t, int> cnt;\n  std::int64_t offset\
    \ = 0, initial = 0;\n  int best = 0, n = static_cast<int>(a.size()) + 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (int v : t) {\n      auto x = (i % 2 ? offset\
    \ - v : v - offset);\n      int c = ++cnt[x];\n      if (c > best) {\n       \
    \ best = c;\n        initial = x;\n      }\n    }\n    if (i + 1 < n) {\n    \
    \  offset = a[i] - offset;\n    }\n  }\n  std::vector<std::int64_t> values(n);\n\
    \  values[0] = initial;\n  for (int i = 1; i < n; ++i) {\n    values[i] = a[i\
    \ - 1] - values[i - 1];\n  }\n  return {best, values};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentSumLuckyLabels.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentSumLuckyLabels.hpp
layout: document
title: "\u96A3\u63A5\u548C\u3092\u56FA\u5B9A\u3057\u3066\u597D\u304D\u306A\u5024\u3068\
  \u4E00\u81F4\u3059\u308B\u4F4D\u7F6E\u3092\u6700\u5927\u5316"
---

全隣接対の和と有限の目標値集合から、一致位置数が最大となる元の整数列を一つ求める。

## API

`eez::daily::adjacent_sum_lucky_labels(sums, targets)`

最大一致数と、各隣接和を正しく実現する元列。 元列の長さは和の個数＋1。目標値の重複は一種類として数える。値と差の計算は 64 bit。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる目標値を $M$ 個、異なる先頭候補を $D$ 個として時間 $O(NM\log(D+2)+N+T\log T)$、領域 $O(N+T+D)$（$T$ は入力目標数）。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentSumLuckyLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_sum_lucky_labels({3,3},{1,2}); assert(p.count==3);
}
~~~

## 成立する理由

先頭を $x$ とすると、全成分は交互に $x+b_i$ または $-x+b_i$ となる。各位置・各目標値に対して一致させる先頭候補はちょうど一つなので、候補を集計して最多のものを採用する。

**関連問題：** [ABC255E](https://atcoder.jp/contests/abc255/tasks/abc255_e)
