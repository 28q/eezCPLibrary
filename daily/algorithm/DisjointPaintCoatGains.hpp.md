---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPaintCoatGains.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPaintCoatGains.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointPaintCoatGains.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointPaintCoatGains.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointPaintCoatGains.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PaintCoatRect {\n  int top, left, bottom, right;\n};\nstruct PaintCoatPlan\
    \ {\n  int exact_cells;\n  std::vector<PaintCoatRect> rectangles;\n};\ninline\
    \ PaintCoatPlan disjoint_paint_coat_gains(const Matrix &a, int k) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (!h || !w || k < 0) {\n    throw std::invalid_argument(\"\
    shape or layers\");\n  }\n  int baseline = 0;\n  Matrix gain(h, std::vector<std::int32_t>(w));\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      int\
    \ x = a[i][j];\n      if (x < 0) {\n        throw std::invalid_argument(\"paint\"\
    );\n      }\n      baseline += x == k;\n      gain[i][j] = (x == k - 1) - (x ==\
    \ k);\n    }\n  }\n  PaintCoatPlan out{baseline, {}};\n  struct Candidate {\n\
    \    int gain = 0;\n    PaintCoatRect box{};\n  };\n  for (int axis = 0; axis\
    \ < 2; ++axis) {\n    int n = axis ? w : h, m = axis ? h : w;\n    std::vector<Candidate>\
    \ left(n + 1), right(n + 1);\n    for (int first = 0; first < n; ++first) {\n\
    \      std::vector<int> column(m);\n      for (int last = first; last < n; ++last)\
    \ {\n        int begin = 0, sum = 0;\n        Candidate best;\n        for (int\
    \ j = 0; j < m; ++j) {\n          column[j] += axis ? gain[j][last] : gain[last][j];\n\
    \          sum += column[j];\n          if (sum > best.gain) {\n            best\
    \ = {sum, axis ? PaintCoatRect{begin, first, j + 1, last + 1}\n              \
    \                : PaintCoatRect{first, begin, last + 1, j + 1}};\n          }\n\
    \          if (sum <= 0) {\n            sum = 0;\n            begin = j + 1;\n\
    \          }\n        }\n        if (best.gain > left[last + 1].gain) {\n    \
    \      left[last + 1] = best;\n        }\n        if (best.gain > right[first].gain)\
    \ {\n          right[first] = best;\n        }\n      }\n    }\n    for (int i\
    \ = 1; i <= n; ++i) {\n      if (left[i - 1].gain > left[i].gain) {\n        left[i]\
    \ = left[i - 1];\n      }\n    }\n    for (int i = n - 1; i >= 0; --i) {\n   \
    \   if (right[i + 1].gain > right[i].gain) {\n        right[i] = right[i + 1];\n\
    \      }\n    }\n    for (int j = 0; j <= n; ++j) {\n      int total = baseline\
    \ + left[j].gain + right[j].gain;\n      if (total > out.exact_cells) {\n    \
    \    out.exact_cells = total;\n        out.rectangles.clear();\n        if (left[j].gain)\
    \ {\n          out.rectangles.push_back(left[j].box);\n        }\n        if (right[j].gain)\
    \ {\n          out.rectangles.push_back(right[j].box);\n        }\n      }\n \
    \   }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointPaintCoatGains.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointPaintCoatGains.hpp
layout: document
title: "\u91CD\u306A\u3089\u306A\u3044\u9577\u65B9\u5F62\u3092\u9AD8\u3005\u4E8C\u3064\
  \u91CD\u306D\u5857\u308A\u3057\u3066\u3061\u3087\u3046\u3069 K \u5C64\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

現在の塗り回数を各セルに与える。互いにセルを共有しない軸平行長方形を高々二個まで追加で1回ずつ塗り、塗り回数がちょうど K になるセル数を最大化する。

## API

`disjoint_paint_coat_gains(a,k)`。縦横正、回数とKは非負。返値の各長方形は [top,bottom)×[left,right)。無益な長方形は不要。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointPaintCoatGains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=disjoint_paint_coat_gains({{0,1,0}},1);
    assert(p.exact_cells==3&&p.rectangles.size()==2);
}
~~~
{% endraw %}

## 正当性

K−1回のセルは利得+1、K回のセルは−1、他は0。互いに重ならない二長方形は縦か横の一本の直線で分離できる。上下の辺を固定して一次元最大部分和からその範囲の最良長方形を得て、上下または左右の各切れ目で両側の最大利得を足す。

## 計算量・制約

時間 $O(HW(H+W))$、領域 $O(HW)$（利得盤を含む）。
