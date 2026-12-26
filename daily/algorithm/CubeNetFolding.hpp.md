---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CubeNetFolding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeNetFolding.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CubeNetFolding.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CubeNetFolding.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeNetFolding.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline bool cube_net_folding(const Bits &g) {\n\
    \  auto [h, w] = detail::bits(g);\n  Cell seed{-1, -1};\n  int tiles = 0;\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (g[r][c]\
    \ == '1') {\n        seed = {r, c};\n        ++tiles;\n      }\n    }\n  }\n \
    \ if (tiles != 6) {\n    return false;\n  }\n  using Frame = std::array<int, 3>;\n\
    \  std::vector<Frame> frame(h * w);\n  std::queue<Cell> q;\n  frame[seed.r * w\
    \ + seed.c] = {1, 2, 3};\n  q.push(seed);\n  bool normals[7]{};\n  int seen =\
    \ 0;\n  while (!q.empty()) {\n    auto [r, c] = q.front();\n    q.pop();\n   \
    \ auto [x, y, n] = frame[r * w + c];\n    if (normals[n + 3]) {\n      return\
    \ false;\n    }\n    normals[n + 3] = true;\n    ++seen;\n    std::array<Frame,\
    \ 4> next = {Frame{x, n, -y}, Frame{-n, y, x}, Frame{x, -n, y},\n            \
    \                     Frame{n, y, -x}};\n    for (int d = 0; d < 4; ++d) {\n \
    \     int i = r + detail::dr[d], j = c + detail::dc[d];\n      if (i < 0 || i\
    \ >= h || j < 0 || j >= w || g[i][j] != '1') {\n        continue;\n      }\n \
    \     Frame &at = frame[i * w + j];\n      if (!at[0]) {\n        at = next[d];\n\
    \        q.push({i, j});\n      } else if (at != next[d]) {\n        return false;\n\
    \      }\n    }\n  }\n  return seen == 6;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CubeNetFolding.hpp
  requiredBy:
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CubeNetFolding.hpp
layout: document
title: "6\u679A\u306E\u6B63\u65B9\u5F62\u3092\u6298\u308A\u4E0A\u3052\u3066\u7ACB\u65B9\
  \u4F53\u306E\u5C55\u958B\u56F3\u304B\u5224\u5B9A"
---

長方形内の塗られた正方形6枚に対し、共有辺で直角に折り上げて重なりのない単位立方体の6面を作れるか求める。

## API

`cube_net_folding(g)`。1は紙、0は余白。6枚でない、辺連結でない、面が重なる、向きが矛盾する場合は false。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CubeNetFolding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(cube_net_folding({"0100","1111","0100"}));
}
~~~
{% endraw %}

## 正当性

一枚の面の法線と面内の右・下方向を固定すると、隣面の姿勢は共有辺まわりの90度折りにより決まる。符号付き3軸で姿勢を伝播し、同じ面に矛盾する姿勢がなく6法線がすべて異なるとき、単位立方体の各面をちょうど一度覆う。

## 計算量・制約

時間・領域 $O(HW)$。
