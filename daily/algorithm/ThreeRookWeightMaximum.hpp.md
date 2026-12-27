---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRookWeightMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRookWeightMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeRookWeightMaximum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeRookWeightMaximum.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeRookWeightMaximum.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ThreeRooks {\n  std::int64_t score;\n  std::array<Cell,\
    \ 3> cells;\n};\ninline std::optional<ThreeRooks> three_rook_weight_maximum(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (h < 3 || w < 3) {\n \
    \   return {};\n  }\n  using Opt = std::array<std::optional<Cell>, 3>;\n  auto\
    \ add = [&](Opt &x, Cell p) {\n    for (auto &v : x) {\n      if (v && v->c ==\
    \ p.c) {\n        if (a[v->r][v->c] >= a[p.r][p.c]) {\n          return;\n   \
    \     }\n        v.reset();\n        break;\n      }\n    }\n    std::array<std::optional<Cell>,\
    \ 4> vals{x[0], x[1], x[2], p};\n    std::sort(vals.begin(), vals.end(), [&](auto\
    \ l, auto r) {\n      if (!r) {\n        return bool(l);\n      }\n      if (!l)\
    \ {\n        return false;\n      }\n      return a[l->r][l->c] > a[r->r][r->c];\n\
    \    });\n    std::copy_n(vals.begin(), 3, x.begin());\n  };\n  std::vector<Opt>\
    \ suffix(h + 1);\n  for (int r = h - 1; r >= 0; --r) {\n    suffix[r] = suffix[r\
    \ + 1];\n    for (int c = 0; c < w; ++c) {\n      add(suffix[r], {r, c});\n  \
    \  }\n  }\n  Opt pre{};\n  ThreeRooks best{INT64_MIN, {}};\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      for (auto p : pre) {\n\
    \        if (p && p->c != c) {\n          for (auto q : suffix[r + 1]) {\n   \
    \         if (q && q->c != p->c && q->c != c) {\n              auto v = std::int64_t(a[p->r][p->c])\
    \ + a[r][c] + a[q->r][q->c];\n              if (v > best.score) {\n          \
    \      best = {v, {*p, {r, c}, *q}};\n              }\n            }\n       \
    \   }\n        }\n      }\n    }\n    for (int c = 0; c < w; ++c) {\n      add(pre,\
    \ {r, c});\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeRookWeightMaximum.hpp
  requiredBy:
  - tests/sequence_grid2_33.cpp
  - tests/sequence_grid2_33_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeRookWeightMaximum.hpp
layout: document
title: "\u3061\u3087\u3046\u30693\u500B\u306E\u4E92\u3044\u306B\u5229\u304B\u306A\u3044\
  \u30EB\u30FC\u30AF\u306E\u91CD\u307F\u3092\u6700\u5927\u5316\u3059\u308B"
---

重み付き長方形盤に対し、相異なる3行・3列に一つずつルークを置くときの最大重み和を求める。すべて負でも3個を置く。

## API

`three_rook_weight_maximum(weights)`。二つの制約版を同じ線形時間のAPIで扱う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRookWeightMaximum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{-5,-1,-3},{-2,-7,-8},{-9,-6,-4}}; auto p=three_rook_weight_maximum(a); assert(p && p->score==-7);
}
~~~
{% endraw %}

## 正当性

真ん中の行に置く1個を固定し、その上と下から1個ずつ選ぶ。それぞれの帯では列が異なる上位3候補だけが必要で、他の2個の列を除外しても3候補のどれかが残る。各帯の上位3を前後の行方向で維持する。

## 計算量・制約

時間 $O(HW)$、空間 $O(H)$。
