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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SameCostEndPairRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameCostEndPairRemoval.hpp
  bundledCode: "#line 2 \"daily/algorithm/SameCostEndPairRemoval.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameCostEndPairRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameCostEndPairRemoval.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int same_cost_end_pair_removal(const std::vector<int> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (n < 2) {\n    return 0;\n  }\n  auto sum = [&](int i, int j) { return std::int64_t(a[i])\
    \ + a[j]; };\n  int best = 0;\n  for (auto t : std::array<std::int64_t, 3>{sum(0,\
    \ 1), sum(0, n - 1), sum(n - 2, n - 1)}) {\n    std::vector<int> d(n + 1);\n \
    \   for (int len = 2 + n % 2; len <= n; len += 2) {\n      for (int l = 0; l +\
    \ len <= n; ++l) {\n        int r = l + len - 1, v = 0;\n        if (sum(l, l\
    \ + 1) == t) {\n          v = std::max(v, 1 + d[l + 2]);\n        }\n        if\
    \ (sum(l, r) == t) {\n          v = std::max(v, 1 + d[l + 1]);\n        }\n  \
    \      if (sum(r - 1, r) == t) {\n          v = std::max(v, 1 + d[l]);\n     \
    \   }\n        d[l] = v;\n      }\n    }\n    best = std::max(best, d[0]);\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameCostEndPairRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameCostEndPairRemoval.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline int same_cost_end_pair_removal(const std::vector<int> &a) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  if (n < 2) {\n    return 0;\n  }\n  auto sum = [&](int i, int j) { return std::int64_t(a[i])\
    \ + a[j]; };\n  int best = 0;\n  for (auto t : std::array<std::int64_t, 3>{sum(0,\
    \ 1), sum(0, n - 1), sum(n - 2, n - 1)}) {\n    std::vector<int> d(n + 1);\n \
    \   for (int len = 2 + n % 2; len <= n; len += 2) {\n      for (int l = 0; l +\
    \ len <= n; ++l) {\n        int r = l + len - 1, v = 0;\n        if (sum(l, l\
    \ + 1) == t) {\n          v = std::max(v, 1 + d[l + 2]);\n        }\n        if\
    \ (sum(l, r) == t) {\n          v = std::max(v, 1 + d[l + 1]);\n        }\n  \
    \      if (sum(r - 1, r) == t) {\n          v = std::max(v, 1 + d[l]);\n     \
    \   }\n        d[l] = v;\n      }\n    }\n    best = std::max(best, d[0]);\n \
    \ }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SameCostEndPairRemoval.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SameCostEndPairRemoval.hpp
layout: document
title: "\u5217\u306E\u7AEF\u304B\u3089\u540C\u3058\u548C\u306B\u306A\u308B\u4E8C\u500B\
  \u305A\u3064\u3092\u3067\u304D\u308B\u3060\u3051\u591A\u304F\u6D88\u3059"
---

先頭二個・末尾二個・各端一個のいずれかを消去できる。毎回消す二数の和が同じになる手順の最大回数を求める。

## API

`eez::daily::same_cost_end_pair_removal(a)`

最大手数。二個未満なら 0。 要素の符号は任意。和は 64 bit で比較する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、補助領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SameCostEndPairRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(same_cost_end_pair_removal({3,2,1,2,3,4})==3);
}
~~~

## 成立する理由

使える和は最初に消す三通りのいずれかで決まる。和を固定し、残っている元の区間の左右端から合法な二個を消して得られる最良値を計算する。長さが 2 小さい区間の層だけを持てばよい。

**関連問題：** [LC3040](https://leetcode.com/problems/maximum-number-of-operations-with-the-same-score-ii/)
