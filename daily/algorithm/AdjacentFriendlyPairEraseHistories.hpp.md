---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_28.cpp
    title: tests/sequence_transforms/range2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int adjacent_friendly_pair_erase_histories(int n,\n   \
    \                                               const std::vector<std::pair<int,\
    \ int>> &pairs,\n                                                  int mod = 998244353)\
    \ {\n  if (mod <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\"\
    );\n  }\n  if (n < 0 || n % 2) {\n    throw std::invalid_argument(\"nonnegative\
    \ even length required\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2)\
    \ {\n    throw std::length_error(\"too many positions\");\n  }\n  using I = std::int64_t;\n\
    \  std::vector<std::vector<char>> ok(n, std::vector<char>(n));\n  for (auto [i,\
    \ j] : pairs) {\n    if (i < 0 || j < 0 || i >= n || j >= n || i == j) {\n   \
    \   throw std::invalid_argument(\"invalid pair\");\n    }\n    if (j < i) {\n\
    \      std::swap(i, j);\n    }\n    ok[i][j] = 1;\n  }\n  std::vector<std::vector<int>>\
    \ choose(n / 2 + 1, std::vector<int>(n / 2 + 1));\n  for (int i = 0; i <= n /\
    \ 2; ++i) {\n    choose[i][0] = 1 % mod;\n    for (int j = 1; j <= i; ++j) {\n\
    \      choose[i][j] = int((I(choose[i - 1][j - 1]) + choose[i - 1][j]) % mod);\n\
    \    }\n  }\n  std::vector<std::vector<int>> dp(n + 1, std::vector<int>(n + 1));\n\
    \  for (int l = 0; l <= n; ++l) {\n    dp[l][l] = 1 % mod;\n  }\n  for (int len\
    \ = 2; len <= n; len += 2) {\n    for (int l = 0; l + len <= n; ++l) {\n     \
    \ int r = l + len;\n      I sum = 0;\n      for (int j = l + 1; j < r; j += 2)\
    \ {\n        if (ok[l][j]) {\n          I v = I(dp[l + 1][j]) * dp[j + 1][r] %\
    \ mod;\n          sum = (sum + v * choose[len / 2][(j - l + 1) / 2]) % mod;\n\
    \        }\n      }\n      dp[l][r] = int(sum);\n    }\n  }\n  return dp[0][n];\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u8A31\u53EF\u30DA\u30A2\u3092\u6D88\u3057\u304D\u308B\
  \u624B\u9806\u6570"
---

列の元の添字に対するペアの許可集合が与えられる。現在隣り合う許可ペアを選び続けて全員を消す手順を、実行順まで区別して数える。

## API

`eez::daily::adjacent_friendly_pair_erase_histories(n,pairs,mod)`

指定した正の法で手順数を返す。空列の空手順も数える。 n は元の人数（偶数）、pairs は相異なる添字の組。左右順は不問で、重複登録しても操作種類は増えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^3+E)$ 時間、$O(N^2)$ 空間（$E$ は登録ペア数）。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adjacent_friendly_pair_erase_histories(4,{ {0,1},{2,3} },100)==2);
}
~~~

## 成立する理由

左端の相手を固定する。間の全員が消えてからそのペアを消す部分手順と、相手より右の独立な部分手順を、各側の順序を保って交ぜる。交ぜ方には二項係数を用い、逆元を使わず Pascal の漸化式で求める。

**関連問題：** [ABC217F](https://atcoder.jp/contests/abc217/tasks/abc217_f)
