---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRandomSwapLaw.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRandomSwapLaw.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MarkedRandomSwapLaw.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedRandomSwapLaw.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedRandomSwapLaw.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct MarkedRandomSwapLaw {\n  int same, other, mean;\n};\ninline MarkedRandomSwapLaw\
    \ marked_random_swap_law(int n, int start, std::uint64_t steps) {\n  using I =\
    \ std::int64_t;\n  constexpr int M = 998244353;\n  if (n <= 0 || n % M == 0 ||\
    \ start < 0 || start >= n) {\n    throw std::invalid_argument(\"invalid marker\
    \ domain\");\n  }\n  if (n == 1) {\n    return {1, 0, 0};\n  }\n  auto power =\
    \ [](I x, std::uint64_t e) {\n    I v = 1;\n    for (; e; e /= 2, x = x * x %\
    \ M) {\n      if (e % 2) {\n        v = v * x % M;\n      }\n    }\n    return\
    \ v;\n  };\n  I inv = power(n % M, M - 2), h = power((1 + I(2) * M - 2 * inv)\
    \ % M, steps);\n  I tail = (1 + M - h) % M, other = tail * inv % M,\n    mean\
    \ = (h * start % M + tail * (n - 1) % M * ((M + 1) / 2)) % M;\n  return {int((h\
    \ + other) % M), int(other), int(mean)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MarkedRandomSwapLaw.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MarkedRandomSwapLaw.hpp
layout: document
title: "\u4E00\u69D8\u306A\u4EFB\u610F2\u4F4D\u7F6E\u306E\u4EA4\u63DB\u3092 K \u56DE\
  \u884C\u3063\u305F\u6307\u5B9A\u8981\u7D20\u306E\u4F4D\u7F6E\u5206\u5E03\u30FB\u671F\
  \u5F85\u5024"
---

初期位置を1つ指定する。二つの添字を独立一様に選び、異なれば交換する操作を K 回行う。指定要素の位置分布と期待位置を求める。

## API

`eez::daily::marked_random_swap_law(n,start,steps)`

開始点に残る確率、各指定他点にいる確率、0 始まりの期待位置を法 998244353 上で返す。 $N>0$ が法の倍数でないこと。$K$ は uint64_t。$N=1$ では他点の確率を 0 とする。

**計算量：** $O(\log(K+2))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MarkedRandomSwapLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=marked_random_swap_law(2,0,1); assert(q.same==499122177 && q.other==q.same && q.mean==q.other);
}
~~~

## 成立する理由

一マーカーの交換では、各他点への移動確率が等しい。分布から一様分布を引いた差は一回ごとに $1-2/N$ 倍される。これを二乗法でべき乗すれば、他点を列挙せず全確率と期待値を得られる。

**関連問題：** [ABC360E](https://atcoder.jp/contests/abc360/tasks/abc360_e)
