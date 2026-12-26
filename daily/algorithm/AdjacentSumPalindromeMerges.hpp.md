---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumPalindromeMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumPalindromeMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentSumPalindromeMerges.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumPalindromeMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumPalindromeMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PalindromeSumPlan\
    \ {\n  int merges;\n  std::vector<int> ends;\n};\ninline PalindromeSumPlan adjacent_sum_palindrome_merges(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n  }\n  int n = static_cast<int>(a.size()), i = 0, j = n;\n\
    \  std::vector<int> head, tail;\n  while (i < j) {\n    if (i + 1 == j) {\n  \
    \    head.push_back(j);\n      break;\n    }\n    int l = i + 1, r = j - 1;\n\
    \    std::int64_t left = a[i], right = a[j - 1];\n    while (l < r && left !=\
    \ right) {\n      if (left < right) {\n        left += a[l++];\n      } else {\n\
    \        right += a[--r];\n      }\n    }\n    if (left != right) {\n      head.push_back(j);\n\
    \      break;\n    }\n    head.push_back(l);\n    tail.push_back(j);\n    i =\
    \ l;\n    j = r;\n  }\n  head.insert(head.end(), tail.rbegin(), tail.rend());\n\
    \  return {n - static_cast<int>(head.size()), head};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentSumPalindromeMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentSumPalindromeMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PalindromeSumPlan\
    \ {\n  int merges;\n  std::vector<int> ends;\n};\ninline PalindromeSumPlan adjacent_sum_palindrome_merges(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"positive values\
    \ required\");\n    }\n  }\n  int n = static_cast<int>(a.size()), i = 0, j = n;\n\
    \  std::vector<int> head, tail;\n  while (i < j) {\n    if (i + 1 == j) {\n  \
    \    head.push_back(j);\n      break;\n    }\n    int l = i + 1, r = j - 1;\n\
    \    std::int64_t left = a[i], right = a[j - 1];\n    while (l < r && left !=\
    \ right) {\n      if (left < right) {\n        left += a[l++];\n      } else {\n\
    \        right += a[--r];\n      }\n    }\n    if (left != right) {\n      head.push_back(j);\n\
    \      break;\n    }\n    head.push_back(l);\n    tail.push_back(j);\n    i =\
    \ l;\n    j = r;\n  }\n  head.insert(head.end(), tail.rbegin(), tail.rend());\n\
    \  return {n - static_cast<int>(head.size()), head};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentSumPalindromeMerges.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentSumPalindromeMerges.hpp
layout: document
title: "\u96A3\u63A5\u548C\u3078\u306E\u7E2E\u7D04\u3067\u56DE\u6587\u306E\u6574\u6570\
  \u5217\u3092\u6700\u5C11\u56DE\u6570\u3067\u4F5C\u308B"
---

正整数列の隣り合う二要素をその和に置き換えられる。回文列にする最少回数と、最後に一つにする各ブロックの位置を求める。

## API

`eez::daily::adjacent_sum_palindrome_merges(a)`

最少縮約回数と左から並べたブロックの右端。 0 や負の値は `invalid_argument`。空列なら 0 回・空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentSumPalindromeMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_sum_palindrome_merges({1,4,5,1}); assert(p.merges==1);
}
~~~

## 成立する理由

外側で和が一致する最初の二ブロックを確定する。正数なので、不一致なら和が小さい側は少なくとももう一要素を含める必要がある。最初の一致を見送った解でも、その左右端からこの等和部分を同時に切り出せば残りも等しく、ブロック数は減らない。よって確定を繰り返すと最大個数の回文分割が得られる。

**関連問題：** [LC2422](https://leetcode.com/problems/merge-operations-to-turn-array-into-a-palindrome/)
