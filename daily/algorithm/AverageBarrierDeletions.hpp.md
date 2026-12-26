---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AverageBarrierDeletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageBarrierDeletions.hpp
  bundledCode: "#line 2 \"daily/algorithm/AverageBarrierDeletions.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageBarrierDeletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AverageBarrierDeletions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Delete positions as BARRIERS:\
    \ segments across a deleted element are not joined.\ninline std::vector<int> average_barrier_deletions(const\
    \ std::vector<int> &a, int threshold) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  int last =\
    \ -1;\n  std::vector<int> out;\n  for (int r = 1; r < static_cast<int>(a.size());\
    \ ++r) {\n    const auto two = std::int64_t(a[r - 1]) + a[r];\n    const bool\
    \ bad2 = r - 1 > last && two < 2LL * threshold;\n    const bool bad3 = r - 2 >\
    \ last && two + a[r - 2] < 3LL * threshold;\n    if (bad2 || bad3) {\n      out.push_back(r);\n\
    \      last = r;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AverageBarrierDeletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AverageBarrierDeletions.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Delete positions as BARRIERS:\
    \ segments across a deleted element are not joined.\ninline std::vector<int> average_barrier_deletions(const\
    \ std::vector<int> &a, int threshold) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many items\");\n  }\n  int last =\
    \ -1;\n  std::vector<int> out;\n  for (int r = 1; r < static_cast<int>(a.size());\
    \ ++r) {\n    const auto two = std::int64_t(a[r - 1]) + a[r];\n    const bool\
    \ bad2 = r - 1 > last && two < 2LL * threshold;\n    const bool bad3 = r - 2 >\
    \ last && two + a[r - 2] < 3LL * threshold;\n    if (bad2 || bad3) {\n      out.push_back(r);\n\
    \      last = r;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AverageBarrierDeletions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AverageBarrierDeletions.hpp
layout: document
title: "\u5168\u3066\u306E\u6B8B\u5B58\u9023\u7D9A\u533A\u9593\u306E\u5E73\u5747\u4E0B\
  \u9650\u3092\u5B88\u308B\u6700\u5C11\u306E\u5207\u308C\u76EE\u3092\u7F6E\u304F"
---

点を消すとそこが障壁になる。消されていない長さ2以上の連続区間がどれも平均 $T$ 以上になるように、最少個の削除位置を求める。

## API

`eez::daily::average_barrier_deletions(a,threshold)`

削除位置の昇順列（0始まり）。 削除の左右は連結しない。$T$ と列の各値は符号付き整数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AverageBarrierDeletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(average_barrier_deletions({1,1,5,1,1},2)==std::vector<int>({1,4}));
}
~~~

## 成立する理由

2以上の整数は2と3の和に分けられる。したがって長さ2・3の区間がすべて下限を守れば長い区間も守る。違反する区間に一つずつ削除位置を当てる問題なので、右端の昇順に未被覆の違反区間を見つけたらその右端を消す貪欲法が最適。

**関連問題：** [CF1616D](https://codeforces.com/problemset/problem/1616/D)
