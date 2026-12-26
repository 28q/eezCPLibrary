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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankWeightedRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankWeightedRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/RankWeightedRetention.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankWeightedRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankWeightedRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t> rank_weighted_retention(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (static_cast<std::size_t>(k)\
    \ > a.size()) {\n    return std::nullopt;\n  }\n  std::vector<std::int64_t> d(k\
    \ + 1);\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    for (int\
    \ j = std::min(k, i + 1); j >= 1; --j) {\n      auto x = d[j - 1], y = std::int64_t(j)\
    \ * a[i];\n      if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() -\
    \ y) ||\n          (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y))\
    \ {\n        throw std::overflow_error(\"score too large\");\n      }\n      auto\
    \ val = x + y;\n      if (j == i + 1 || val > d[j]) {\n        d[j] = val;\n \
    \     }\n    }\n  }\n  return d[k];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankWeightedRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankWeightedRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t> rank_weighted_retention(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (static_cast<std::size_t>(k)\
    \ > a.size()) {\n    return std::nullopt;\n  }\n  std::vector<std::int64_t> d(k\
    \ + 1);\n  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    for (int\
    \ j = std::min(k, i + 1); j >= 1; --j) {\n      auto x = d[j - 1], y = std::int64_t(j)\
    \ * a[i];\n      if ((y > 0 && x > std::numeric_limits<std::int64_t>::max() -\
    \ y) ||\n          (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y))\
    \ {\n        throw std::overflow_error(\"score too large\");\n      }\n      auto\
    \ val = x + y;\n      if (j == i + 1 || val > d[j]) {\n        d[j] = val;\n \
    \     }\n    }\n  }\n  return d[k];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankWeightedRetention.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankWeightedRetention.hpp
layout: document
title: "\u9806\u5E8F\u3092\u4FDD\u3063\u3066K\u500B\u3092\u6B8B\u3057\u63A1\u7528\u9806\
  \u306E\u91CD\u307F\u3067\u5F97\u70B9\u3092\u6700\u5927\u5316"
---

整数列から順序を保ってちょうど $K$ 個を残す。残した第 $j$ 要素に係数 $j$ を掛けた総和の最大値を求める。

## API

`eez::daily::rank_weighted_retention(a, k)`

得られる最大総和。$K>N$ の場合は `nullopt`。 先頭の係数は 1。負の個数は `invalid_argument`、途中の候補が 64-bit 範囲外なら `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RankWeightedRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rank_weighted_retention({5,4,-1,8},2)==21);
}
~~~

## 成立する理由

先頭から見た採用数 $j$ ごとに最大得点を持つ。新しい要素を飛ばすか、$j$ 番目に残して係数 $j$ で加算するかの二択を比較する。採用数を降順に処理することで同じ要素を二度使わない。

**関連問題：** [ABC267D](https://atcoder.jp/contests/abc267/tasks/abc267_d)
