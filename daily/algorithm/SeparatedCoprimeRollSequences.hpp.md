---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCoprimeRollSequences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCoprimeRollSequences.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SeparatedCoprimeRollSequences.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCoprimeRollSequences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCoprimeRollSequences.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int separated_coprime_roll_sequences(int n) {\n  if (n\
    \ < 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (!n)\
    \ {\n    return 1;\n  }\n  constexpr int M = 1000000007;\n  using A = std::array<std::array<int,\
    \ 7>, 7>;\n  A dp{};\n  for (int f = 1; f <= 6; ++f) {\n    dp[0][f] = 1;\n  }\n\
    \  for (int i = 1; i < n; ++i) {\n    A next{};\n    for (int x = 0; x <= 6; ++x)\
    \ {\n      for (int y = 1; y <= 6; ++y) {\n        for (int z = 1; z <= 6; ++z)\
    \ {\n          if (z != x && z != y && std::gcd(y, z) == 1) {\n            auto\
    \ &v = next[y][z];\n            v += dp[x][y];\n            if (v >= M) {\n  \
    \            v -= M;\n            }\n          }\n        }\n      }\n    }\n\
    \    dp = next;\n  }\n  int ans = 0;\n  for (auto row : dp) {\n    for (int v\
    \ : row) {\n      ans += v;\n      if (ans >= M) {\n        ans -= M;\n      }\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedCoprimeRollSequences.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedCoprimeRollSequences.hpp
layout: document
title: "\u96A3\u63A5\u304C\u4E92\u3044\u306B\u7D20\u3067\u8FD1\u63A5\u518D\u4F7F\u7528\
  \u3057\u306A\u3044\u51FA\u76EE\u5217\u3092\u6570\u3048\u308B"
---

長さ $N$ の6面出目列で、隣接二項は互いに素、等しい出目の間隔は3以上となるものを数える。

## API

`eez::daily::separated_coprime_roll_sequences(n)`

結果は 1000000007 で割った余り。 $N\ge0$。空列は1通り。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedCoprimeRollSequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(separated_coprime_roll_sequences(4)==184);
}
~~~

## 成立する理由

直近2個を保持すれば次に使える出目が決まる。初手だけ番兵を置き、全末尾状態の個数を加算する。

**関連問題：** [LC2318](https://leetcode.com/problems/number-of-distinct-roll-sequences/)
