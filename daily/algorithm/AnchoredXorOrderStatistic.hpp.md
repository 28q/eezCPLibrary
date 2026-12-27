---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredXorOrderStatistic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredXorOrderStatistic.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AnchoredXorOrderStatistic.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredXorOrderStatistic.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredXorOrderStatistic.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<std::uint32_t, Cell>\nanchored_xor_order_statistic(const\
    \ std::vector<std::vector<std::uint32_t>> &a, std::size_t k) {\n  auto [h, w]\
    \ = detail::shape(a);\n  if (k < 1 || k > std::size_t(h * w)) {\n    throw std::out_of_range(\"\
    rank\");\n  }\n  using U = std::uint32_t;\n  std::vector<U> v(h * w), col(w);\n\
    \  for (int r = 0; r < h; ++r) {\n    U row = 0;\n    for (int c = 0; c < w; ++c)\
    \ {\n      row ^= a[r][c];\n      col[c] ^= row;\n      v[r * w + c] = col[c];\n\
    \    }\n  }\n  U mask = 0, value = 0;\n  for (int bit = 31; bit >= 0; --bit) {\n\
    \    U flag = U{1} << bit;\n    std::size_t ones = 0;\n    for (U x : v) {\n \
    \     if ((x & mask) == value && (x & flag)) {\n        ++ones;\n      }\n   \
    \ }\n    if (ones >= k) {\n      value |= flag;\n    } else {\n      k -= ones;\n\
    \    }\n    mask |= flag;\n  }\n  int i = std::find(v.begin(), v.end(), value)\
    \ - v.begin();\n  return {value, Cell{i / w, i % w}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AnchoredXorOrderStatistic.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AnchoredXorOrderStatistic.hpp
layout: document
title: "\u5DE6\u4E0A\u3092\u5171\u6709\u3059\u308B\u5168\u77E9\u5F62\u306EXOR\u5024\
  \u304B\u3089\u7B2CK\u4F4D\u3068\u5EA7\u6A19\u3092\u6C42\u3081\u308B"
---

符号なし32ビット盤について、左上から各セルまでの矩形に含まれる全要素のXORを列挙したときの、大きい方からK番目とその終端を一つ求める。同値も別セルとして数える。

## API

`anchored_xor_order_statistic(values,k)`。K は1始まり、比較は符号なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AnchoredXorOrderStatistic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<std::uint32_t>> a{{5,2},{1,6}}; auto p=anchored_xor_order_statistic(a,2); assert(p.first==5 && (p.second==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

行の接頭XORと直上までの矩形XORから各候補を作る。上位ビットから既に選んだ接頭部に従う候補の1の個数を数える。Kがその個数を超えるときは0を取り、その個数をKから引く。

## 計算量・制約

32ビット固定で時間 $O(HW)$、空間 $O(HW)$。
