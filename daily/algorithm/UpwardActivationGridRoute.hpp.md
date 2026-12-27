---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UpwardActivationGridRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpwardActivationGridRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UpwardActivationGridRoute.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UpwardActivationGridRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpwardActivationGridRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t upward_activation_grid_route(const Matrix &a, const Matrix\
    \ &b, Cell s, Cell t,\n                                                 int start\
    \ = 1, int unit = 1) {\n  auto [h, wm] = detail::shape(a);\n  auto [hb, wb] =\
    \ detail::shape(b);\n  int w = wm + 1;\n  if (h <= 0 || hb != h - 1 || (hb &&\
    \ wb != w) || start < 0 || unit < 0) {\n    throw std::invalid_argument(\"edge\
    \ shape/cost\");\n  }\n  if (std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"two layers\");\n  }\n  for (const auto\
    \ &v : a) {\n    for (int x : v) {\n      if (x < 0) {\n        throw std::invalid_argument(\"\
    cost\");\n      }\n    }\n  }\n  for (const auto &v : b) {\n    for (int x : v)\
    \ {\n      if (x < 0) {\n        throw std::invalid_argument(\"cost\");\n    \
    \  }\n    }\n  }\n  for (auto p : {s, t}) {\n    if (p.r < 0 || p.r >= h || p.c\
    \ < 0 || p.c >= w) {\n      throw std::out_of_range(\"cell\");\n    }\n  }\n \
    \ int n = h * w;\n  using I = std::int64_t;\n  using E = std::pair<I, int>;\n\
    \  std::vector<I> d(2 * n, std::numeric_limits<I>::max());\n  std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n  int src = s.r * w + s.c, goal = t.r *\
    \ w + t.c;\n  d[src] = 0;\n  q.push({0, src});\n  while (!q.empty()) {\n    auto\
    \ [v, z] = q.top();\n    q.pop();\n    if (d[z] != v) {\n      continue;\n   \
    \ }\n    if (z == goal) {\n      return v;\n    }\n    int p = z % n, r = p /\
    \ w, c = p % w;\n    auto relax = [&](int k, int weight) {\n      I nv = v + weight;\n\
    \      if (nv < d[k]) {\n        d[k] = nv;\n        q.push({nv, k});\n      }\n\
    \    };\n    if (z < n) {\n      if (c) {\n        relax(p - 1, a[r][c - 1]);\n\
    \      }\n      if (c + 1 < w) {\n        relax(p + 1, a[r][c]);\n      }\n  \
    \    if (r + 1 < h) {\n        relax(p + w, b[r][c]);\n      }\n      relax(p\
    \ + n, start);\n    } else {\n      relax(p, 0);\n      if (r) {\n        relax(z\
    \ - w, unit);\n      }\n    }\n  }\n  throw std::logic_error(\"connected\");\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UpwardActivationGridRoute.hpp
  requiredBy:
  - tests/sequence_grid2_39.cpp
  - tests/sequence_grid2_39_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UpwardActivationGridRoute.hpp
layout: document
title: "\u4EFB\u610F\u9577\u306E\u4E0A\u6607\u3060\u3051\u958B\u59CB\u6599\u304C\u639B\
  \u304B\u308B\u683C\u5B50\u306E\u6700\u5B89\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
---

各横辺の両向き費用と下辺の片向き費用を与える。上方向だけ、連続距離Dの移動を開始料Aと一歩料Bの合計A+BDで行えるとき、始点から終点までの最小費用を求める。

## API

`upward_activation_grid_route(right,down,s,t,start,unit)`。rightはH×(W−1)、downは(H−1)×W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UpwardActivationGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(1,7)), b(1,std::vector<int>(2,3));
    assert(upward_activation_grid_route(a,b,{1,0},{0,1},2,3)==12);
}
~~~
{% endraw %}

## 正当性

通常層から上昇層に開始料を払い、上に一マス進むたびに一歩料を払う。無料で通常層に抜けられるので、任意長の上昇と層内経路が費用を保って対応する。

## 計算量・制約

$V=HW$ として時間 $O(V\log V)$、空間 $O(V)$。各費用は非負の32bit整数。
