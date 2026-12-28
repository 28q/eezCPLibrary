---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicGardenColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicGardenColoring.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LexicographicGardenColoring.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicGardenColoring.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicGardenColoring.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits>\nlexicographic_garden_coloring(Bits a, std::string\
    \ palette = \"ABCDEFGHIJKLMNOPQRSTUVWXYZ\") {\n  auto [h, w] = detail::shape(a);\n\
    \  if (palette.size() < 5 || !std::is_sorted(palette.begin(), palette.end()) ||\n\
    \      std::adjacent_find(palette.begin(), palette.end()) != palette.end() ||\n\
    \      palette.front() < 'A' || palette.back() > 'Z') {\n    throw std::invalid_argument(\"\
    five or more distinct sorted capitals\");\n  }\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      char x = a[r][c];\n      if (x ==\
    \ '.') {\n        continue;\n      }\n      if (palette.find(x) == std::string::npos)\
    \ {\n        throw std::invalid_argument(\"color\");\n      }\n      if ((r &&\
    \ a[r - 1][c] == x) || (c && a[r][c - 1] == x)) {\n        return {};\n      }\n\
    \    }\n  }\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c)\
    \ {\n      if (a[r][c] == '.') {\n        for (char x : palette) {\n         \
    \ bool ok = true;\n          for (int d = 0; d < 4; ++d) {\n            int u\
    \ = r + detail::dr[d], v = c + detail::dc[d];\n            if (u >= 0 && u < h\
    \ && v >= 0 && v < w && a[u][v] == x) {\n              ok = false;\n         \
    \   }\n          }\n          if (ok) {\n            a[r][c] = x;\n          \
    \  break;\n          }\n        }\n      }\n    }\n  }\n  return a;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LexicographicGardenColoring.hpp
  requiredBy:
  - tests/sequence_grid2_47_samples.cpp
  - tests/sequence_grid2_47.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LexicographicGardenColoring.hpp
layout: document
title: "\u6307\u5B9A\u6E08\u307F\u30BB\u30EB\u3092\u4FDD\u3061\u56DB\u8FD1\u508D\u304C\
  \u7570\u306A\u308B\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u5F69\u8272\u3092\u5B8C\u6210\
  \u3059\u308B"
---

盤に未定セルと固定の色がある。昇順の5色以上のパレットで隣接セルが異なるようにして、行優先の辞書順最小の完成盤を返す。

## API

`lexicographic_garden_coloring(board,palette)`。ドットは未定。パレットは重複なしの昇順英大文字5..26色。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicGardenColoring.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a;a.emplace_back(".A.");auto z=lexicographic_garden_coloring(a,"ABCDE");assert(z&&z->front()=="BAB");
}
~~~
{% endraw %}

## 正当性

未定マスの最大次数は4なので5色以上なら、隣にある全固定色（後方も含む）を除いて選んだ任意の色が最後まで延長可能。各位置で最小の色にすると全体が辞書順最小。

## 計算量・制約

色数 $K$ として時間 $O(HWK)$、出力以外の補助空間 $O(K)$。
