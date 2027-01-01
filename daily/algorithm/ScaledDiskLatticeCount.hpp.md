---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScaledDiskLatticeCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScaledDiskLatticeCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScaledDiskLatticeCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ScaledDiskLatticeCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScaledDiskLatticeCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t scaled_disk_lattice_count(int x, int y, int radius,\
    \ int scale,\n                                               std::size_t cap =\
    \ 2000000) {\n  using I = std::int64_t;\n  if (scale <= 0 || radius < 0 || radius\
    \ > 1000000000 || std::abs(I(x)) > 1000000000 ||\n      std::abs(I(y)) > 1000000000)\
    \ {\n    throw std::invalid_argument(\"disk\");\n  }\n  auto floor = [&](I v)\
    \ { return v / scale - (v % scale < 0); };\n  auto ceil = [&](I v) { return -floor(-v);\
    \ };\n  I lo = ceil(I(x) - radius), hi = floor(I(x) + radius);\n  if (hi >= lo\
    \ && std::uint64_t(hi - lo + 1) > cap) {\n    throw std::length_error(\"disk columns\"\
    );\n  }\n  std::uint64_t ans = 0;\n  for (I i = lo; i <= hi; ++i) {\n    I dx\
    \ = i * scale - x, z = I(radius) * radius - dx * dx, l = 0, r = I(radius) + 1;\n\
    \    while (r - l > 1) {\n      I m = (l + r) / 2;\n      if (m * m <= z) {\n\
    \        l = m;\n      } else {\n        r = m;\n      }\n    }\n    I count =\
    \ floor(I(y) + l) - ceil(I(y) - l) + 1;\n    ans += std::uint64_t(count);\n  }\n\
    \  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScaledDiskLatticeCount.hpp
  requiredBy:
  - tests/sequence_grid2_38.cpp
  - tests/sequence_grid2_38_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScaledDiskLatticeCount.hpp
layout: document
title: "\u56FA\u5B9A\u5C0F\u6570\u3067\u4E0E\u3048\u305F\u5186\u76E4\u5185\u306E\u6574\
  \u6570\u683C\u5B50\u70B9\u3092\u4E38\u3081\u305A\u6570\u3048\u308B"
---

中心・半径を共通分母Sの整数分子で与えた閉円盤について、内部または円周上にある整数座標点の数を求める。

## API

`scaled_disk_lattice_count(x,y,r,scale,column_limit=2000000)`。分子の絶対値は10⁹以下、scale>0。半径0も可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScaledDiskLatticeCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(scaled_disk_lattice_count(5,5,8,10)==4);
}
~~~
{% endraw %}

## 正当性

各整数x列について横の変位の二乗を半径二乗から引く。残差の切捨て整数平方根が中心から上下へ伸びる分子の上限なので、負座標にも対応する切上げ・切捨て除算で縦の整数座標の本数が正確に決まる。

## 計算量・制約

円に届く整数列数を $C$、半径分子を $R$ として時間 $O(C\log(R+2))$、空間 $O(1)$。
