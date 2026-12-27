---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMedianLattice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMedianLattice.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IntervalMedianLattice.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalMedianLattice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalMedianLattice.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct MedianLattice {\n  std::int64_t first2, last2, step2, count;\n\
    };\ninline MedianLattice interval_median_lattice(const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.empty()) {\n    throw std::invalid_argument(\"empty median\"\
    );\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many intervals\");\n  }\n  std::vector<int>\
    \ l, r;\n  for (auto [u, v] : a) {\n    if (u > v) {\n      throw std::invalid_argument(\"\
    reversed bounds\");\n    }\n    l.push_back(u);\n    r.push_back(v);\n  }\n  std::sort(l.begin(),\
    \ l.end());\n  std::sort(r.begin(), r.end());\n  auto i = (a.size() - 1) / 2,\
    \ j = a.size() / 2;\n  std::int64_t x = std::int64_t(l[i]) + l[j], y = std::int64_t(r[i])\
    \ + r[j], step = i == j ? 2 : 1;\n  return {x, y, step, (y - x) / step + 1};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntervalMedianLattice.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalMedianLattice.hpp
layout: document
title: "\u533A\u9593\u3054\u3068\u306B\u6574\u6570\u3092\u9078\u3093\u3060\u3068\u304D\
  \u306E\u4E2D\u592E\u5024\u306E\u5168\u7BC4\u56F2\u3092\u6C42\u3081\u308B"
---

各位置で固有の閉区間内から整数を一つずつ選ぶ。中央値として取り得る最小値・最大値・異なる値の個数を求める。

## API

`eez::daily::interval_median_lattice(intervals)`

中央値を 2 倍した整数で返す。偶数長では中央二値の平均を用いる。 空列、逆順区間は invalid_argument。結果の first2 と last2 は両端、step2 は隣接値の差、count は格子点数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalMedianLattice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=interval_median_lattice({ {1,2},{2,5} }); assert(q.first2==3 && q.last2==7 && q.count==5);
}
~~~

## 成立する理由

すべて下端を選べば最小、上端を選べば最大。1 座標ずつ 1 増やすと順序統計は単調で、奇数長の中央は高々 1、偶数長の中央二項の和も高々 1 しか変わらない。従って途中に欠ける格子点はない。

**関連問題：** [ABC169E](https://atcoder.jp/contests/abc169/tasks/abc169_e)
