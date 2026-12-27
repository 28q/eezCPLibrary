---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedNeighborValueWalks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedNeighborValueWalks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SeparatedNeighborValueWalks.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedNeighborValueWalks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedNeighborValueWalks.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> separated_neighbor_value_walks(int length, int values,\
    \ int gap,\n                                                       int mod = 998244353)\
    \ {\n  if (mod <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\"\
    );\n  }\n  if (length <= 0 || values < 0 || gap < 0) {\n    throw std::invalid_argument(\"\
    invalid dimensions\");\n  }\n  if (values > std::numeric_limits<int>::max() /\
    \ 2) {\n    throw std::length_error(\"too many values\");\n  }\n  if (!values)\
    \ {\n    return {};\n  }\n  using I = std::int64_t;\n  std::vector<int> dp(values,\
    \ 1 % mod), p(values + 1);\n  for (int k = 1; k < length; ++k) {\n    for (int\
    \ i = 0; i < values; ++i) {\n      p[i + 1] = int((I(p[i]) + dp[i]) % mod);\n\
    \    }\n    for (int i = 0; i < values; ++i) {\n      I x = p[values];\n     \
    \ if (gap) {\n        int lo = int(std::max<I>(0, I(i) - gap + 1)), hi = int(std::min<I>(values,\
    \ I(i) + gap));\n        x += I(p[lo]) - p[hi];\n      }\n      dp[i] = int((x\
    \ + mod) % mod);\n    }\n  }\n  return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedNeighborValueWalks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedNeighborValueWalks.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u5024\u304C\u4E00\u5B9A\u8DDD\u96E2\u4EE5\u4E0A\u96E2\
  \u308C\u308B\u5217\u3092\u672B\u5C3E\u5024\u5225\u306B\u6570\u3048\u308B"
---

値域 $1$ から $M$、列長 $N$、最小間隔 $K$ が与えられる。連続する二要素の差の絶対値が $K$ 以上となる全列を、末尾値別に数える。

## API

`eez::daily::separated_neighbor_value_walks(length,values,gap,mod)`

値 $1$ から $M$ に対応する長さ $M$ の個数配列を、正の法で返す。 長さは 1 以上、値域サイズと最小間隔は非負 int。$K=0$ のとき同じ値を続けてもよい。

**計算量：** $O(NM)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedNeighborValueWalks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((separated_neighbor_value_walks(2,3,2,100)==std::vector<int>{1,0,1}));
}
~~~

## 成立する理由

次の末尾 $x$ に接続できる前の値は、$x-K$ 以下と $x+K$ 以上の二範囲。行ごとに累積和を取って各範囲を一度で足す。間隔がゼロなら全域一回だけを使う。

**関連問題：** [ABC253E](https://atcoder.jp/contests/abc253/tasks/abc253_e)
