---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_52.cpp
    title: tests/sequence_transforms/range2_52.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingResidueChangeWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingResidueChangeWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NondecreasingResidueChangeWords.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingResidueChangeWords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingResidueChangeWords.hpp.html\n\
    #pragma once\n#include \"../math/ModInt.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline int nondecreasing_residue_change_words(int\
    \ n, int upper) {\n  constexpr int mod = 998244353;\n  using M = ModInt<mod>;\n\
    \  if (n < 1 || upper < 0) {\n    throw std::invalid_argument(\"invalid length\
    \ or cap\");\n  }\n  if (n == 1) {\n    return int(M(std::int64_t(upper) + 1).value());\n\
    \  }\n  int d = n - 1;\n  if (d > upper) {\n    return 0;\n  }\n  int maxbin =\
    \ int(std::int64_t(d) + (upper - d) / 3);\n  if (maxbin >= mod) {\n    throw std::length_error(\"\
    factorial bound reaches modulus\");\n  }\n  std::vector<M> fact(maxbin + 1, 1),\
    \ inv(maxbin + 1);\n  for (int i = 1; i <= maxbin; ++i) {\n    fact[i] = fact[i\
    \ - 1] * M(i);\n  }\n  inv[maxbin] = fact[maxbin].inv();\n  for (int i = maxbin;\
    \ i >= 1; --i) {\n    inv[i - 1] = inv[i] * M(i);\n  }\n  auto choose = [&](int\
    \ a, int b) { return b < 0 || b > a ? M(0) : fact[a] * inv[b] * inv[a - b]; };\n\
    \  M total = 0;\n  for (int h = 0; h <= std::min(d, upper - d); ++h) {\n    int\
    \ rem = upper - d - h, t = rem / 3;\n    M ways = M(std::int64_t(rem) + 1) * choose(t\
    \ + d, d) - M(3) * M(d) * choose(t + d, d + 1);\n    total += choose(d, h) * ways;\n\
    \  }\n  return int(total.value());\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/NondecreasingResidueChangeWords.hpp
  requiredBy:
  - tests/sequence_transforms/range2_52.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NondecreasingResidueChangeWords.hpp
layout: document
title: "\u96A3\u63A5\u5270\u4F59\u304C\u7570\u306A\u308B\u975E\u6E1B\u5C11\u6574\u6570\
  \u5217\u306E\u500B\u6570\u3092\u6C42\u3081\u308B"
---

$0$ 以上 $M$ 以下の非減少整数列のうち、隣接する二項が 3 を法として異なる長さ $N$ のものを数える。

## API

`eez::daily::nondecreasing_residue_change_words(n,upper)`

個数を法 998244353 で返す。開始値と終了値はそれぞれ範囲内で自由。 $N\ge1, M\ge0$。$1<N\le M+1$ では $N-1+\lfloor(M-N+1)/3\rfloor<998244353$。

**計算量：** 法を $p$ として $O(N+M+\log p)$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingResidueChangeWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nondecreasing_residue_change_words(2,2)==3);
}
~~~

## 成立する理由

差は 3u+1 または 3u+2 と表せる。後者の個数 h を固定して配置を選び、残った余裕を各差と両端に配る。二項係数の累積和とその一次モーメントにより各 h の寄与を定数時間で足せる。

**関連問題：** [ABC276G](https://atcoder.jp/contests/abc276/tasks/abc276_g)
