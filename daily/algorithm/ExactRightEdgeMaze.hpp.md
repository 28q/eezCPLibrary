---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRightEdgeMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRightEdgeMaze.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExactRightEdgeMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactRightEdgeMaze.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactRightEdgeMaze.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> exact_right_edge_maze(int h, int\
    \ w, int k) {\n  if (h < 1 || w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max())\
    \ {\n    throw std::invalid_argument(\"shape\");\n  }\n  if (k < h || k > h *\
    \ w || (k - h) % 2 || (h == 1 && k != 1)) {\n    return std::nullopt;\n  }\n \
    \ int extra = (k - h) / 2;\n  std::vector<Cell> path;\n  path.reserve(k);\n  path.push_back({0,\
    \ w - 1});\n  auto move = [&](int dr, int dc) {\n    auto [r, c] = path.back();\n\
    \    path.push_back({r + dr, c + dc});\n  };\n  auto pair = [&](int d) {\n   \
    \ for (int j = 0; j < d; ++j) {\n      move(0, -1);\n    }\n    move(1, 0);\n\
    \    for (int j = 0; j < d; ++j) {\n      move(0, 1);\n    }\n  };\n  int r =\
    \ 0;\n  while (r + 1 < h && !(h % 2 && r == h - 3)) {\n    int d = std::min(extra,\
    \ w - 1);\n    pair(d);\n    extra -= d;\n    r += 2;\n    if (r < h) {\n    \
    \  move(1, 0);\n    }\n  }\n  if (h % 2 && h >= 3) {\n    if (extra <= w - 1)\
    \ {\n      pair(extra);\n      move(1, 0);\n    } else {\n      extra -= w - 1;\n\
    \      for (int c = w - 1; c > 0; --c) {\n        move(0, -1);\n      }\n    \
    \  move(1, 0);\n      int c = 0;\n      while (extra > 0) {\n        move(1, 0);\n\
    \        move(0, 1);\n        move(-1, 0);\n        ++c;\n        --extra;\n \
    \       move(0, 1);\n        ++c;\n      }\n      while (c + 1 < w) {\n      \
    \  move(0, 1);\n        ++c;\n      }\n      move(1, 0);\n    }\n  }\n  return\
    \ path;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactRightEdgeMaze.hpp
  requiredBy:
  - tests/sequence_grid2_22_samples.cpp
  - tests/sequence_grid2_22.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactRightEdgeMaze.hpp
layout: document
title: "\u53F3\u7AEF\u306E\u4E0A\u4E0B\u3092\u3061\u3087\u3046\u3069K\u30DE\u30B9\u306E\
  \u679D\u306A\u3057\u7D4C\u8DEF\u3067\u7D50\u3076"
---

長方形の右上と右下を端点として、ちょうど K マスを一度ずつ通る四近傍路を構成する。経路上の連続マス間だけを開けば、枝のない迷路になる。

## API

`exact_right_edge_maze(h,w,k)`。マス数には両端を含む。1行で端点が一致するときは長さ1だけが可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactRightEdgeMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=exact_right_edge_maze(3,3,9); assert(p && p->size()==9 && p->front()==(Cell{0,2}));
}
~~~
{% endraw %}

## 正当性

縦一列の H マスが最短で、二部性から増分は偶数に限られる。二行を対にして左右へ往復することで、各対に0から W−1組の余分な二マスを加えられる。奇数高さの末尾三行でさらに長い場合は、上段を左端まで進み、下二段を横断する途中に幅2の折り返しを入れる。これで面積以下の可能な偶数増分を全て実現する。

## 計算量・制約

時間・出力空間 $O(K)$。盤の積は int の範囲。
