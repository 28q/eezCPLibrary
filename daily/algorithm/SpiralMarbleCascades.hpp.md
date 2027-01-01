---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpiralMarbleCascades.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpiralMarbleCascades.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SpiralMarbleCascades.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SpiralMarbleCascades.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpiralMarbleCascades.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct MarbleCascade {\n  std::array<std::int64_t,\
    \ 4> exploded{};\n  Matrix board;\n};\ninline MarbleCascade spiral_marble_cascades(Matrix\
    \ a,\n                                            const std::vector<std::pair<int,\
    \ int>> &spells) {\n  auto [h, w] = detail::shape(a);\n  if (!h || h != w || !(h\
    \ & 1) || a[h / 2][w / 2] != 0) {\n    throw std::invalid_argument(\"center/size\"\
    );\n  }\n  for (auto const &row : a) {\n    for (int v : row) {\n      if (v <\
    \ 0 || v > 3) {\n        throw std::invalid_argument(\"color\");\n      }\n  \
    \  }\n  }\n  int r = h / 2, c = w / 2, sz = h * w - 1;\n  std::vector<Cell> path;\n\
    \  for (int len = 1, d = 3; static_cast<int>(path.size()) < sz; ++len) {\n   \
    \ for (int k = 0; k < 2; ++k) {\n      for (int j = 0; j < len && static_cast<int>(path.size())\
    \ < sz; ++j) {\n        r += detail::dr[d];\n        c += detail::dc[d];\n   \
    \     path.push_back({r, c});\n      }\n      d = (d + 3) % 4;\n    }\n  }\n \
    \ MarbleCascade ans;\n  for (auto [d, dist] : spells) {\n    if (d < 0 || d >\
    \ 3 || dist < 0 || dist > h / 2) {\n      throw std::invalid_argument(\"spell\"\
    );\n    }\n    for (int i = 1; i <= dist; ++i) {\n      a[h / 2 + i * detail::dr[d]][w\
    \ / 2 + i * detail::dc[d]] = 0;\n    }\n    std::vector<int> line;\n    for (auto\
    \ [y, x] : path) {\n      if (a[y][x]) {\n        line.push_back(a[y][x]);\n \
    \     }\n    }\n    for (;;) {\n      std::vector<int> rest;\n      bool changed\
    \ = false;\n      for (std::size_t i = 0; i < line.size();) {\n        std::size_t\
    \ j = i + 1;\n        while (j < line.size() && line[j] == line[i]) {\n      \
    \    ++j;\n        }\n        if (j - i >= 4) {\n          auto n = static_cast<std::int64_t>(j\
    \ - i);\n          auto &v = ans.exploded[line[i]];\n          if (v > std::numeric_limits<std::int64_t>::max()\
    \ - n) {\n            throw std::overflow_error(\"score\");\n          }\n   \
    \       v += n;\n          changed = true;\n        } else {\n          rest.insert(rest.end(),\
    \ j - i, line[i]);\n        }\n        i = j;\n      }\n      if (!changed) {\n\
    \        break;\n      }\n      line.swap(rest);\n    }\n    std::vector<int>\
    \ next;\n    for (std::size_t i = 0; i < line.size() && next.size() < path.size();)\
    \ {\n      std::size_t j = i + 1;\n      while (j < line.size() && line[j] ==\
    \ line[i]) {\n        ++j;\n      }\n      next.push_back(static_cast<int>(j -\
    \ i));\n      next.push_back(line[i]);\n      i = j;\n    }\n    for (std::size_t\
    \ i = 0; i < path.size(); ++i) {\n      auto p = path[i];\n      a[p.r][p.c] =\
    \ i < next.size() ? next[i] : 0;\n    }\n  }\n  ans.board = std::move(a);\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SpiralMarbleCascades.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpiralMarbleCascades.hpp
layout: document
title: "\u87BA\u65CB\u9806\u306E\u4E00\u6B21\u5143\u5217\u306E\u524A\u9664\u30FB\u540C\
  \u5024\u9023\u7D9A\u533A\u9593\u6D88\u53BB\u30FB\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\
  \u7F6E\u63DB"
---

奇数辺の正方形の中心から左・下・右・上を巻く順でセルに玉が並ぶ。中心から指定方向の指定距離までを消し、寄せた後4個以上の同色群を同時消去し、安定した列を「群長、色」の対に変換する。

## API

`spiral_marble_cascades(a,spells)`。0＝空、1..3＝色。中心は0。各手は (方向,距離)、上0・右1・下2・左3、距離は中心から端まで。直線で直接消した玉は連鎖得点に含まない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SpiralMarbleCascades.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=spiral_marble_cascades({{0,0,0},{1,0,0},{1,1,1}},{{0,0}});
    assert(b.exploded[1]==4);
}
~~~
{% endraw %}

## 正当性

盤面と渦巻き順序の全単射を先に作る。直線消去後の非零列を走査し、各回の開始時点の長い群を一斉に除く。最終段階では安定列の群長が3以下なので変換しても色は1..3に収まる。末尾は盤容量で打ち切る。

## 計算量・制約

セル数 $S=N^2$、手数 $Q$ に対し、時間 $O(S+QS^2)$、領域 $O(S)$。各連鎖で4個以上消える。色別個数は int64 内。
