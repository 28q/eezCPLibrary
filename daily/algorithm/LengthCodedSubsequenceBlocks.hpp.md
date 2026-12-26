---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCodedSubsequenceBlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCodedSubsequenceBlocks.hpp
  bundledCode: "#line 2 \"daily/algorithm/LengthCodedSubsequenceBlocks.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCodedSubsequenceBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCodedSubsequenceBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ length_coded_best(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> dp(n + 1), stride(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    dp[i] = dp[i + 1];\n    if (a[i] > 0 && a[i] <= n - i - 1)\
    \ {\n      int k = a[i] + 1;\n      if (k + dp[i + k] >= dp[i]) {\n        dp[i]\
    \ = k + dp[i + k];\n        stride[i] = k;\n      }\n    }\n  }\n  std::vector<int>\
    \ ix;\n  for (int i = 0; i < n;) {\n    if (!stride[i]) {\n      ++i;\n      continue;\n\
    \    }\n    int end = i + stride[i];\n    while (i < end) {\n      ix.push_back(i++);\n\
    \    }\n  }\n  return ix;\n}\ninline int length_coded_count(const std::vector<int>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = (int)a.size(), b = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] > 0\
    \ && a[i] <= n - 1 - i) {\n      b = std::max(b, a[i]);\n    }\n  }\n  std::vector<int>\
    \ dp(b + 1);\n  dp[0] = 1 % mod;\n  for (int i = n; i-- > 0;) {\n    int head\
    \ = dp[0];\n    if (a[i] > 0 && a[i] <= std::min(b, n - i - 1)) {\n      head\
    \ = (int)((std::int64_t(head) + dp[a[i]]) % mod);\n    }\n    for (int k = std::min(b,\
    \ n - i); k > 0; --k) {\n      dp[k] = (int)((std::int64_t(dp[k]) + dp[k - 1])\
    \ % mod);\n    }\n    dp[0] = head;\n  }\n  return dp[0] ? dp[0] - 1 : mod - 1;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCodedSubsequenceBlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCodedSubsequenceBlocks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ length_coded_best(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> dp(n + 1), stride(n);\n  for (int i = n;\
    \ i-- > 0;) {\n    dp[i] = dp[i + 1];\n    if (a[i] > 0 && a[i] <= n - i - 1)\
    \ {\n      int k = a[i] + 1;\n      if (k + dp[i + k] >= dp[i]) {\n        dp[i]\
    \ = k + dp[i + k];\n        stride[i] = k;\n      }\n    }\n  }\n  std::vector<int>\
    \ ix;\n  for (int i = 0; i < n;) {\n    if (!stride[i]) {\n      ++i;\n      continue;\n\
    \    }\n    int end = i + stride[i];\n    while (i < end) {\n      ix.push_back(i++);\n\
    \    }\n  }\n  return ix;\n}\ninline int length_coded_count(const std::vector<int>\
    \ &a, int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = (int)a.size(), b = 0;\n  for (int i = 0; i < n; ++i) {\n    if (a[i] > 0\
    \ && a[i] <= n - 1 - i) {\n      b = std::max(b, a[i]);\n    }\n  }\n  std::vector<int>\
    \ dp(b + 1);\n  dp[0] = 1 % mod;\n  for (int i = n; i-- > 0;) {\n    int head\
    \ = dp[0];\n    if (a[i] > 0 && a[i] <= std::min(b, n - i - 1)) {\n      head\
    \ = (int)((std::int64_t(head) + dp[a[i]]) % mod);\n    }\n    for (int k = std::min(b,\
    \ n - i); k > 0; --k) {\n      dp[k] = (int)((std::int64_t(dp[k]) + dp[k - 1])\
    \ % mod);\n    }\n    dp[0] = head;\n  }\n  return dp[0] ? dp[0] - 1 : mod - 1;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LengthCodedSubsequenceBlocks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LengthCodedSubsequenceBlocks.hpp
layout: document
title: "\u5148\u982D\u306B\u9577\u3055\u3092\u66F8\u3044\u305F\u30D6\u30ED\u30C3\u30AF\
  \u5217\u3078\u524A\u9664\u3057\u5168\u90E8\u5206\u5217\u3082\u6570\u3048\u308B"
---

整数列から要素を削り、正の値 $k$ の直後にデータがちょうど $k$ 個続くブロックを連結する。最少削除でできる列と、成立する非空部分列の個数を求める。

## API

`eez::daily::length_coded_best(a); length_coded_count(a,mod)`

最少削除の保持添字と、別APIによる有効な添字部分列の総数。 負数と零はデータには使えるがブロックの先頭にはできない。最少削除では空列も可、数え上げでは空列を除外。法は正。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最長復元は $O(N)$。数え上げは $O(N(B+1))$ 時間・$O(B+1)$ 空間（$B$ は後続個数内に収まる最大の見出し値）。

## 使用例

~~~cpp
#include "daily/algorithm/LengthCodedSubsequenceBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=length_coded_best({2,9,8,1,7}); assert(a.size()==5 && length_coded_count({1,4,5},12)==2);
}
~~~

## 成立する理由

見出しを残すとき最適化では直後の必要個数をすぐ採れば、その後の候補を減らさない。数え上げでは逆順に、先に無条件であと何点取ってから完全なブロック列を作るかを状態にする。

**関連問題：** [CF1881E](https://codeforces.com/contest/1881/problem/E)
