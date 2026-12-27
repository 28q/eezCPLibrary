---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_23.cpp
    title: tests/sequence_grid2_23.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_23_samples.cpp
    title: tests/sequence_grid2_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidFaceContacts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidFaceContacts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CuboidFaceContacts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CuboidFaceContacts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CuboidFaceContacts.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include \"../geometry/BoxUnionVolume.hpp\"\nnamespace eez::daily::board {\nstruct\
    \ CuboidContact {\n  int a, b, area;\n};\ninline std::vector<CuboidContact>\n\
    cuboid_face_contacts(const std::vector<eez::daily::AxisAlignedBox3> &boxes) {\n\
    \  if (boxes.empty()) {\n    return {};\n  }\n  if (boxes.size() > 4000000) {\n\
    \    throw std::length_error(\"box count\");\n  }\n  using I = std::int64_t;\n\
    \  using U = std::uint64_t;\n  std::array<I, 3> lo{boxes[0].xl, boxes[0].yl, boxes[0].zl},\
    \ hi = lo;\n  for (auto b : boxes) {\n    std::array<I, 3> l{b.xl, b.yl, b.zl},\
    \ r{b.xr, b.yr, b.zr};\n    for (int j = 0; j < 3; ++j) {\n      if (l[j] >= r[j])\
    \ {\n        throw std::invalid_argument(\"empty or reversed box\");\n      }\n\
    \      lo[j] = std::min(lo[j], l[j]);\n      hi[j] = std::max(hi[j], r[j]);\n\
    \    }\n  }\n  int V = 1;\n  std::array<int, 3> d;\n  for (int j = 0; j < 3; ++j)\
    \ {\n    U len = U(hi[j]) - U(lo[j]);\n    if (len > U(4000000 / V)) {\n     \
    \ throw std::length_error(\"voxel volume\");\n    }\n    d[j] = int(len);\n  \
    \  V *= d[j];\n  }\n  auto id = [&](int x, int y, int z) { return (x * d[1] +\
    \ y) * d[2] + z; };\n  std::vector<int> who(V, -1);\n  for (std::size_t i = 0;\
    \ i < boxes.size(); ++i) {\n    auto b = boxes[i];\n    for (int x = int(b.xl\
    \ - lo[0]); x < b.xr - lo[0]; ++x) {\n      for (int y = int(b.yl - lo[1]); y\
    \ < b.yr - lo[1]; ++y) {\n        for (int z = int(b.zl - lo[2]); z < b.zr - lo[2];\
    \ ++z) {\n          int &cell = who[id(x, y, z)];\n          if (cell >= 0) {\n\
    \            throw std::invalid_argument(\"overlapping interiors\");\n       \
    \   }\n          cell = int(i);\n        }\n      }\n    }\n  }\n  std::map<std::pair<int,\
    \ int>, int> area;\n  for (int x = 0; x < d[0]; ++x) {\n    for (int y = 0; y\
    \ < d[1]; ++y) {\n      for (int z = 0; z < d[2]; ++z) {\n        int a = who[id(x,\
    \ y, z)];\n        if (a < 0) {\n          continue;\n        }\n        for (int\
    \ j : {x + 1 < d[0] ? id(x + 1, y, z) : -1, y + 1 < d[1] ? id(x, y + 1, z) : -1,\n\
    \                      z + 1 < d[2] ? id(x, y, z + 1) : -1}) {\n          if (j\
    \ >= 0 && who[j] >= 0 && who[j] != a) {\n            ++area[std::minmax(a, who[j])];\n\
    \          }\n        }\n      }\n    }\n  }\n  std::vector<CuboidContact> out;\n\
    \  for (auto [p, v] : area) {\n    out.push_back({p.first, p.second, v});\n  }\n\
    \  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/geometry/BoxUnionVolume.hpp
  isVerificationFile: false
  path: daily/algorithm/CuboidFaceContacts.hpp
  requiredBy:
  - tests/sequence_grid2_23_samples.cpp
  - tests/sequence_grid2_23.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CuboidFaceContacts.hpp
layout: document
title: "\u4F53\u7A4D\u306E\u91CD\u306A\u3089\u306A\u3044\u683C\u5B50\u76F4\u65B9\u4F53\
  \u306E\u63A5\u89E6\u76F8\u624B\u3068\u9762\u7A4D\u3092\u6C42\u3081\u308B"
---

整数座標の互いに内部が重ならない直方体に対し、正の面積で接する直方体の組と、その接触面積を求める。辺・点だけの接触は除外する。

## API

`cuboid_face_contacts(boxes)`。型は `eez::daily::AxisAlignedBox3{xl,xr,yl,yr,zl,zr}`。正体積を要求し、包囲箱の単位セルは400万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CuboidFaceContacts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using B=eez::daily::AxisAlignedBox3; auto p=cuboid_face_contacts(std::vector<B>{{0,1,0,2,0,3},{1,2,0,2,0,3}}); assert(p.size()==1 && p[0].area==6);
}
~~~
{% endraw %}

## 正当性

各単位ボクセルを直方体番号で塗る。軸の正方向だけを各一回調べ、異なる番号が向かい合う単位面をその組の面積に加える。全ての面をちょうど一回見る。

## 計算量・制約

包囲箱のボクセル数 $V$、接触ペア数 $P$、直方体数 $N$ として時間 $O(N+V\log(P+2))$、空間 $O(V+P)$。
