---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TopRhombusBorders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopRhombusBorders.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TopRhombusBorders.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TopRhombusBorders.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopRhombusBorders.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\ninline std::vector<std::int64_t> top_rhombus_borders(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  using V = std::vector<std::vector<std::int64_t>>;\n\
    \  V plus(h + 1, std::vector<std::int64_t>(w + 1)), minus = plus;\n  for (int\
    \ r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      plus[r + 1][c\
    \ + 1] = plus[r][c] + a[r][c];\n      minus[r + 1][c] = minus[r][c + 1] + a[r][c];\n\
    \    }\n  }\n  std::set<std::int64_t> top;\n  auto offer = [&](std::int64_t x)\
    \ {\n    top.insert(x);\n    if (top.size() > 3) {\n      top.erase(top.begin());\n\
    \    }\n  };\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c)\
    \ {\n      offer(a[r][c]);\n      int maxd = std::min({(h - 1 - r) / 2, c, w -\
    \ 1 - c});\n      for (int d = 1; d <= maxd; ++d) {\n        int m = r + d, b\
    \ = m + d, l = c - d, t = c + d;\n        auto p = plus[m + 1][t + 1] - plus[r][c];\n\
    \        auto q = minus[m + 1][l] - minus[r][c + 1];\n        auto s = plus[b\
    \ + 1][c + 1] - plus[m][l];\n        auto z = minus[b + 1][c] - minus[m][t + 1];\n\
    \        offer(p + q + s + z - a[r][c] - a[m][l] - a[m][t] - a[b][c]);\n     \
    \ }\n    }\n  }\n  return {top.rbegin(), top.rend()};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TopRhombusBorders.hpp
  requiredBy:
  - tests/sequence_grid2_14.cpp
  - tests/sequence_grid2_14_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TopRhombusBorders.hpp
layout: document
title: "\u50BE\u304D45\u5EA6\u306E\u83F1\u5F62\u306E\u5468\u308A\u3060\u3051\u3092\
  \u8DB3\u3057\u305F\u7570\u306A\u308B\u4E0A\u4F4D3\u548C"
---

整数盤の中に完全に収まる45度の菱形を全て考える。周上セルの合計値として異なるもののうち大きい順に3つまで求める。半径0の単独セルも認める。

## API

`top_rhombus_borders(a)`。負の値を許す。四頂点を二重に加算しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TopRhombusBorders.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((top_rhombus_borders({{1,2,3},{4,5,6},{7,8,9}})==std::vector<std::int64_t>{20,9,8}));
}
~~~
{% endraw %}

## 正当性

2方向の対角累積和で任意の斜辺の和を定数時間で取得する。菱形の4辺の和から二度含めた4頂点を1回ずつ引く。上位3値だけを集合で保てば等しい和を区別しない。

## 計算量・制約

$K=\min(H,W)$、時間 $O(HWK)$、領域 $O(HW)$。
