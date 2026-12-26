---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeDisjointSquares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeDisjointSquares.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeDisjointSquares.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeDisjointSquares.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeDisjointSquares.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct SquareTriple {\n  std::int64_t sum;\n  std::array<Cell,\
    \ 3> corners;\n};\ninline std::optional<SquareTriple> three_disjoint_squares(const\
    \ Matrix &a, int k) {\n  auto [h, w] = detail::shape(a);\n  if (k < 1) {\n   \
    \ throw std::invalid_argument(\"square size\");\n  }\n  if (k > h || k > w) {\n\
    \    return std::nullopt;\n  }\n  using P = std::pair<std::int64_t, int>;\n  const\
    \ P bad{std::numeric_limits<std::int64_t>::min(), -1};\n  std::optional<SquareTriple>\
    \ ans;\n  for (int transpose = 0; transpose < 2; ++transpose) {\n    for (int\
    \ flip = 0; flip < 2; ++flip) {\n      int H = transpose ? w : h, W = transpose\
    \ ? h : w, R = H - k + 1, C = W - k + 1;\n      std::vector<std::vector<std::int64_t>>\
    \ pref(H + 1, std::vector<std::int64_t>(W + 1));\n      for (int y = 0; y < H;\
    \ ++y) {\n        std::int64_t part = 0;\n        for (int x = 0; x < W; ++x)\
    \ {\n          int r = flip ? H - 1 - y : y;\n          part += transpose ? a[x][r]\
    \ : a[r][x];\n          pref[y + 1][x + 1] = pref[y][x + 1] + part;\n        }\n\
    \      }\n      auto id = [&](int r, int c) { return r * C + c; };\n      std::vector<P>\
    \ left(R * C), right(R * C), by(R, bad), top(R), bot(R);\n      for (int r = 0;\
    \ r < R; ++r) {\n        for (int c = 0; c < C; ++c) {\n          auto v = (pref[r\
    \ + k][c + k] - pref[r][c + k]) - (pref[r + k][c] - pref[r][c]);\n          P\
    \ p{v, id(r, c)};\n          by[r] = std::max(by[r], p);\n          left[id(r,\
    \ c)] = right[id(r, c)] = p;\n        }\n      }\n      for (int r = R - 1; r\
    \ >= 0; --r) {\n        for (int c = 0; c < C; ++c) {\n          auto &v = left[id(r,\
    \ c)];\n          if (c) {\n            v = std::max(v, left[id(r, c - 1)]);\n\
    \          }\n          if (r + 1 < R) {\n            v = std::max(v, left[id(r\
    \ + 1, c)]);\n          }\n        }\n        for (int c = C - 1; c >= 0; --c)\
    \ {\n          auto &v = right[id(r, c)];\n          if (c + 1 < C) {\n      \
    \      v = std::max(v, right[id(r, c + 1)]);\n          }\n          if (r + 1\
    \ < R) {\n            v = std::max(v, right[id(r + 1, c)]);\n          }\n   \
    \     }\n      }\n      for (int i = 0; i < R; ++i) {\n        top[i] = i ? std::max(top[i\
    \ - 1], by[i]) : by[i];\n      }\n      for (int i = R - 1; i >= 0; --i) {\n \
    \       bot[i] = i + 1 < R ? std::max(bot[i + 1], by[i]) : by[i];\n      }\n \
    \     auto best = [&](P p, P q, P t) {\n        auto sum = p.first + q.first +\
    \ t.first;\n        if (ans && ans->sum >= sum) {\n          return;\n       \
    \ }\n        auto loc = [&](P b) {\n          int r = b.second / C, c = b.second\
    \ % C;\n          if (flip) {\n            r = H - k - r;\n          }\n     \
    \     return transpose ? Cell{c, r} : Cell{r, c};\n        };\n        ans = SquareTriple{sum,\
    \ {loc(p), loc(q), loc(t)}};\n      };\n      for (int r = k; r < R; ++r) {\n\
    \        if (r <= R - 1 - k) {\n          best(top[r - k], by[r], bot[r + k]);\n\
    \        }\n        for (int c = k; c < C; ++c) {\n          best(top[r - k],\
    \ left[id(r, c - k)], right[id(r, c)]);\n        }\n      }\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeDisjointSquares.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeDisjointSquares.hpp
layout: document
title: "\u540C\u3058\u8FBA\u9577\u306E\u6B63\u65B9\u5F62\u30923\u500B\u91CD\u306D\u305A\
  \u9078\u3093\u3067\u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数盤と辺長 K に対し、内部セルを共有しない軸平行な K×K 正方部分をちょうど3個選ぶ。含まれる全セルの値の合計を最大化する。負の入力も許す。

## API

`three_disjoint_squares(a,k)`。盤外にはみ出せない。空きセルは許し、各正方形の辺や角は接してよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeDisjointSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=three_disjoint_squares({{3,-7,2}},1);
    assert(t && t->sum==-2);
}
~~~
{% endraw %}

## 正当性

非交差な軸平行3正方形は、3つの平行な帯に分けるか、1個と2個を直線で分けてから後者を垂直方向に分けられる。実際、各対を横か縦の分離で分類すると、2対は同じ向きになり、その共有する1個が間なら3帯、片側なら1対2の分割ができる。上方全体・下左右の領域最大（位置付き）を前計算してすべての仕切りを調べる。転置・反転で全向きを覆う。

## 計算量・制約

時間・領域 $O(HW)$。
