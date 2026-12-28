---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityColorFlood.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityColorFlood.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PriorityColorFlood.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityColorFlood.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityColorFlood.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FloodSource {\n  Cell at;\n  int color;\n};\nstruct ColorFloodProfile\
    \ {\n  Matrix color, time;\n};\ninline ColorFloodProfile priority_color_flood(int\
    \ h, int w, std::vector<FloodSource> s) {\n  if (h < 0 || w < 0 || std::int64_t(h)\
    \ * w >= std::numeric_limits<int>::max()) {\n    throw std::invalid_argument(\"\
    size\");\n  }\n  ColorFloodProfile z{Matrix(h, std::vector<int>(w)), Matrix(h,\
    \ std::vector<int>(w, -1))};\n  std::sort(s.begin(), s.end(), [](auto a, auto\
    \ b) { return a.color > b.color; });\n  std::vector<int> q;\n  for (auto v : s)\
    \ {\n    auto p = v.at;\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {\n\
    \      throw std::out_of_range(\"source\");\n    }\n    if (z.time[p.r][p.c] <\
    \ 0) {\n      z.time[p.r][p.c] = 0;\n      z.color[p.r][p.c] = v.color;\n    \
    \  q.push_back(p.r * w + p.c);\n    }\n  }\n  for (std::size_t j = 0; j < q.size();\
    \ ++j) {\n    int r = q[j] / w, c = q[j] % w;\n    for (int d = 0; d < 4; ++d)\
    \ {\n      int i = r + detail::dr[d], k = c + detail::dc[d];\n      if (i >= 0\
    \ && i < h && k >= 0 && k < w && z.time[i][k] < 0) {\n        z.time[i][k] = z.time[r][c]\
    \ + 1;\n        z.color[i][k] = z.color[r][c];\n        q.push_back(i * w + k);\n\
    \      }\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PriorityColorFlood.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityColorFlood.hpp
layout: document
title: "\u540C\u6642\u306B\u5E83\u304C\u308B\u8907\u6570\u306E\u8272\u3092\u5230\u7740\
  \u6642\u523B\u3068\u540C\u7740\u512A\u5148\u9806\u3067\u5857\u308A\u5206\u3051\u308B"
---

各初期色セルから四方へ一歩ずつ同時に塗り広げる。最初に到達した色で確定し、同じ時刻なら大きい色番号が勝つ。全セルの確定色とその時刻を求める。

## API

`priority_color_flood(h,w,sources)`。同一セルの初期色は最大値を採用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityColorFlood.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<FloodSource>v{{{0,0},2},{{0,2},7}}; auto z=priority_color_flood(1,3,v); assert(z.color[0][1]==7 && z.time[0][1]==1);
}
~~~
{% endraw %}

## 正当性

種を色降順に並べてから一つのBFSに入れる。各距離層でも親の色の降順で発見するため、先着が最短かつ同着中の最大色となる。

## 計算量・制約

$S$ 色源、$V=HW$ として時間 $O(V+S\log S)$、空間 $O(V+S)$。
