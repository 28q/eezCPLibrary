---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFiveMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFiveMaze.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StackedFiveMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFiveMaze.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFiveMaze.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct FiveMazeLayout {\n  int distance;\n  std::array<int,\
    \ 5> layers, turns;\n};\ninline std::optional<FiveMazeLayout> stacked_five_maze(const\
    \ std::vector<Bits> &layers) {\n  if (layers.size() != 5) {\n    throw std::invalid_argument(\"\
    five layers\");\n  }\n  std::array<std::array<unsigned, 4>, 5> masks{};\n  for\
    \ (int i = 0; i < 5; ++i) {\n    auto b = layers[i];\n    auto [h, w] = detail::bits(b);\n\
    \    if (h != 5 || w != 5) {\n      throw std::invalid_argument(\"5x5 layers\"\
    );\n    }\n    for (int d = 0; d < 4; ++d) {\n      Bits nxt(5, std::string(5,\
    \ '0'));\n      for (int r = 0; r < 5; ++r) {\n        for (int c = 0; c < 5;\
    \ ++c) {\n          if (b[r][c] == '1') {\n            masks[i][d] |= 1u << (r\
    \ * 5 + c);\n          }\n          nxt[c][4 - r] = b[r][c];\n        }\n    \
    \  }\n      b.swap(nxt);\n    }\n  }\n  std::array<unsigned, 5> placed{};\n  std::array<int,\
    \ 5> ids{}, ds{};\n  std::optional<FiveMazeLayout> best;\n  auto check = [&]()\
    \ {\n    std::array<int, 125> d;\n    d.fill(-1);\n    std::array<int, 125> q{};\n\
    \    int lo = 0, hi = 1;\n    d[0] = 0;\n    while (lo < hi) {\n      int v =\
    \ q[lo++], z = v / 25, r = v % 25 / 5, c = v % 5;\n      if (v == 124) {\n   \
    \     return d[v];\n      }\n      auto step = [&](int k, int y, int x) {\n  \
    \      if (k >= 0 && k < 5 && y >= 0 && y < 5 && x >= 0 && x < 5 &&\n        \
    \    (placed[k] >> (y * 5 + x) & 1u)) {\n          int u = k * 25 + y * 5 + x;\n\
    \          if (d[u] < 0) {\n            d[u] = d[v] + 1;\n            q[hi++]\
    \ = u;\n          }\n        }\n      };\n      for (int j = 0; j < 4; ++j) {\n\
    \        step(z, r + detail::dr[j], c + detail::dc[j]);\n      }\n      step(z\
    \ - 1, r, c);\n      step(z + 1, r, c);\n    }\n    return -1;\n  };\n  auto rec\
    \ = [&](auto &&self, int depth, int used) -> void {\n    if (best && best->distance\
    \ == 12) {\n      return;\n    }\n    if (depth == 5) {\n      int v = check();\n\
    \      if (v >= 0 && (!best || v < best->distance)) {\n        best = FiveMazeLayout{v,\
    \ ids, ds};\n      }\n      return;\n    }\n    for (int i = 0; i < 5; ++i) {\n\
    \      if (used >> i & 1) {\n        continue;\n      }\n      for (int d = 0;\
    \ d < 4; ++d) {\n        auto m = masks[i][d];\n        if (std::find(masks[i].begin(),\
    \ masks[i].begin() + d, m) != masks[i].begin() + d ||\n            (!depth &&\
    \ !(m & 1u)) || (depth == 4 && !(m >> 24 & 1u)) ||\n            (depth && !(placed[depth\
    \ - 1] & m))) {\n          continue;\n        }\n        ids[depth] = i;\n   \
    \     ds[depth] = d;\n        placed[depth] = m;\n        self(self, depth + 1,\
    \ used | (1 << i));\n      }\n    }\n  };\n  rec(rec, 0, 0);\n  return best;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StackedFiveMaze.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackedFiveMaze.hpp
layout: document
title: "5\u5C64\u3092\u4E26\u3079\u66FF\u3048\u30FB\u56DE\u8EE2\u3057\u3066\u7ACB\u65B9\
  \u8FF7\u8DEF\u306E\u5BFE\u89D2\u9593\u8DDD\u96E2\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

5枚の5×5の通行盤を、各々90度単位で回し任意の順に積み重ねる。6方向移動で最下層左上から最上層右下に達する最短距離と、実現する組み方を求める。

## API

`stacked_five_maze(layers)`。1が通路。層は5枚固定。辺方向にのみ移れる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedFiveMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Bits> g(5,Bits(5,std::string(5,'1')));
    assert(stacked_five_maze(g)->distance==12);
}
~~~
{% endraw %}

## 正当性

各層4姿勢の25bit通路マスクを先に作る。順列×姿勢を列挙し、連続する層間に共通通路がない枝を省く。完成配置は6近傍BFSで評価する。マンハッタン距離12に達したらこれ以上は短くできない。

## 計算量・制約

5層固定。最悪で $5!4^5$ 通りに対し125セルの BFS、領域は125セルに比例する。
