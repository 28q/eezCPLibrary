---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedPickResidueMaxima.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedPickResidueMaxima.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedPickResidueMaxima.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedPickResidueMaxima.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedPickResidueMaxima.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::optional<std::int64_t>> fixed_pick_residue_maxima(const\
    \ std::vector<int> &a,\n                                                     \
    \                     int k, int d) {\n  using I = std::int64_t;\n  using O =\
    \ std::optional<I>;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || k > int(a.size()) || d <= 0) {\n    throw std::invalid_argument(\"invalid\
    \ count or modulus\");\n  }\n  std::vector<std::vector<O>> v(k + 1, std::vector<O>(d));\n\
    \  v[0][0] = 0;\n  if (k == 0) {\n    return v[0];\n  }\n  int seen = 0;\n  for\
    \ (int x : a) {\n    int s = int((I(x) % d + d) % d);\n    for (int j = std::min(++seen,\
    \ k); j >= 1; --j) {\n      for (int r = 0; r < d; ++r) {\n        if (v[j - 1][r])\
    \ {\n          auto &z = v[j][int((I(r) + s) % d)];\n          I y = *v[j - 1][r]\
    \ + x;\n          if (!z || y > *z) {\n            z = y;\n          }\n     \
    \   }\n      }\n    }\n  }\n  return v[k];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedPickResidueMaxima.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedPickResidueMaxima.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u9805\u3092\u9078\u3093\u3060\u548C\u306E\u6700\
  \u5927\u5024\u3092\u5270\u4F59\u5225\u306B\u6C42\u3081\u308B"
---

符号付き整数列から添字の異なる $K$ 項を選ぶ。選択和を $D$ で割った各剰余について、達成可能な最大の和を求める。

## API

`eez::daily::fixed_pick_residue_maxima(values,k,d)`

剰余順の optional<int64_t> を返す。不可能な剰余と負の最適値を区別する。 $0\le K\le N,D>0$。$K=0$ では剰余 0 の和 0 だけ達成できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K>0$ で $O(NKD)$ 時間、$O(KD)$ 空間。$K=0$ は $O(D)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedPickResidueMaxima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=fixed_pick_residue_maxima({-1,4,2,3},2,3); assert(a[0]==6 && a[1]==7 && a[2]==5);
}
~~~

## 成立する理由

個数と剰余が同じなら、大きな部分和だけを残しても後の同一選択で大小は逆転しない。個数を降順に更新し同じ項の二重使用を防ぐ。

**関連問題：** [ABC281D](https://atcoder.jp/contests/abc281/tasks/abc281_d)
