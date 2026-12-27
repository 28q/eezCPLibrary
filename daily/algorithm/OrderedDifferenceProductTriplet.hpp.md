---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDifferenceProductTriplet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDifferenceProductTriplet.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedDifferenceProductTriplet.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDifferenceProductTriplet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDifferenceProductTriplet.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct OrderedDifferenceProduct\
    \ {\n  std::int64_t score;\n  std::array<int, 3> indices;\n};\ninline std::optional<OrderedDifferenceProduct>\n\
    ordered_difference_product_triplet(const std::vector<int> &a) {\n  using I = std::int64_t;\n\
    \  using P = std::pair<int, int>;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ < 3) {\n    return std::nullopt;\n  }\n  int xmin = 0, xmax = 0;\n  I mind =\
    \ 0, maxd = 0;\n  P lo{}, hi{};\n  std::optional<OrderedDifferenceProduct> best;\n\
    \  for (int j = 1; j < int(a.size()); ++j) {\n    if (j >= 2) {\n      auto take\
    \ = [&](I d, P p) {\n        I s = d * a[j];\n        std::array<int, 3> t{p.first,\
    \ p.second, j};\n        if (!best || s > best->score || (s == best->score &&\
    \ t < best->indices)) {\n          best = OrderedDifferenceProduct{s, t};\n  \
    \      }\n      };\n      if (a[j] == 0) {\n        take(0, {0, 1});\n      }\
    \ else if (a[j] > 0) {\n        take(maxd, hi);\n      } else {\n        take(mind,\
    \ lo);\n      }\n    }\n    I low = I(a[xmin]) - a[j], high = I(a[xmax]) - a[j];\n\
    \    P p{xmin, j}, q{xmax, j};\n    if (j == 1 || low < mind || (low == mind &&\
    \ p < lo)) {\n      mind = low;\n      lo = p;\n    }\n    if (j == 1 || high\
    \ > maxd || (high == maxd && q < hi)) {\n      maxd = high;\n      hi = q;\n \
    \   }\n    if (a[j] < a[xmin]) {\n      xmin = j;\n    }\n    if (a[j] > a[xmax])\
    \ {\n      xmax = j;\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedDifferenceProductTriplet.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedDifferenceProductTriplet.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u4E09\u70B9\u3067\u524D\u4E8C\u70B9\u306E\u5DEE\u3068\
  \u672B\u5C3E\u5024\u306E\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列に対して、$i<j<k$ を満たす三点の得点 $(a_i-a_j)a_k$ の最大値と添字を求める。

## API

`eez::daily::ordered_difference_product_triplet(a)`

同点なら辞書順最小の 0 始まり添字を返す。 負の最大値もそのまま返す。三点に満たないときは nullopt。原題の表示値は最大値と 0 の大きい方。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedDifferenceProductTriplet.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_difference_product_triplet({3,-2,-4,5}); assert(q && q->score==35 && q->indices[1]==2);
}
~~~

## 成立する理由

各終端の前で取れる差の最小・最大とその最初の証人を保持する。正の終端は最大差、負なら最小差、0 なら最初の二点を使う。差の更新はそれ以前の値の両極だけで足りる。

**関連問題：** [LC2874](https://leetcode.com/problems/maximum-value-of-an-ordered-triplet-ii/)
