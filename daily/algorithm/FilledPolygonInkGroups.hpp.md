---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_48.cpp
    title: tests/sequence_grid2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_48_samples.cpp
    title: tests/sequence_grid2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FilledPolygonInkGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FilledPolygonInkGroups.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FilledPolygonInkGroups.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FilledPolygonInkGroups.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FilledPolygonInkGroups.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct InkPolygonPoint {\n  int x, y;\n};\nstruct InkGroups {\n  int count;\n\
    \  std::vector<int> label;\n};\ninline InkGroups filled_polygon_ink_groups(const\
    \ std::vector<std::vector<InkPolygonPoint>> &p) {\n  using P = InkPolygonPoint;\n\
    \  using I = std::int64_t;\n  auto side = [](P a, P b, P c) {\n    I z = I(b.x\
    \ - a.x) * (c.y - a.y) - I(b.y - a.y) * (c.x - a.x);\n    return (z > 0) - (z\
    \ < 0);\n  };\n  auto seg = [&](P a, P b, P c, P d) {\n    auto sep = [](int x,\
    \ int y, int v, int w) {\n      return std::max(std::min(x, y), std::min(v, w))\
    \ > std::min(std::max(x, y), std::max(v, w));\n    };\n    return !sep(a.x, b.x,\
    \ c.x, d.x) && !sep(a.y, b.y, c.y, d.y) &&\n           side(a, b, c) * side(a,\
    \ b, d) <= 0 && side(c, d, a) * side(c, d, b) <= 0;\n  };\n  auto inside = [&](auto\
    \ const &a, P q) {\n    bool f = false;\n    for (std::size_t i = 0, j = a.size()\
    \ - 1; i < a.size(); j = i++) {\n      auto u = a[j], v = a[i];\n      if (u.y\
    \ > v.y) {\n        std::swap(u, v);\n      }\n      if (u.y <= q.y && q.y < v.y\
    \ && side(u, v, q) > 0) {\n        f = !f;\n      }\n    }\n    return f;\n  };\n\
    \  auto touch = [&](auto const &a, auto const &b) {\n    for (std::size_t i =\
    \ 0; i < a.size(); ++i) {\n      for (std::size_t j = 0; j < b.size(); ++j) {\n\
    \        if (seg(a[i], a[(i + 1) % a.size()], b[j], b[(j + 1) % b.size()])) {\n\
    \          return true;\n        }\n      }\n    }\n    return inside(a, b[0])\
    \ || inside(b, a[0]);\n  };\n  int n = int(p.size());\n  std::vector<int> ds(n,\
    \ -1);\n  auto root = [&](int v) {\n    int r = v;\n    while (ds[r] >= 0) {\n\
    \      r = ds[r];\n    }\n    while (v != r) {\n      int j = ds[v];\n      ds[v]\
    \ = r;\n      v = j;\n    }\n    return r;\n  };\n  for (int i = 0; i < n; ++i)\
    \ {\n    if (p[i].size() < 3) {\n      throw std::invalid_argument(\"polygon\"\
    );\n    }\n    for (auto t : p[i]) {\n      if (std::abs(I(t.x)) > 1000000 ||\
    \ std::abs(I(t.y)) > 1000000) {\n        throw std::out_of_range(\"coordinate\"\
    );\n      }\n    }\n    for (int j = 0; j < i; ++j) {\n      int a = root(i),\
    \ b = root(j);\n      if (a == b || !touch(p[i], p[j])) {\n        continue;\n\
    \      }\n      if (ds[a] > ds[b]) {\n        std::swap(a, b);\n      }\n    \
    \  ds[a] += ds[b];\n      ds[b] = a;\n    }\n  }\n  InkGroups z{0, std::vector<int>(n)};\n\
    \  std::vector<int> id(n, -1);\n  for (int i = 0; i < n; ++i) {\n    auto r =\
    \ root(i);\n    if (id[r] < 0) {\n      id[r] = z.count++;\n    }\n    z.label[i]\
    \ = id[r];\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FilledPolygonInkGroups.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FilledPolygonInkGroups.hpp
layout: document
title: "\u5857\u308A\u3064\u3076\u3057\u305F\u591A\u89D2\u5F62\u304C\u4F5C\u308B\u9023\
  \u7D50\u306A\u30A4\u30F3\u30AF\u9818\u57DF\u3092\u5206\u985E\u3059\u308B"
---

閉じた単純多角形を全て塗りつぶす。頂点接触・辺共有・包含も接続とみなし、各図形が属する黒い連結領域の番号を求める。

## API

`filled_polygon_ink_groups(polygons)`。整数座標±100万。各単純多角形は順に並ぶ非退化頂点3個以上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FilledPolygonInkGroups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using P=InkPolygonPoint;std::vector<P>a{{0,0},{3,0},{0,3}},b{{1,0},{2,0},{1,1}};assert(filled_polygon_ink_groups({a,b}).count==1);
}
~~~
{% endraw %}

## 正当性

二つの閉単純多角形が交われば、辺同士が接触するか一方が他方を包含する。辺交差と半開の水平射線の交差奇偶で判定し、交わる組を併合する。

## 計算量・制約

全頂点数 $V$ について時間 $O(V^2\alpha(V))$、補助空間 $O(V)$。
