---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDepotCoverRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDepotCoverRadius.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleDepotCoverRadius.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDepotCoverRadius.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDepotCoverRadius.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DepotCover {\n  int radius;\n  std::optional<Cell> added;\n};\ninline\
    \ DepotCover single_depot_cover_radius(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  if (!h || !w) {\n    return {0, {}};\n  }\n  using I = std::int64_t;\n  std::queue<int>\
    \ q;\n  std::vector<int> dist(h * w, -1);\n  for (int i = 0; i < h * w; ++i) {\n\
    \    if (a[i / w][i % w] == '1') {\n      dist[i] = 0;\n      q.push(i);\n   \
    \ }\n  }\n  while (!q.empty()) {\n    int i = q.front();\n    q.pop();\n    for\
    \ (int d = 0; d < 4; ++d) {\n      int r = i / w + detail::dr[d], c = i % w +\
    \ detail::dc[d];\n      if (r >= 0 && c >= 0 && r < h && c < w && dist[r * w +\
    \ c] < 0) {\n        dist[r * w + c] = dist[i] + 1;\n        q.push(r * w + c);\n\
    \      }\n    }\n  }\n  auto test = [&](int k, DepotCover &out) {\n    I lo[2]\
    \ = {INT64_MAX, INT64_MAX}, hi[2] = {INT64_MIN, INT64_MIN};\n    for (int i =\
    \ 0; i < h * w; ++i) {\n      if (dist[i] < 0 || dist[i] > k) {\n        I r =\
    \ i / w, c = i % w;\n        I x[] = {r + c, r - c};\n        for (int t = 0;\
    \ t < 2; ++t) {\n          lo[t] = std::min(lo[t], x[t]);\n          hi[t] = std::max(hi[t],\
    \ x[t]);\n        }\n      }\n    }\n    if (lo[0] == INT64_MAX) {\n      out\
    \ = {k, {}};\n      return true;\n    }\n    for (int i = 0; i < h * w; ++i) {\n\
    \      I r = i / w, c = i % w;\n      I x[] = {r + c, r - c};\n      if (a[r][c]\
    \ == '0' && x[0] - lo[0] <= k && hi[0] - x[0] <= k && x[1] - lo[1] <= k &&\n \
    \         hi[1] - x[1] <= k) {\n        out = {k, Cell{int(r), int(c)}};\n   \
    \     return true;\n      }\n    }\n    return false;\n  };\n  int l = 0, r =\
    \ (h - 1) + (w - 1);\n  DepotCover out{};\n  while (l < r) {\n    int m = l +\
    \ (r - l) / 2;\n    if (test(m, out)) {\n      r = m;\n    } else {\n      l =\
    \ m + 1;\n    }\n  }\n  test(l, out);\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleDepotCoverRadius.hpp
  requiredBy:
  - tests/sequence_grid2_28_samples.cpp
  - tests/sequence_grid2_28.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleDepotCoverRadius.hpp
layout: document
title: "\u4E00\u3064\u306E\u70B9\u8FFD\u52A0\u306B\u3088\u308B\u6700\u8FD1\u508D\u30DE\
  \u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u6700\u5927\u5024\u306E\u6700\u5C0F\u5316"
---

配送所を示す二値盤に対し、空きマス一つまでを配送所に変えた後の、全マスから最寄り配送所までのマンハッタン距離の最大値を最小化する。

## API

`single_depot_cover_radius(bits)`。既存の配送所が0個でも使える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleDepotCoverRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=single_depot_cover_radius({"10000"}); assert(a.radius==1 && a.added.has_value());
}
~~~
{% endraw %}

## 正当性

多点BFSで既存所が半径内にない点を求める。新設点がその全てを覆う条件は、各点との二つの斜交座標 r+c, r−c の差が半径以下であること。極値だけで各候補を判定し、実現可能な最小半径を二分探索する。

## 計算量・制約

時間 $O(HW\log(H+W))$、空間 $O(HW)$。
