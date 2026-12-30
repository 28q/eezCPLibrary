---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HalfSubtractArrayBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfSubtractArrayBudget.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HalfSubtractArrayBudget.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfSubtractArrayBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HalfSubtractArrayBudget.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t half_subtract_array_budget(const std::vector<int> &a, int\
    \ k, int halves,\n                                               int subs) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0 ||\
    \ halves < 0 || subs < 0) {\n    throw std::invalid_argument(\"negative parameter\"\
    );\n  }\n  int n = int(a.size()), H = std::min(n, halves), S = std::min(n, subs);\n\
    \  using I = std::int64_t;\n  std::vector<std::vector<I>> dp(H + 1, std::vector<I>(S\
    \ + 1));\n  I total = 0;\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative element\");\n    }\n    total += x;\n    int removed = x / 2, both =\
    \ -1;\n    if (x >= k) {\n      both = k + (x - k) / 2;\n      if (x - removed\
    \ >= k) {\n        both = std::max(both, removed + k);\n      }\n    }\n    for\
    \ (int i = H; i >= 0; --i) {\n      for (int j = S; j >= 0; --j) {\n        I\
    \ z = dp[i][j];\n        if (i) {\n          z = std::max(z, dp[i - 1][j] + removed);\n\
    \        }\n        if (j && x >= k) {\n          z = std::max(z, dp[i][j - 1]\
    \ + k);\n        }\n        if (i && j && both >= 0) {\n          z = std::max(z,\
    \ dp[i - 1][j - 1] + both);\n        }\n        dp[i][j] = z;\n      }\n    }\n\
    \  }\n  return total - dp[H][S];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HalfSubtractArrayBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HalfSubtractArrayBudget.hpp
layout: document
title: "\u5207\u308A\u4E0A\u3052\u534A\u6E1B\u30FB\u6761\u4EF6\u4ED8\u304D\u5B9A\u6570\
  \u6E1B\u7B97\u306E\u56DE\u6570\u5236\u7D04\u4ED8\u304D\u6700\u5C0F\u914D\u5217\u548C"
---

非負整数列 $A$ と非負整数 $K,H,S$ に対し、各 $A_i$ を $\lceil A_i/2\rceil$ にする操作を全体で高々 $H$ 回、$A_i\ge K$ のとき $A_i-K$ にする操作を高々 $S$ 回行う。各要素には各種類を高々1回適用でき、順序は自由。最終的な $\sum_i A_i$ の最小値を求める。

関連する一般版: [半減・定数減算の回数制約付き最小和](OrderedDualDiscounts.hpp.html)。

## API

`eez::daily::half_subtract_array_budget(a,k,halves,subs)`

操作後の最小総和を int64_t で返す。両方使える項では順序も選ぶ。 要素・定数・操作予算は非負 int。予算は $N$ に丸めてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(H+1)(S+1))$ 時間、$O((H+1)(S+1))$ 空間。$H,S$ は二つの予算。

## 使用例

~~~cpp
#include "daily/algorithm/HalfSubtractArrayBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(half_subtract_array_budget({2,8,3,19,3},3,1,1)==23);
}
~~~

## 成立する理由

各項の操作は他項に影響しない。未使用・片方・両方の最良削減量を計算し、二つの回数予算に対するナップサック DP で合計削減量を最大化する。

**関連問題：** [LC3366](https://leetcode.com/problems/minimum-array-sum/)
