---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MountableMirrorRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountableMirrorRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MountableMirrorRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MountableMirrorRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountableMirrorRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> mountable_mirror_route(const Bits\
    \ &g, Cell s, Cell t) {\n  auto [h, w] = detail::shape(g);\n  auto valid = [&](Cell\
    \ p) {\n    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] !=\
    \ '#';\n  };\n  if (!valid(s) || !valid(t)) {\n    throw std::invalid_argument(\"\
    endpoints\");\n  }\n  if (h * w > (std::numeric_limits<int>::max() - 1) / 2) {\n\
    \    throw std::length_error(\"segment count\");\n  }\n  int n = h * w, segs =\
    \ 0;\n  std::vector<int> hs(n, -1), vs(n, -1);\n  for (int i = 0; i < h; ++i)\
    \ {\n    for (int j = 0; j < w; ++j) {\n      if (g[i][j] != '#') {\n        int\
    \ v = i * w + j;\n        if (g[i][j] != '!' && g[i][j] != '.') {\n          throw\
    \ std::invalid_argument(\"room\");\n        }\n        hs[v] = j && hs[v - 1]\
    \ >= 0 ? hs[v - 1] : segs++;\n        vs[v] = i && vs[v - w] >= 0 ? vs[v - w]\
    \ : segs++;\n      }\n    }\n  }\n  std::vector<std::vector<std::pair<int, Cell>>>\
    \ adj(segs);\n  for (int v = 0; v < n; ++v) {\n    if (g[v / w][v % w] == '!')\
    \ {\n      Cell p{v / w, v % w};\n      adj[hs[v]].push_back({vs[v], p});\n  \
    \    adj[vs[v]].push_back({hs[v], p});\n    }\n  }\n  std::vector<int> parent(segs,\
    \ -1);\n  std::vector<Cell> hinge(segs);\n  std::queue<int> q;\n  int from = s.r\
    \ * w + s.c, to = t.r * w + t.c;\n  for (int v : {hs[from], vs[from]}) {\n   \
    \ parent[v] = v;\n    q.push(v);\n  }\n  while (!q.empty()) {\n    int v = q.front();\n\
    \    q.pop();\n    if (v == hs[to] || v == vs[to]) {\n      std::vector<Cell>\
    \ mirrors;\n      while (parent[v] != v) {\n        mirrors.push_back(hinge[v]);\n\
    \        v = parent[v];\n      }\n      std::reverse(mirrors.begin(), mirrors.end());\n\
    \      return mirrors;\n    }\n    for (auto [u, p] : adj[v]) {\n      if (parent[u]\
    \ < 0) {\n        parent[u] = v;\n        hinge[u] = p;\n        q.push(u);\n\
    \      }\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MountableMirrorRoute.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MountableMirrorRoute.hpp
layout: document
title: "\u9650\u5B9A\u30BB\u30EB\u3067\u306E\u307F 90 \u5EA6\u65B9\u5411\u8EE2\u63DB\
  \u3067\u304D\u308B\u6700\u5C11\u8EE2\u63DB\u6570\u306E\u683C\u5B50\u7D4C\u8DEF"
---

壁のある直交格子で光線を水平または垂直に発射する。指定されたセルのみで光を直角に曲げられるとき、始点から終点へ届くための最少の鏡と設置位置を求める。

## API

`mountable_mirror_route(g,start,goal)`。#は壁、.は透過のみ、!は鏡を設置可能。光の初期方向・終点での入射方向は自由。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MountableMirrorRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=mountable_mirror_route({".!",".."}, {0,0},{1,1});
    assert((a&&*a==std::vector<Cell>{{0,1}}));
}
~~~
{% endraw %}

## 正当性

壁で区切った水平帯と垂直帯をそれぞれ頂点にし、!セルで交わる二帯の間に辺を張る。同じ帯上の次の反射位置までは鏡不要であり、辺1本が鏡1個に対応する。始点の二帯から終点の二帯までの最短辺列は帯を重複しないため、各反射位置を順に使用できる。

## 計算量・制約

時間・領域 $O(HW)$。
