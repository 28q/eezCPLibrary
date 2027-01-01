---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRobotVacancies.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRobotVacancies.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IndependentRobotVacancies.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRobotVacancies.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRobotVacancies.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RobotVacancies {\n  long double expected;\n  std::vector<std::vector<long\
    \ double>> vacant;\n};\ninline RobotVacancies independent_robot_vacancies(int\
    \ h, int w, int k) {\n  if (h <= 0 || w <= 0 || std::int64_t(h) * w > 256 || k\
    \ < 0) {\n    throw std::invalid_argument(\"size/turns\");\n  }\n  int n = h *\
    \ w;\n  std::vector<std::vector<int>> adj(n);\n  for (int v = 0; v < n; ++v) {\n\
    \    for (int d = 0; d < 4; ++d) {\n      int r = v / w + detail::dr[d], c = v\
    \ % w + detail::dc[d];\n      if (r >= 0 && r < h && c >= 0 && c < w) {\n    \
    \    adj[v].push_back(r * w + c);\n      }\n    }\n    if (adj[v].empty()) {\n\
    \      adj[v].push_back(v);\n    }\n  }\n  RobotVacancies out{0, std::vector<std::vector<long\
    \ double>>(h, std::vector<long double>(w, 1))};\n  for (int s = 0; s < n; ++s)\
    \ {\n    std::vector<long double> a(n), b(n);\n    a[s] = 1;\n    for (int t =\
    \ 0; t < k; ++t) {\n      std::fill(b.begin(), b.end(), 0);\n      for (int v\
    \ = 0; v < n; ++v) {\n        long double p = a[v] / static_cast<long double>(adj[v].size());\n\
    \        for (int u : adj[v]) {\n          b[u] += p;\n        }\n      }\n  \
    \    a.swap(b);\n    }\n    for (int v = 0; v < n; ++v) {\n      out.vacant[v\
    \ / w][v % w] *= 1 - a[v];\n    }\n  }\n  for (auto const &row : out.vacant) {\n\
    \    for (auto x : row) {\n      out.expected += x;\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentRobotVacancies.hpp
  requiredBy:
  - tests/sequence_grid2_16_samples.cpp
  - tests/sequence_grid2_16.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentRobotVacancies.hpp
layout: document
title: "\u5168\u30BB\u30EB\u3092\u51FA\u767A\u70B9\u3068\u3059\u308B\u72EC\u7ACB\u30E9\
  \u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5F8C\u306E\u7A7A\u30BB\u30EB\u6570\u306E\
  \u671F\u5F85\u5024"
---

長方形盤の全セルに1台ずつロボットを置く。各刻、各ロボットが上下左右の合法な隣接セルから等確率・独立に1つを選ぶ。K刻後に無人となるセルの期待個数を求める。

## API

`independent_robot_vacancies(h,w,k)`。セル数≤256。盤外へは移動せず、角の選択肢は2つ、唯一のセルだけの盤ではその場に留まる。浮動小数計算。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IndependentRobotVacancies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=independent_robot_vacancies(1,2,5);
    assert(x.expected==0);
}
~~~
{% endraw %}

## 正当性

ロボット1台の始点ごとに K ステップの確率分布を伝播する。終点 v へ到達する確率 p に対し、その台が v にいない確率は 1−p。独立性から全台分の積が空である確率で、期待値の線形性によりそれを全セルで足す。

## 計算量・制約

$S=HW$ として時間 $O(S^2(K+1))$、領域 $O(S)$。
