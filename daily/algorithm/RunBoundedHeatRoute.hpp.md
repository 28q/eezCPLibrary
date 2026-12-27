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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RunBoundedHeatRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunBoundedHeatRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RunBoundedHeatRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RunBoundedHeatRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RunBoundedHeatRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <tuple>\n#include <functional>\nnamespace eez::daily::board {\ninline\
    \ std::optional<std::int64_t> run_bounded_heat_route(const Matrix &a, Cell s,\
    \ Cell t, int lo,\n                                                          int\
    \ hi) {\n  using I = std::int64_t;\n  auto [h, w] = detail::shape(a);\n  auto\
    \ ok = [&](Cell v) { return v.r >= 0 && v.c >= 0 && v.r < h && v.c < w; };\n \
    \ if (!ok(s) || !ok(t) || lo < 1 || hi < lo) {\n    throw std::invalid_argument(\"\
    heat route\");\n  }\n  for (auto &r : a) {\n    for (auto v : r) {\n      if (v\
    \ < 0) {\n        throw std::invalid_argument(\"heat\");\n      }\n    }\n  }\n\
    \  if (s == t) {\n    return 0;\n  }\n  std::vector<std::array<I, 2>> dist(h *\
    \ w, {INT64_MAX, INT64_MAX});\n  using Q = std::tuple<I, int, int>;\n  std::priority_queue<Q,\
    \ std::vector<Q>, std::greater<Q>> pq;\n  int start = s.r * w + s.c;\n  for (int\
    \ axis = 0; axis < 2; ++axis) {\n    dist[start][axis] = 0;\n    pq.emplace(0,\
    \ start, axis);\n  }\n  while (!pq.empty()) {\n    auto [cost, v, axis] = pq.top();\n\
    \    pq.pop();\n    if (cost != dist[v][axis]) {\n      continue;\n    }\n   \
    \ if (v == t.r * w + t.c) {\n      return cost;\n    }\n    for (int k = axis;\
    \ k < 4; k += 2) {\n      int y = v / w, x = v % w;\n      I sum = cost;\n   \
    \   for (int j = 1; j <= std::min(hi, std::max(h, w)); ++j) {\n        y += detail::dr[k];\n\
    \        x += detail::dc[k];\n        if (y < 0 || x < 0 || y >= h || x >= w)\
    \ {\n          break;\n        }\n        if (sum > INT64_MAX - a[y][x]) {\n \
    \         break;\n        }\n        sum += a[y][x];\n        int u = y * w +\
    \ x;\n        if (j >= lo && sum < dist[u][axis ^ 1]) {\n          dist[u][axis\
    \ ^ 1] = sum;\n          pq.emplace(sum, u, axis ^ 1);\n        }\n      }\n \
    \   }\n  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RunBoundedHeatRoute.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RunBoundedHeatRoute.hpp
layout: document
title: "\u76F4\u9032\u533A\u9593\u306E\u4E0A\u4E0B\u9650\u3092\u5B88\u3063\u3066\u901A\
  \u904E\u30B3\u30B9\u30C8\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

各セルに非負コストがある盤で四近傍を進む。向きの即時反転は不可、曲がるまで・最後に停止するまでの全直進区間の長さはL以上U以下とする。始点を除き進入ごとのコスト総和を最小化する。

## API

`run_bounded_heat_route(cost,source,target,lo,hi)`。コスト非負、1≤lo≤hi。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RunBoundedHeatRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,2,1},{9,9,3}}; assert(run_bounded_heat_route(a,{0,0},{1,2},1,3)==6);
}
~~~
{% endraw %}

## 正当性

経路を極大な直進区間に分けると軸が交互になる。直前の軸を状態とし、次の軸の両向きにL〜Uセル進んだ状態への辺を列挙する。辺重みは区間内の通過費の和で非負なのでDijkstraで最小値を得る。

## 計算量・制約

$B=\min(U,\max(H,W))$ として時間 $O(HWB\log(HWB+2))$、空間 $O(HWB)$。
