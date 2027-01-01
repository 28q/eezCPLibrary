---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedLTrominoes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedLTrominoes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SeparatedLTrominoes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedLTrominoes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedLTrominoes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::vector<std::array<Cell,\
    \ 3>>> separated_l_trominoes(Bits g) {\n  auto [h, w] = detail::bits(g);\n  std::vector<std::array<Cell,\
    \ 3>> result;\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j)\
    \ {\n      if (g[i][j] == '1') {\n        std::array<Cell, 3> comp{};\n      \
    \  int count = 1, next = 0, r0 = i, r1 = i, c0 = j, c1 = j;\n        comp[0] =\
    \ {i, j};\n        g[i][j] = '0';\n        while (next < count) {\n          auto\
    \ [r, c] = comp[next++];\n          for (int dy = -1; dy <= 1; ++dy) {\n     \
    \       for (int dx = -1; dx <= 1; ++dx) {\n              int y = r + dy, x =\
    \ c + dx;\n              if (y < 0 || y >= h || x < 0 || x >= w || g[y][x] !=\
    \ '1') {\n                continue;\n              }\n              if (count\
    \ == 3) {\n                return std::nullopt;\n              }\n           \
    \   comp[count++] = {y, x};\n              g[y][x] = '0';\n              r0 =\
    \ std::min(r0, y);\n              r1 = std::max(r1, y);\n              c0 = std::min(c0,\
    \ x);\n              c1 = std::max(c1, x);\n            }\n          }\n     \
    \   }\n        if (count != 3 || r1 - r0 != 1 || c1 - c0 != 1) {\n          return\
    \ std::nullopt;\n        }\n        result.push_back(comp);\n      }\n    }\n\
    \  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedLTrominoes.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedLTrominoes.hpp
layout: document
title: "\u9685\u3067\u3082\u63A5\u3057\u306A\u3044L\u578B\u30C8\u30ED\u30DF\u30CE\u306B\
  \u5370\u3092\u5206\u89E3\u3059\u308B"
---

マス目の印をすべて、3マスのL字型タイルでちょうど覆う。異なるタイルが辺または頂点を共有してはならないとき、可能なら全タイルの3座標を返す。

## API

`separated_l_trominoes(g)`。印は1、背景は0。空の印集合は0枚で可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeparatedLTrominoes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=separated_l_trominoes({"10","11"});
    assert(a&&a->size()==1);
}
~~~
{% endraw %}

## 正当性

別のタイル間に8近傍の接触がないため、個々のタイルは印の8連結成分そのもの。各成分がちょうど3セルで、外接箱が2行2列なら必ずL字である。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
