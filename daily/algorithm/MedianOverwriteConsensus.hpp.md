---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MedianOverwriteConsensus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianOverwriteConsensus.hpp
  bundledCode: "#line 2 \"daily/algorithm/MedianOverwriteConsensus.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianOverwriteConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MedianOverwriteConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline bool\
    \ median_overwrite_consensus(const std::vector<int> &a, int target) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty()) {\n    return\
    \ true;\n  }\n  if (std::find(a.begin(), a.end(), target) == a.end()) {\n    return\
    \ false;\n  }\n  if (a.size() == 1) {\n    return true;\n  }\n  int last = -3;\n\
    \  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    if (a[i] >= target)\
    \ {\n      if (i - last <= 2) {\n        return true;\n      }\n      last = i;\n\
    \    }\n  }\n  return false;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MedianOverwriteConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MedianOverwriteConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline bool\
    \ median_overwrite_consensus(const std::vector<int> &a, int target) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty()) {\n    return\
    \ true;\n  }\n  if (std::find(a.begin(), a.end(), target) == a.end()) {\n    return\
    \ false;\n  }\n  if (a.size() == 1) {\n    return true;\n  }\n  int last = -3;\n\
    \  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    if (a[i] >= target)\
    \ {\n      if (i - last <= 2) {\n        return true;\n      }\n      last = i;\n\
    \    }\n  }\n  return false;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MedianOverwriteConsensus.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MedianOverwriteConsensus.hpp
layout: document
title: "\u533A\u9593\u3092\u4E0B\u5074\u4E2D\u592E\u5024\u3067\u4E0A\u66F8\u304D\u3057\
  \u3066\u6307\u5B9A\u5024\u306B\u63C3\u3048\u308B"
---

整数列に対し、任意の非空区間をその下側中央値で塗りつぶせる。全要素を指定値 $T$ に揃えられるか判定する。

## API

`eez::daily::median_overwrite_consensus(a, target)`

到達可否。操作回数の最小化は扱わない。 空列では真。長さ $2$ の中央値は小さいほう。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MedianOverwriteConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(median_overwrite_consensus({3,0,2,0,1},1)); assert(!median_overwrite_consensus({1,0,0,1},1));
}
~~~

## 成立する理由

目標値は元から必要である。また $T$ 以上の二点が距離 2 以内になければ、長さ 2 以上の区間で $T$ 以上が過半数になることはなく、個数を増やせない。逆にそのような二点があれば長さ 2 または 3 の高い塊を作り、元の $T$ を消さずその隣まで広げられる。そこを長さ 2 の下側中央値で $T$ にし、隣接する二つの $T$ から長さ 3 の操作で左右へ増やせる。最初の塊に $T$ が含まれる場合は、その操作の中央値を $T$ にするか、隣接する大きな値との長さ 2 の操作を先に行う。

**関連問題：** [CF1350D](https://codeforces.com/problemset/problem/1350/D)
