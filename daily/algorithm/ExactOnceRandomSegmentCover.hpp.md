---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactOnceRandomSegmentCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactOnceRandomSegmentCover.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactOnceRandomSegmentCover.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactOnceRandomSegmentCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactOnceRandomSegmentCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RandomPaintSegment {\n  int l, r, p, q;\n};\ninline int exact_once_random_segment_cover(int\
    \ n, const std::vector<RandomPaintSegment> &segments) {\n  using I = std::int64_t;\n\
    \  constexpr int mod = 998244353;\n  if (n < 0) {\n    throw std::invalid_argument(\"\
    negative domain\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n \
    \     segments.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"input too large\");\n  }\n  auto inverse\
    \ = [](I a) {\n    I b = 1;\n    int e = mod - 2;\n    while (e) {\n      if (e\
    \ & 1) {\n        b = b * a % mod;\n      }\n      a = a * a % mod;\n      e /=\
    \ 2;\n    }\n    return b;\n  };\n  std::vector<int> diff(n + 1), occupied(n +\
    \ 1);\n  for (auto [l, r, p, q] : segments) {\n    if (l < 0 || r > n || r <=\
    \ l || p < 0 || p > q || q <= 0 || q >= mod) {\n      throw std::invalid_argument(\"\
    invalid interval probability\");\n    }\n    if (p == q) {\n      ++diff[l];\n\
    \      --diff[r];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n; ++i)\
    \ {\n    active += diff[i];\n    if (active > 1) {\n      return 0;\n    }\n \
    \   occupied[i + 1] = occupied[i] + active;\n  }\n  std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n + 1);\n  I base = 1;\n  for (auto [l, r, p, q] : segments) {\n\
    \    if (p == q) {\n      edges[l].emplace_back(r, 1);\n      continue;\n    }\n\
    \    base = base * (q - p) % mod * inverse(q) % mod;\n    if (p > 0 && occupied[l]\
    \ == occupied[r]) {\n      edges[l].emplace_back(r, static_cast<int>(p * inverse(q\
    \ - p) % mod));\n    }\n  }\n  std::vector<I> dp(n + 1);\n  dp[0] = 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (auto [r, w] : edges[i]) {\n      dp[r] =\
    \ (dp[r] + dp[i] * w) % mod;\n    }\n  }\n  return static_cast<int>(base * dp[n]\
    \ % mod);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactOnceRandomSegmentCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactOnceRandomSegmentCover.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct RandomPaintSegment {\n  int l, r, p, q;\n};\ninline int exact_once_random_segment_cover(int\
    \ n, const std::vector<RandomPaintSegment> &segments) {\n  using I = std::int64_t;\n\
    \  constexpr int mod = 998244353;\n  if (n < 0) {\n    throw std::invalid_argument(\"\
    negative domain\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2 ||\n \
    \     segments.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"input too large\");\n  }\n  auto inverse\
    \ = [](I a) {\n    I b = 1;\n    int e = mod - 2;\n    while (e) {\n      if (e\
    \ & 1) {\n        b = b * a % mod;\n      }\n      a = a * a % mod;\n      e /=\
    \ 2;\n    }\n    return b;\n  };\n  std::vector<int> diff(n + 1), occupied(n +\
    \ 1);\n  for (auto [l, r, p, q] : segments) {\n    if (l < 0 || r > n || r <=\
    \ l || p < 0 || p > q || q <= 0 || q >= mod) {\n      throw std::invalid_argument(\"\
    invalid interval probability\");\n    }\n    if (p == q) {\n      ++diff[l];\n\
    \      --diff[r];\n    }\n  }\n  int active = 0;\n  for (int i = 0; i < n; ++i)\
    \ {\n    active += diff[i];\n    if (active > 1) {\n      return 0;\n    }\n \
    \   occupied[i + 1] = occupied[i] + active;\n  }\n  std::vector<std::vector<std::pair<int,\
    \ int>>> edges(n + 1);\n  I base = 1;\n  for (auto [l, r, p, q] : segments) {\n\
    \    if (p == q) {\n      edges[l].emplace_back(r, 1);\n      continue;\n    }\n\
    \    base = base * (q - p) % mod * inverse(q) % mod;\n    if (p > 0 && occupied[l]\
    \ == occupied[r]) {\n      edges[l].emplace_back(r, static_cast<int>(p * inverse(q\
    \ - p) % mod));\n    }\n  }\n  std::vector<I> dp(n + 1);\n  dp[0] = 1;\n  for\
    \ (int i = 0; i < n; ++i) {\n    for (auto [r, w] : edges[i]) {\n      dp[r] =\
    \ (dp[r] + dp[i] * w) % mod;\n    }\n  }\n  return static_cast<int>(base * dp[n]\
    \ % mod);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactOnceRandomSegmentCover.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactOnceRandomSegmentCover.hpp
layout: document
title: "\u72EC\u7ACB\u306B\u6709\u52B9\u5316\u3059\u308B\u533A\u9593\u3067\u5404\u70B9\
  \u3092\u4E00\u5EA6\u3060\u3051\u8986\u3046\u78BA\u7387"
---

整数点列と半開区間が与えられる。区間ごとに指定された確率で独立に塗るとき、全ての点がちょうど一度塗られる確率を求める。

## API

`eez::daily::exact_once_random_segment_cover(n,segments)`

法 $998244353$ での確率の値。 各区間は $0\le l<r\le N$。分子・分母は $0\le p\le q<998244353$, $q>0$。必ず塗る区間も、決して塗らない区間も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M\log P)$ 時間、$O(N+M)$ 空間。$P=998244353$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactOnceRandomSegmentCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exact_once_random_segment_cover(2,{ {0,1,1,1},{1,2,1,2} })==499122177);
}
~~~

## 成立する理由

必須区間同士が重なれば不可能。その他の全区間が不採用である確率を先に掛け、採用する区間だけオッズ $p/(q-p)$ を掛け直す。必須区間と衝突する任意区間は採用できない。残る集合のうち完全被覆となるものは端点をつなぐ道と一対一。

**関連問題：** [CF2125D](https://codeforces.com/contest/2125/problem/D)
