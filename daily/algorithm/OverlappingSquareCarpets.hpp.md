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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingSquareCarpets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingSquareCarpets.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OverlappingSquareCarpets.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingSquareCarpets.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingSquareCarpets.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <bitset>\n\
    \nnamespace eez::daily::board {\nstruct FloorCarpet {\n  Cell corner;\n  int side;\n\
    };\ninline std::vector<FloorCarpet> overlapping_square_carpets(const Bits &a)\
    \ {\n  auto [h, w] = detail::bits(a);\n  if (h > 10 || w > 10) {\n    throw std::length_error(\"\
    10x10\");\n  }\n  using M = std::bitset<100>;\n  int n = h * w;\n  M need;\n \
    \ std::vector<std::pair<FloorCarpet, M>> all;\n  for (int r = 0; r < h; ++r) {\n\
    \    for (int c = 0; c < w; ++c) {\n      if (a[r][c] == '1') {\n        need.set(r\
    \ * w + c);\n      }\n      M mask;\n      for (int s = 1; r + s <= h && c + s\
    \ <= w; ++s) {\n        bool valid = true;\n        for (int k = 0; k < s; ++k)\
    \ {\n          int t = r + s - 1, v = c + s - 1;\n          if (a[t][c + k] ==\
    \ '0' || a[r + k][v] == '0') {\n            valid = false;\n          }\n    \
    \      mask.set(t * w + c + k);\n          mask.set((r + k) * w + v);\n      \
    \  }\n        if (!valid) {\n          break;\n        }\n        if (!all.empty()\
    \ && all.back().first.corner == Cell{r, c}) {\n          all.pop_back();\n   \
    \     }\n        all.push_back({{{r, c}, s}, mask});\n      }\n    }\n  }\n  std::sort(all.begin(),\
    \ all.end(), [](auto &l, auto &r) { return l.first.side > r.first.side; });\n\
    \  std::vector<M> cover;\n  std::vector<FloorCarpet> tiles;\n  for (auto &[sq,\
    \ m] : all) {\n    bool sub = false;\n    for (auto z : cover) {\n      if ((m\
    \ & ~z).none()) {\n        sub = true;\n      }\n    }\n    if (!sub) {\n    \
    \  cover.push_back(m);\n      tiles.push_back(sq);\n    }\n  }\n  int C = int(cover.size());\n\
    \  std::vector<std::vector<int>> options(n);\n  std::vector<M> joint(n);\n  for\
    \ (int i = 0; i < C; ++i) {\n    for (int p = 0; p < n; ++p) {\n      if (cover[i][p])\
    \ {\n        joint[p] |= cover[i];\n        options[p].push_back(i);\n      }\n\
    \    }\n  }\n  std::vector<int> ans, cur;\n  M rem = need;\n  while (rem.any())\
    \ {\n    int best = 0;\n    for (int i = 1; i < C; ++i) {\n      if ((rem & cover[i]).count()\
    \ > (rem & cover[best]).count()) {\n        best = i;\n      }\n    }\n    ans.push_back(best);\n\
    \    rem &= ~cover[best];\n  }\n  auto rec = [&](auto &&self, M left) -> void\
    \ {\n    if (left.none()) {\n      if (cur.size() < ans.size()) {\n        ans\
    \ = cur;\n      }\n      return;\n    }\n    int pick = -1, lb = 0;\n    M free\
    \ = left;\n    for (int q = 0; q < n; ++q) {\n      if (left[q]) {\n        if\
    \ (free[q]) {\n          ++lb;\n          free &= ~joint[q];\n        }\n    \
    \    if (pick < 0 || options[q].size() < options[pick].size()) {\n          pick\
    \ = q;\n        }\n      }\n    }\n    if (cur.size() + std::size_t(lb) >= ans.size())\
    \ {\n      return;\n    }\n    for (int i : options[pick]) {\n      cur.push_back(i);\n\
    \      self(self, left & ~cover[i]);\n      cur.pop_back();\n    }\n  };\n  rec(rec,\
    \ need);\n  std::vector<FloorCarpet> out;\n  for (int i : ans) {\n    out.push_back(tiles[i]);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OverlappingSquareCarpets.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OverlappingSquareCarpets.hpp
layout: document
title: "\u50B7\u30BB\u30EB\u3060\u3051\u3092\u91CD\u306A\u308A\u53EF\u306E\u6B63\u65B9\
  \u5F62\u3067\u8986\u3046\u6700\u5C11\u679A\u6570\u3068\u914D\u7F6E\u3092\u6C42\u3081\
  \u308B"
---

二値床の1セル全てを覆い、0セルを一度も覆わないよう、軸平行な整数正方形のカーペットを置く。サイズ自由・重複被覆可の最小枚数と一例を求める。

## API

`overlapping_square_carpets(board)`。10×10以下。硬い上限内での厳密探索。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverlappingSquareCarpets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("0111");b.emplace_back("1111");b.emplace_back("1111");assert(overlapping_square_carpets(b).size()==2);
}
~~~
{% endraw %}

## 正当性

包含される正方形はより大きな全1正方形に置換できる。各未被覆セルを含む極大正方形を全て試す。どの一枚にも同時に含まれない未被覆セルの貪欲集合は必要枚数の下界となる。

## 計算量・制約

セル数 $V$、候補数 $C$、探索節点数 $T$ として時間 $O(V^3+C^2+TV C)$、空間 $O(V C+V^2)$（10×10固定長マスク）。探索節点は最悪指数個。
