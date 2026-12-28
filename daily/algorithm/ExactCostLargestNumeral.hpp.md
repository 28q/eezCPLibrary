---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCostLargestNumeral.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCostLargestNumeral.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactCostLargestNumeral.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCostLargestNumeral.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCostLargestNumeral.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <string>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::string> exact_cost_largest_numeral(const\
    \ std::array<int, 9> &cost,\n                                                \
    \             int budget) {\n  if (budget < 0 || budget >= std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::invalid_argument(\"invalid budget\");\n  }\n  for (int\
    \ x : cost) {\n    if (x < 0) {\n      throw std::invalid_argument(\"cost must\
    \ be positive or zero for unavailable\");\n    }\n  }\n  std::vector<int> dp(budget\
    \ + 1, -1);\n  dp[0] = 0;\n  for (int j = 1; j <= budget; ++j) {\n    for (int\
    \ c : cost) {\n      if (c && j >= c && dp[j - c] >= 0) {\n        dp[j] = std::max(dp[j],\
    \ 1 + dp[j - c]);\n      }\n    }\n  }\n  if (dp[budget] <= 0) {\n    return std::nullopt;\n\
    \  }\n  std::string digits;\n  for (int left = budget; left;) {\n    for (int\
    \ i = 8; i >= 0; --i) {\n      int c = cost[i];\n      if (c && left >= c && dp[left\
    \ - c] == dp[left] - 1) {\n        digits.push_back(char('1' + i));\n        left\
    \ -= c;\n        break;\n      }\n    }\n  }\n  return digits;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactCostLargestNumeral.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactCostLargestNumeral.hpp
layout: document
title: "\u6570\u5B57\u3054\u3068\u306E\u8CBB\u7528\u3092\u3061\u3087\u3046\u3069\u4F7F\
  \u3044\u5207\u308B\u6700\u5927\u306E\u6574\u6570\u3092\u4F5C\u308B"
---

1から9の各数字の費用と使用可能性が与えられる。ちょうど指定予算を使う非空の正整数のうち、最大のものを作る。

## API

`eez::daily::exact_cost_largest_numeral(cost,budget)`

十進の数字列。実現できなければ nullopt。 cost[d−1] が0なら数字 d は不可、正なら何度でも可。負値不可。

**計算量：** 予算 $B$ に対して $O(B)$ 時間・空間（数字9種類）。

## 使用例

~~~cpp
#include "daily/algorithm/ExactCostLargestNumeral.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<int,9> c{}; c[0]=2; c[6]=3; assert(exact_cost_largest_numeral(c,6).value()=="111");
}
~~~

## 成立する理由

費用が正なので予算の小さい順に最大桁数を決められる。同じ桁数の正整数では辞書順が大きい方が大きい。残り予算で必要な桁数を維持できる最大数字を順に採る。

**関連問題：** [ABC118D](https://atcoder.jp/contests/abc118/tasks/abc118_d)
