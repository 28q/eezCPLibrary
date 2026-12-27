---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourBlockSumSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBlockSumSpread.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FourBlockSumSpread.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourBlockSumSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourBlockSumSpread.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct FourBlockSpread {\n  std::int64_t\
    \ spread;\n  std::array<int, 3> cuts;\n};\ninline std::optional<FourBlockSpread>\
    \ four_block_sum_spread(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  std::vector<I> p(n + 1);\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"\
    positive elements required\");\n    }\n    p[i + 1] = p[i] + a[i];\n  }\n  if\
    \ (n < 4) {\n    return std::nullopt;\n  }\n  FourBlockSpread best{std::numeric_limits<I>::max(),\
    \ {1, 2, 3}};\n  for (int m = 2; m <= n - 2; ++m) {\n    int i0 = int(std::lower_bound(p.begin()\
    \ + 1, p.begin() + m, (p[m] + 1) / 2) - p.begin());\n    int j0 =\n        int(std::lower_bound(p.begin()\
    \ + m + 1, p.begin() + n, (p[m] + p[n] + 1) / 2) - p.begin());\n    for (int i\
    \ : {i0 - 1, i0}) {\n      for (int j : {j0 - 1, j0}) {\n        if (0 < i &&\
    \ i < m && m < j && j < n) {\n          std::array<I, 4> s{p[i], p[m] - p[i],\
    \ p[j] - p[m], p[n] - p[j]};\n          auto [lo, hi] = std::minmax_element(s.begin(),\
    \ s.end());\n          if (*hi - *lo < best.spread) {\n            best = {*hi\
    \ - *lo, {i, m, j}};\n          }\n        }\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FourBlockSumSpread.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourBlockSumSpread.hpp
layout: document
title: "\u56DB\u3064\u306E\u533A\u9593\u548C\u306E\u6700\u5927\u5024\u3068\u6700\u5C0F\
  \u5024\u306E\u5DEE\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

正整数列を四つの空でない連続区間に切る。四つの区間和の最大値と最小値の差が最小になる三つの切断位置を求める。

## API

`eez::daily::four_block_sum_spread(a)`

最小差と三つの切断端を返す。四区間を作れなければ nullopt。 値は正の int。切断端は半開区間を区切る添字。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FourBlockSumSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=four_block_sum_spread({2,1,3,3,3}); assert(q && q->spread==0);
}
~~~

## 成立する理由

真ん中の境界を固定すると、左二つの和を互いに近づけても全体の最小は下がらず、最大は上がらない。右二つも独立に同じことがいえる。累積和の単調性から、各半分で中央の和に最も近い二候補だけを比べればよい。

**関連問題：** [ABC102D](https://atcoder.jp/contests/abc102/tasks/arc100_b)
