---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayPalindromeRepairTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayPalindromeRepairTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarrayPalindromeRepairTotal.hpp\"\n  \
    \           // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayPalindromeRepairTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayPalindromeRepairTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t subarray_palindrome_repair_total(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ > 3000000) {\n    throw std::length_error(\"answer bound exceeded\");\n  }\n\
    \  int n = static_cast<int>(a.size());\n  std::map<int, std::vector<int>> pos;\n\
    \  std::int64_t total = 0;\n  for (int j = 0; j < n; ++j) {\n    auto k = std::int64_t(std::min(j,\
    \ n - j));\n    total += k * (k + 1) / 2 + (j - k) * (n - j);\n    pos[a[j]].push_back(j);\n\
    \  }\n  for (const auto &e : pos) {\n    const auto &v = e.second;\n    int q\
    \ = static_cast<int>(v.size());\n    std::vector<std::int64_t> pref(q + 1);\n\
    \    for (int i = 0; i < q; ++i) {\n      pref[i + 1] = pref[i] + v[i] + 1;\n\
    \    }\n    for (int i = 0; i < static_cast<int>(v.size()); ++i) {\n      int\
    \ room = n - v[i];\n      while (q > 0 && v[q - 1] + 1 > room) {\n        --q;\n\
    \      }\n      int t = std::min(i, q);\n      total -= pref[t] + std::int64_t(i\
    \ - t) * room;\n    }\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayPalindromeRepairTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayPalindromeRepairTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t subarray_palindrome_repair_total(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ > 3000000) {\n    throw std::length_error(\"answer bound exceeded\");\n  }\n\
    \  int n = static_cast<int>(a.size());\n  std::map<int, std::vector<int>> pos;\n\
    \  std::int64_t total = 0;\n  for (int j = 0; j < n; ++j) {\n    auto k = std::int64_t(std::min(j,\
    \ n - j));\n    total += k * (k + 1) / 2 + (j - k) * (n - j);\n    pos[a[j]].push_back(j);\n\
    \  }\n  for (const auto &e : pos) {\n    const auto &v = e.second;\n    int q\
    \ = static_cast<int>(v.size());\n    std::vector<std::int64_t> pref(q + 1);\n\
    \    for (int i = 0; i < q; ++i) {\n      pref[i + 1] = pref[i] + v[i] + 1;\n\
    \    }\n    for (int i = 0; i < static_cast<int>(v.size()); ++i) {\n      int\
    \ room = n - v[i];\n      while (q > 0 && v[q - 1] + 1 > room) {\n        --q;\n\
    \      }\n      int t = std::min(i, q);\n      total -= pref[t] + std::int64_t(i\
    \ - t) * room;\n    }\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayPalindromeRepairTotal.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayPalindromeRepairTotal.hpp
layout: document
title: "\u5168\u3066\u306E\u90E8\u5206\u533A\u9593\u306E\u56DE\u6587\u5316\u306B\u5FC5\
  \u8981\u306A\u4E00\u70B9\u7F6E\u63DB\u6570\u306E\u7DCF\u548C"
---

各連続部分列について、一点の値を自由に置き換えて回文にする最少手数を求め、その全区間での総和を返す。区間同士の変更は独立とする。

## API

`eez::daily::subarray_palindrome_repair_total(a)`

全ての非空部分列の修正回数の総和。 符号付き・重複値を許す。64-bit 合計の保証のため $N\le3\cdot10^6$、超過は `length_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる値が $D$ 種類のとき時間 $O(N\log(D+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayPalindromeRepairTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_palindrome_repair_total({1,2,1})==2);
}
~~~

## 成立する理由

異なる位置 $i<j$ を対称位置にする区間は $\min(i+1,N-j)$ 個ある。全対の寄与を足し、同値対だけ引けばよい。同じ値の出現位置を左から走査すると境界 $N-j$ は単調に小さくなる。出現位置の累積和を使えば同値対の寄与もグループごとに線形で合計できる。

**関連問題：** [ABC290E](https://atcoder.jp/contests/abc290/tasks/abc290_e)
