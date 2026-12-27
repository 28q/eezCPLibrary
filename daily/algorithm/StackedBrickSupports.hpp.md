---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackedBrickSupports.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedBrickSupports.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StackedBrickSupports.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedBrickSupports.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedBrickSupports.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <numeric>\nnamespace eez::daily::board {\nstruct BrickSupports {\n  std::vector<std::int64_t>\
    \ bottom, top;\n  std::vector<std::vector<int>> below;\n  std::vector<int> safe;\n\
    };\ninline BrickSupports stacked_brick_supports(const std::vector<std::array<int,\
    \ 6>> &b) {\n  if (b.size() > std::size_t(INT32_MAX)) {\n    throw std::length_error(\"\
    bricks\");\n  }\n  int n = b.size();\n  std::vector<int> order(n);\n  std::iota(order.begin(),\
    \ order.end(), 0);\n  for (auto a : b) {\n    if (a[0] > a[3] || a[1] > a[4] ||\
    \ a[2] > a[5] || a[2] < 1) {\n      throw std::invalid_argument(\"brick\");\n\
    \    }\n  }\n  std::sort(order.begin(), order.end(), [&](int i, int j) { return\
    \ b[i][2] < b[j][2]; });\n  BrickSupports z;\n  z.bottom.resize(n);\n  z.top.resize(n);\n\
    \  z.below.resize(n);\n  std::vector<bool> safe(n, true);\n  for (int p = 0; p\
    \ < n; ++p) {\n    int i = order[p];\n    std::int64_t level = 0;\n    for (int\
    \ t = 0; t < p; ++t) {\n      int j = order[t];\n      if (b[i][0] > b[j][3] ||\
    \ b[j][0] > b[i][3] || b[i][1] > b[j][4] || b[j][1] > b[i][4]) {\n        continue;\n\
    \      }\n      if (b[j][5] >= b[i][2]) {\n        throw std::invalid_argument(\"\
    overlapping bricks\");\n      }\n      if (z.top[j] > level) {\n        level\
    \ = z.top[j];\n        z.below[i].clear();\n      }\n      if (z.top[j] == level)\
    \ {\n        z.below[i].push_back(j);\n      }\n    }\n    z.bottom[i] = level\
    \ + 1;\n    z.top[i] = level + 1 + (std::int64_t(b[i][5]) - b[i][2]);\n    std::sort(z.below[i].begin(),\
    \ z.below[i].end());\n    if (z.below[i].size() == 1) {\n      safe[z.below[i][0]]\
    \ = false;\n    }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (safe[i]) {\n\
    \      z.safe.push_back(i);\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StackedBrickSupports.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackedBrickSupports.hpp
layout: document
title: "\u4E09\u6B21\u5143\u30EC\u30F3\u30AC\u3092\u6C88\u964D\u3055\u305B\u3066\u76F4\
  \u63A5\u652F\u6301\u3068\u5B89\u5168\u306A\u53D6\u308A\u9664\u304D\u3092\u6C42\u3081\
  \u308B"
---

整列した軸平行な整数直方体のレンガは、地面z=0と他のレンガを通り抜けず真下に落ちる。安定後の高さ、直接支えるレンガの集合、どの一個なら残りが一つも動かないかを求める。

## API

`stacked_brick_supports(bricks)`。各入力は{x1,y1,z1,x2,y2,z2}、整数セル両端を含みz>0。もとの体積の重なりは禁止され検査される。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedBrickSupports.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=stacked_brick_supports({{0,0,1,0,0,1},{0,0,3,0,0,3}}); assert(p.bottom[1]==2 && p.safe==std::vector<int>{1});
}
~~~
{% endraw %}

## 正当性

底の初期高さ順に落とす。同じ水平投影を持つ以前のレンガのうち、安定した最高天井の一段上が新しい底であり、その高さにあるすべてが直接の支持元。あるレンガが他の単独支持元になっていない場合だけ、抜いても最初の落下が起きない。

## 計算量・制約

レンガ数 $N$ に対し時間 $O(N^2)$、支持関係の出力を含む空間 $O(N^2)$。座標体積を展開しない。
