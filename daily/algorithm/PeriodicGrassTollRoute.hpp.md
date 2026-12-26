---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicGrassTollRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicGrassTollRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicGrassTollRoute.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicGrassTollRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicGrassTollRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\ninline std::int64_t periodic_grass_toll_route(const\
    \ Matrix &fee, Cell s, Cell t, int step,\n                                   \
    \           int period) {\n  auto [h, w] = detail::shape(fee);\n  auto ok = [&](Cell\
    \ a) { return a.r >= 0 && a.r < h && a.c >= 0 && a.c < w; };\n  if (period <=\
    \ 0 || step < 0 || !ok(s) || !ok(t)) {\n    throw std::invalid_argument(\"route\"\
    );\n  }\n  if (std::int64_t(h) * w * period >= std::numeric_limits<int>::max())\
    \ {\n    throw std::length_error(\"states\");\n  }\n  for (auto &row : fee) {\n\
    \    for (int v : row) {\n      if (v < 0) {\n        throw std::invalid_argument(\"\
    negative toll\");\n      }\n    }\n  }\n  using L = std::int64_t;\n  using P =\
    \ std::pair<L, int>;\n  std::vector<L> d(h * w * period, -1);\n  std::priority_queue<P,\
    \ std::vector<P>, std::greater<P>> q;\n  int src = (s.r * w + s.c) * period;\n\
    \  d[src] = 0;\n  q.emplace(0, src);\n  while (!q.empty()) {\n    auto [x, i]\
    \ = q.top();\n    q.pop();\n    if (d[i] != x) {\n      continue;\n    }\n   \
    \ int p = i / period, g = (i % period + 1) % period;\n    if (p == t.r * w + t.c)\
    \ {\n      return x;\n    }\n    for (int k = 0; k < 4; ++k) {\n      Cell b{p\
    \ / w + detail::dr[k], p % w + detail::dc[k]};\n      if (!ok(b)) {\n        continue;\n\
    \      }\n      int j = (b.r * w + b.c) * period + g;\n      L y = x + step +\
    \ (g ? 0 : fee[b.r][b.c]);\n      if (d[j] < 0 || y < d[j]) {\n        d[j] =\
    \ y;\n        q.emplace(y, j);\n      }\n    }\n  }\n  throw std::logic_error(\"\
    connected board\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicGrassTollRoute.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicGrassTollRoute.hpp
layout: document
title: "\u4E00\u5B9A\u6B69\u6570\u3054\u3068\u306B\u7740\u5730\u6599\u91D1\u3092\u6255\
  \u3046\u6700\u77ED\u8DEF"
---

非負の料金表と正の周期 P に対し、上下左右の各移動に一定費用を払い、さらに P の倍数歩目には移動先の料金を払う。指定点間の最少費用を求める。

## API

`periodic_grass_toll_route(fee, start, goal, step, period)`。経過0歩では開始料金を払わない。各料金と移動費は非負 int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicGrassTollRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(periodic_grass_toll_route({{8,3,5}},{0,0},{0,2},2,2)==9);
}
~~~
{% endraw %}

## 正当性

現在地と歩数の P による剰余が分かれば次の費用は確定する。非負の重みを持つこの状態グラフで Dijkstra 法を行う。

## 計算量・制約

$V=HWP$ として時間 $O(V\log V)$、空間 $O(V)$。状態数は int の範囲に制限する。
