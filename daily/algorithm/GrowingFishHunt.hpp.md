---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingFishHunt.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingFishHunt.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GrowingFishHunt.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingFishHunt.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingFishHunt.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FishHuntResult {\n  std::int64_t time;\n  int size;\n  std::vector<Cell>\
    \ meals;\n};\ninline FishHuntResult growing_fish_hunt(Matrix a, Cell p) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w\
    \ || a[p.r][p.c]) {\n    throw std::invalid_argument(\"start\");\n  }\n  for (const\
    \ auto &row : a) {\n    for (auto x : row) {\n      if (x < 0) {\n        throw\
    \ std::invalid_argument(\"animal size\");\n      }\n    }\n  }\n  FishHuntResult\
    \ out{0, 2, {}};\n  int need = 2;\n  for (;;) {\n    std::vector<int> dist(h *\
    \ w, -1);\n    std::queue<int> q;\n    q.push(p.r * w + p.c);\n    dist[q.front()]\
    \ = 0;\n    int best = -1;\n    while (!q.empty()) {\n      int v = q.front();\n\
    \      q.pop();\n      int i = v / w, j = v % w;\n      if (best >= 0 && dist[v]\
    \ > dist[best]) {\n        break;\n      }\n      if (a[i][j] > 0 && a[i][j] <\
    \ out.size) {\n        if (best < 0 || v < best) {\n          best = v;\n    \
    \    }\n        continue;\n      }\n      for (int d = 0; d < 4; ++d) {\n    \
    \    int r = i + detail::dr[d], c = j + detail::dc[d];\n        if (r < 0 || r\
    \ >= h || c < 0 || c >= w || a[r][c] > out.size) {\n          continue;\n    \
    \    }\n        int u = r * w + c;\n        if (dist[u] < 0) {\n          dist[u]\
    \ = dist[v] + 1;\n          q.push(u);\n        }\n      }\n    }\n    if (best\
    \ < 0) {\n      break;\n    }\n    p = {best / w, best % w};\n    out.time +=\
    \ dist[best];\n    out.meals.push_back(p);\n    a[p.r][p.c] = 0;\n    if (!--need)\
    \ {\n      need = ++out.size;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GrowingFishHunt.hpp
  requiredBy:
  - tests/sequence_grid2_05.cpp
  - tests/sequence_grid2_05_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingFishHunt.hpp
layout: document
title: "\u73FE\u5728\u5024\u3088\u308A\u5C0F\u3055\u3044\u6700\u5BC4\u308A\u30BB\u30EB\
  \u306E\u524A\u9664\u3068\u6BB5\u968E\u7684\u306A\u95BE\u5024\u5897\u52A0"
---

魚の大きさが記された盤面で、初期サイズ2の捕食者は自分より大きな魚を通れず、小さな魚だけを食べる。最短距離、上の行、左の列の順に次の獲物を選び、現在サイズと同数食べるたびに成長する。停止までの移動時間と捕食順を求める。

## API

`growing_fish_hunt(a,start)`。0は空きで、開始セルも0。魚は正の整数。毎回、隣接セル間の移動を1秒とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingFishHunt.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=growing_fish_hunt({{0,1},{1,0}},{0,0});
    assert(r.time==3&&r.size==3&&(r.meals.front()==Cell{0,1}));
}
~~~
{% endraw %}

## 正当性

現在の大きさ以下のセルだけでBFSして、最短で食べられる魚までの層をすべて調べる。同距離の行・列順も比較して1匹だけを消す。次の状態は規則から一意なので、これを繰り返せばよい。

## 計算量・制約

セル数 $N=HW$、食べた魚数 $F$ として時間 $O(N+FN)$、領域 $O(N)$。
