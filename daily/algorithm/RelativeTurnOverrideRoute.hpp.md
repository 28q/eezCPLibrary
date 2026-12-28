---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_45.cpp
    title: tests/sequence_grid2_45.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_45_samples.cpp
    title: tests/sequence_grid2_45_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RelativeTurnOverrideRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RelativeTurnOverrideRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RelativeTurnOverrideRoute.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RelativeTurnOverrideRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RelativeTurnOverrideRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\ninline std::int64_t relative_turn_override_route(const\
    \ Matrix &a, Cell s, Cell t, int dir,\n                                      \
    \           std::array<int, 4> cost) {\n  auto [h, w] = detail::shape(a);\n  if\
    \ (std::int64_t(h) * w > std::numeric_limits<int>::max() / 4) {\n    throw std::length_error(\"\
    states\");\n  }\n  for (auto p : {s, t}) {\n    if (p.r < 0 || p.r >= h || p.c\
    \ < 0 || p.c >= w) {\n      throw std::out_of_range(\"cell\");\n    }\n  }\n \
    \ if (dir < 0 || dir > 3 || *std::min_element(cost.begin(), cost.end()) < 0) {\n\
    \    throw std::invalid_argument(\"direction/cost\");\n  }\n  for (auto &r : a)\
    \ {\n    for (auto x : r) {\n      if (x < 0 || x > 4) {\n        throw std::invalid_argument(\"\
    command\");\n      }\n    }\n  }\n  using I = std::int64_t;\n  using E = std::pair<I,\
    \ int>;\n  std::vector<I> d(4 * h * w, std::numeric_limits<I>::max());\n  std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n  int src = 4 * (s.r * w + s.c) + dir;\n\
    \  d[src] = 0;\n  q.emplace(0, src);\n  while (!q.empty()) {\n    auto [v, k]\
    \ = q.top();\n    q.pop();\n    if (v != d[k]) {\n      continue;\n    }\n   \
    \ int p = k / 4;\n    if (p / w == t.r && p % w == t.c) {\n      return v;\n \
    \   }\n    for (int op = 0; op < 4; ++op) {\n      int u = (k % 4 + op) % 4, r\
    \ = p / w + detail::dr[u], c = p % w + detail::dc[u];\n      if (r < 0 || r >=\
    \ h || c < 0 || c >= w) {\n        continue;\n      }\n      int z = 4 * (r *\
    \ w + c) + u;\n      auto nv = v + (a[p / w][p % w] == op ? 0 : cost[op]);\n \
    \     if (nv < d[z]) {\n        d[z] = nv;\n        q.emplace(nv, z);\n      }\n\
    \    }\n  }\n  throw std::logic_error(\"connected\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RelativeTurnOverrideRoute.hpp
  requiredBy:
  - tests/sequence_grid2_45.cpp
  - tests/sequence_grid2_45_samples.cpp
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RelativeTurnOverrideRoute.hpp
layout: document
title: "\u30BB\u30EB\u65E2\u5B9A\u306E\u76F8\u5BFE\u65CB\u56DE\u3092\u4E0A\u66F8\u304D\
  \u3057\u3066\u30B4\u30FC\u30EB\u3078\u9032\u3080\u6700\u5B89\u7D4C\u8DEF\u3092\u6C42\
  \u3081\u308B"
---

各セルには直進・右・反転・左・停止の命令がある。既定なら無料、上書きすると選んだ旋回の費用を支払い、隣へ進む。初期向きと始終点に対して最小費用を求める。

## API

`relative_turn_override_route(a,s,t,dir,cost)`。旋回0..3は直進右反転左、4は停止。向き0..3は北東南西。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RelativeTurnOverrideRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{4,4});assert(relative_turn_override_route(a,{0,0},{0,1},1,{3,4,5,6})==3);
}
~~~
{% endraw %}

## 正当性

位置と向きの組から次の絶対方向は相対旋回で決まる。上書きは一回限りなので、同セル再訪も独立の辺として扱える。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
