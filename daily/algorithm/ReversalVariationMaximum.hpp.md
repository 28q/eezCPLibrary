---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_46.cpp
    title: tests/sequence_transforms/range2_46.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReversalVariationMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversalVariationMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ReversalVariationMaximum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversalVariationMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReversalVariationMaximum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ReversalVariationPlan {\n  std::int64_t\
    \ variation;\n  int l, r;\n};\ninline ReversalVariationPlan reversal_variation_maximum(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  auto absdiff = [](I x, I y) { return x > y ? x - y : y - x;\
    \ };\n  I base = 0;\n  for (int j = 1; j < n; ++j) {\n    base += absdiff(a[j\
    \ - 1], a[j]);\n  }\n  ReversalVariationPlan best{base, 0, 0};\n  auto take =\
    \ [&](I gain, int l, int r) {\n    I v = base + gain;\n    if (v > best.variation\
    \ ||\n        (v == best.variation && std::pair{l, r} < std::pair{best.l, best.r}))\
    \ {\n      best = {v, l, r};\n    }\n  };\n  std::array<I, 4> mx{};\n  std::array<int,\
    \ 4> at{};\n  for (int j = 0; j + 1 < n; ++j) {\n    I c = a[j], d = a[j + 1],\
    \ e = absdiff(c, d);\n    take(absdiff(a.front(), d) - e, 0, j + 1);\n    take(absdiff(c,\
    \ a.back()) - e, j + 1, n);\n    for (int b = 0; b < 4; ++b) {\n      I s = (b\
    \ & 1) ? 1 : -1, t = (b & 2) ? 1 : -1;\n      if (j) {\n        take(mx[b] - s\
    \ * c - t * d - e, at[b] + 1, j + 1);\n      }\n      I key = s * c + t * d -\
    \ e;\n      if (!j || key > mx[b]) {\n        mx[b] = key;\n        at[b] = j;\n\
    \      }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReversalVariationMaximum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReversalVariationMaximum.hpp
layout: document
title: "\u533A\u9593\u53CD\u8EE2\u4E00\u56DE\u3067\u96A3\u63A5\u7D76\u5BFE\u5DEE\u306E\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列の一つの連続区間を逆順にするか、そのままにする。変更後の隣接要素の差の絶対値の総和を最大化する。

## API

`eez::daily::reversal_variation_maximum(a)`

最大の総和と反転する半開区間を返す。同点は (l,r) が辞書順で最小のもの。 何も変えなくてよいときは空区間 [0,0)。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/ReversalVariationMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=reversal_variation_maximum({2,3,1,5,4}); assert(q.variation==10);
}
~~~

## 成立する理由

反転の内側の辺は向きが変わっても重みが同じ。両境界の古い辺を $(a,b),(c,d)$ とすると、新コストは $|a-c|+|b-d|$。二つの符号を固定した四通りごとに左辺側の最大寄与を保持し、片端だけの反転も調べる。

**関連問題：** [LC1330](https://leetcode.com/problems/reverse-subarray-to-maximize-array-value/)
