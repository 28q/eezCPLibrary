---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorCheeseMelting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorCheeseMelting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExteriorCheeseMelting.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorCheeseMelting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorCheeseMelting.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix exterior_cheese_melting(const Bits &g) {\n  auto [h, w] = detail::bits(g);\n\
    \  if (!h || !w ||\n      (std::int64_t(h) + 2) * (std::int64_t(w) + 2) > std::numeric_limits<int>::max()\
    \ - 1) {\n    throw std::invalid_argument(\"dimension\");\n  }\n  int a = h +\
    \ 2, b = w + 2;\n  Bits cheese(a, std::string(b, '0'));\n  Matrix time(h, std::vector<std::int32_t>(w));\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      cheese[i\
    \ + 1][j + 1] = g[i][j];\n    }\n  }\n  std::vector<std::uint8_t> external(a *\
    \ b), touch(a * b);\n  std::queue<int> air;\n  air.push(0);\n  external[0] = 1;\n\
    \  int t = 0;\n  for (;;) {\n    std::vector<int> melt;\n    while (!air.empty())\
    \ {\n      int v = air.front();\n      air.pop();\n      for (int d = 0; d < 4;\
    \ ++d) {\n        int r = v / b + detail::dr[d], c = v % b + detail::dc[d];\n\
    \        if (r < 0 || r >= a || c < 0 || c >= b) {\n          continue;\n    \
    \    }\n        int u = r * b + c;\n        if (cheese[r][c] == '1') {\n     \
    \     if (++touch[u] == 2) {\n            melt.push_back(u);\n          }\n  \
    \      } else if (!external[u]) {\n          external[u] = 1;\n          air.push(u);\n\
    \        }\n      }\n    }\n    if (melt.empty()) {\n      break;\n    }\n   \
    \ ++t;\n    for (int u : melt) {\n      int r = u / b, c = u % b;\n      time[r\
    \ - 1][c - 1] = t;\n      cheese[r][c] = '0';\n      external[u] = 1;\n      air.push(u);\n\
    \    }\n  }\n  return time;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExteriorCheeseMelting.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExteriorCheeseMelting.hpp
layout: document
title: "\u5916\u90E8\u306E\u7A7A\u9818\u57DF\u306B\u4E8C\u8FBA\u4EE5\u4E0A\u63A5\u3059\
  \u308B\u30BB\u30EB\u3092\u53CD\u5FA9\u524A\u9664\u3059\u308B\u6642\u523B\u884C\u5217"
---

空洞を含むチーズ盤の外側に無限の空気がある。外気に上下左右の二辺以上が接するチーズセルを毎時同時に融かすとき、全セルの消失時刻を求める。

## API

`exterior_cheese_melting(g)`。1がチーズ。外周に直接チーズがあってもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExteriorCheeseMelting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((exterior_cheese_melting({"111","111","111"})==Matrix{{1,2,1},{2,3,2},{1,2,1}}));
}
~~~
{% endraw %}

## 正当性

一層の空気で盤を囲み、外部からの洪水探索で外気と内部空洞を区別する。新たに外気になったセルからチーズへの各辺を一度だけ数え、接触が2になったセルを次の時刻の融解待ちにする。一ラウンド分をまとめて融かしてから空洞への探索を再開する。

## 計算量・制約

時間・領域 $O(HW)$。縦横正。外枠込みのセル数は int に収まること。
