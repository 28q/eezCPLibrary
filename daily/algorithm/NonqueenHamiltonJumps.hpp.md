---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonqueenHamiltonJumps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonqueenHamiltonJumps.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonqueenHamiltonJumps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NonqueenHamiltonJumps.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonqueenHamiltonJumps.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    namespace eez::daily::board {\ninline std::optional<std::vector<Cell>> nonqueen_hamilton_jumps(int\
    \ h, int w) {\n  if (h < 1 || w < 1 || h > 20 || w > 20) {\n    throw std::invalid_argument(\"\
    pylon size\");\n  }\n  bool flip = h > w;\n  if (flip) {\n    std::swap(h, w);\n\
    \  }\n  if (h == 1) {\n    if (w == 1) {\n      return std::vector<Cell>{{0, 0}};\n\
    \    }\n    return {};\n  }\n  if ((h == 2 && w <= 4) || (h == 3 && w == 3)) {\n\
    \    return {};\n  }\n  std::vector<Cell> out;\n  if (h == 4 && w == 4) {\n  \
    \  out = {{0, 0}, {1, 2}, {2, 0}, {0, 1}, {1, 3}, {2, 1}, {0, 2}, {2, 3},\n  \
    \         {3, 1}, {0, 3}, {3, 2}, {1, 1}, {3, 0}, {2, 2}, {1, 0}, {3, 3}};\n \
    \ } else {\n    for (int q = 2; q <= w - 2 && out.empty(); ++q) {\n      for (int\
    \ t = 1; t < w && out.empty(); ++t) {\n        int delta = ((t - (h - 1) * q)\
    \ % w + w) % w;\n        if (std::gcd(t, w) != 1 || delta == 0 || delta == (h\
    \ - 1) % w ||\n            delta == (w - (h - 1) % w) % w) {\n          continue;\n\
    \        }\n        for (int j = 0; j < w; ++j) {\n          for (int i = 0; i\
    \ < h; ++i) {\n            out.push_back({i, (j * t + i * q) % w});\n        \
    \  }\n        }\n      }\n    }\n    if (out.empty()) {\n      throw std::logic_error(\"\
    missing bounded construction\");\n    }\n  }\n  if (flip) {\n    for (auto &p\
    \ : out) {\n      std::swap(p.r, p.c);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonqueenHamiltonJumps.hpp
  requiredBy:
  - tests/sequence_grid2_31.cpp
  - tests/sequence_grid2_31_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonqueenHamiltonJumps.hpp
layout: document
title: "\u540C\u3058\u884C\u30FB\u5217\u30FB\u5BFE\u89D2\u7DDA\u3092\u907F\u3051\u308B\
  \u30B8\u30E3\u30F3\u30D7\u3067\u5168\u30DE\u30B9\u3092\u4E00\u5EA6\u305A\u3064\u5DE1\
  \u308B"
---

毎回、直前と同じ行・列・斜め線上にないマスへ跳ぶ。H×W個の全マスを一度ずつ訪れる順序を構成する。

## API

`nonqueen_hamilton_jumps(h,w)`。公式範囲の両辺20以下と1マス辺に対応する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonqueenHamiltonJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=nonqueen_hamilton_jumps(2,5); assert(p && p->size()==10); assert(!nonqueen_hamilton_jumps(3,3));
}
~~~
{% endraw %}

## 正当性

H≤W にそろえ、各ブロックで行 i を順に、列 (jt+iq) mod W を通る。gcd(t,W)=1 なら被覆は一意。ブロック内は q≠0,±1、境界は t−(H−1)q≠0,±(H−1) mod W とすれば禁止線を避ける。小さな公式範囲の係数対を全検査し、唯一別構成が要る4×4には確認済みの経路を使う。1行は1マスに限る。2×2から2×4では許容辺が不連結、3×3では中央が孤立する。

## 計算量・制約

時間 $O(W^2\log W+HW)$、返値を除く空間 $O(1)$（$H\le W$ に交換後）。
