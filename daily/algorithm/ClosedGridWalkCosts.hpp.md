---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedGridWalkCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedGridWalkCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClosedGridWalkCosts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedGridWalkCosts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedGridWalkCosts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::vector<std::int64_t>>\nclosed_grid_walk_costs(int\
    \ h, int w, const Matrix &right, const Matrix &down, int k) {\n  if (h <= 0 ||\
    \ w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1 || k < 0)\
    \ {\n    throw std::invalid_argument(\"dimensions\");\n  }\n  auto x = detail::shape(right),\
    \ y = detail::shape(down);\n  if (x.h != h || x.w != w - 1 || y.h != h - 1 ||\
    \ (h > 1 && y.w != w)) {\n    throw std::invalid_argument(\"edge matrices\");\n\
    \  }\n  for (const Matrix *g : {&right, &down}) {\n    for (auto const &line :\
    \ *g) {\n      for (int cost : line) {\n        if (cost < 0) {\n          throw\
    \ std::invalid_argument(\"negative edge\");\n        }\n      }\n    }\n  }\n\
    \  std::vector<std::vector<std::int64_t>> out(h, std::vector<std::int64_t>(w,\
    \ -1));\n  if (k % 2) {\n    return out;\n  }\n  constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n\
    \  std::vector<std::int64_t> best(h * w), next(h * w);\n  for (int step = 0; step\
    \ < k / 2; ++step) {\n    std::fill(next.begin(), next.end(), inf);\n    for (int\
    \ r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        int v = r\
    \ * w + c;\n        auto edge = [&](int u, int cost) {\n          if (best[u]\
    \ != inf) {\n            next[v] = std::min(next[v], best[u] + cost);\n      \
    \    }\n          if (best[v] != inf) {\n            next[u] = std::min(next[u],\
    \ best[v] + cost);\n          }\n        };\n        if (c + 1 < w) {\n      \
    \    edge(v + 1, right[r][c]);\n        }\n        if (r + 1 < h) {\n        \
    \  edge(v + w, down[r][c]);\n        }\n      }\n    }\n    best.swap(next);\n\
    \  }\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n   \
    \   auto cost = best[r * w + c];\n      if (cost != inf) {\n        out[r][c]\
    \ = 2 * cost;\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClosedGridWalkCosts.hpp
  requiredBy:
  - tests/sequence_grid2_11_samples.cpp
  - tests/sequence_grid2_11.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClosedGridWalkCosts.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u683C\u5B50\u306E\u5404\u30BB\u30EB\u3078\u3061\u3087\
  \u3046\u3069K\u6B69\u3067\u623B\u308B\u6700\u5C0F\u79FB\u52D5\u8CBB"
---

上下左右の辺に非負の対称コストを与える。同じ辺を繰り返し使えて、各出発セルへちょうど K 歩で戻る最少費用を、全出発セルについて求める。

## API

`closed_grid_walk_costs(h,w,right,down,k)`。right は H 行 W−1 列、down は H−1 行 W 列。K=0 なら全費用0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClosedGridWalkCosts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=closed_grid_walk_costs(1,3,{{4,7}},{},2);
    assert((v[0]==std::vector<std::int64_t>{8,8,14}));
}
~~~
{% endraw %}

## 正当性

奇数歩閉路は市松二部性から不可能。偶数歩では、往路・復路の安い方を折り返すと元の費用以下になる。従って K/2 歩の最小費用の2倍が必要十分で、終点自由の格子DPで全始点を一括計算できる。

## 計算量・制約

時間 $O(HW(K+1))$、領域 $O(HW)$。辺重みは非負の32bit整数。
