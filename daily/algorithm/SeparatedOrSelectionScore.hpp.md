---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedOrSelectionScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedOrSelectionScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SeparatedOrSelectionScore.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedOrSelectionScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedOrSelectionScore.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SeparatedOrScore\
    \ {\n  int value, left_or, right_or, split;\n};\ninline SeparatedOrScore separated_or_selection_score(const\
    \ std::vector<int> &a, int k, int bits) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k <= 0 || k > n / 2 || bits < 0 || bits > 10) {\n    throw\
    \ std::invalid_argument(\"invalid OR dimensions\");\n  }\n  int U = 1 << bits;\n\
    \  for (int x : a) {\n    if (x < 0 || x >= U) {\n      throw std::out_of_range(\"\
    value outside bit width\");\n    }\n  }\n  auto boundary = [&](bool rev) {\n \
    \   std::vector<std::vector<bool>> v(k + 1, std::vector<bool>(U));\n    v[0][0]\
    \ = true;\n    std::vector<int> b(U, n + 1);\n    for (int j = 0; j < n; ++j)\
    \ {\n      int x = a[rev ? n - 1 - j : j];\n      for (int c = std::min(k, j +\
    \ 1); c > 0; --c) {\n        for (int s = 0; s < U; ++s) {\n          if (v[c\
    \ - 1][s]) {\n            v[c][s | x] = true;\n          }\n        }\n      }\n\
    \      for (int s = 0; s < U; ++s) {\n        if (v[k][s]) {\n          b[s] =\
    \ std::min(b[s], j + 1);\n        }\n      }\n    }\n    return b;\n  };\n  auto\
    \ l = boundary(false), r = boundary(true);\n  SeparatedOrScore ans{-1, 0, 0, 0};\n\
    \  for (int x = 0; x < U; ++x) {\n    for (int y = 0; y < U; ++y) {\n      if\
    \ (l[x] <= n - r[y] && (x ^ y) > ans.value) {\n        ans = {x ^ y, x, y, l[x]};\n\
    \      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedOrSelectionScore.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedOrSelectionScore.hpp
layout: document
title: "\u524D\u5F8C\u306B K \u9805\u305A\u3064\u53D6\u3063\u305F\u4E8C\u3064\u306E\
  \ OR \u306E XOR \u3092\u6700\u5927\u5316\u3059\u308B"
---

列から $2K$ 個の添字を順に選ぶ。前半 $K$ 個の OR と後半 $K$ 個の OR をそれぞれ作り、その XOR の最大値を求める。

## API

`eez::daily::separated_or_selection_score(values,k,bits)`

最大値、左右の OR、両組を分けられる境界位置を返す。 $1\le K\le N/2$、$0\le B\le10$、値は $[0,2^B)$。初めの組はすべて split より左、後の組は split 以降。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $U=2^B$ として $O(NKU+U^2)$ 時間、$O(KU)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedOrSelectionScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=separated_or_selection_score({4,2,5,6,7},2,3); assert(q.value==2);
}
~~~

## 成立する理由

OR ごとに K 個を選べる最も早い接頭辞長と最も遅い接尾辞開始を独立に計算する。その境界が順序を保つ OR の組だけが両立し、個々の位置で二重の OR 全探索を繰り返す必要はない。

**関連問題：** [LC3287](https://leetcode.com/problems/find-the-maximum-sequence-value-of-array/)
